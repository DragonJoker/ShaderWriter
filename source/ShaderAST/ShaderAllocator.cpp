/*
See LICENSE file in root folder
*/
#include "ShaderAST/ShaderAllocator.hpp"
#include "ShaderAST/ShaderLog.hpp"

#include <algorithm>
#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <iostream>
#pragma warning( pop )

namespace ast
{
	//*********************************************************************************************

	BuddyAllocator::BuddyAllocator( uint32_t numLevels
		, uint32_t minBlockSize )
		: m_size{ size_t( minBlockSize ) * ( size_t( 1u ) << numLevels ) }
		, m_memory{ std::make_unique_for_overwrite< std::byte[] >( m_size ) }
		, m_numLevels{ numLevels }
		, m_minBlockSize{ minBlockSize }
		, m_numBlocks{ uint32_t( 1u ) << numLevels }
		, m_blockStates{ std::make_unique< uint8_t[] >( m_numBlocks ) }
		, m_freePositions{ std::make_unique_for_overwrite< uint32_t[] >( m_numBlocks ) }
	{
		AST_Assert( m_numLevels < 32 );
		m_freeLists.resize( m_numLevels + 1 );
		doAddFree( 0u, 0u );
	}

	BuddyAllocator::~BuddyAllocator()
	{
		if ( m_allocatedCount == 0u )
		{
			return;
		}

		for ( uint32_t index = 0u; index < m_numBlocks; ++index )
		{
			if ( auto state = m_blockStates[index];
				state != 0u && ( state & FreeFlag ) == 0u )
			{
				std::stringstream stream;
				stream << "Leaked block at " << ( size_t( index ) * m_minBlockSize ) << ", for level " << uint32_t( state - 1u ) << " for " << m_minBlockSize << " block size buddy";
				Logger::logError( stream.str() );
			}
		}
	}

	BuddyAllocator::PointerType BuddyAllocator::allocate( size_t size )
	{
		PointerType result{};

		if ( size <= getTotalSize() )
		{
			auto level = doGetLevel( size );
			auto index = doAllocate( level );
			m_blockStates[index] = uint8_t( level + 1u );
			++m_allocatedCount;
			result = m_memory.get() + size_t( index ) * m_minBlockSize;
		}
		else
		{
			AST_Exception( "Can't allocate, larger than limit" );
		}

		return result;
	}

	bool BuddyAllocator::deallocate( PointerType pointer )
	{
		auto offset = getOffset( pointer );
		auto index = uint32_t( offset / m_minBlockSize );
		bool result = offset < getTotalSize()
			&& ( offset % m_minBlockSize ) == 0u
			&& m_blockStates[index] != 0u
			&& ( m_blockStates[index] & FreeFlag ) == 0u;

		if ( result )
		{
			auto level = uint32_t( m_blockStates[index] - 1u );
			m_blockStates[index] = 0u;
			--m_allocatedCount;
			doMergeLevel( index, level );
		}
		else
		{
			Logger::logError( "Double delete at " + std::to_string( offset ) );
		}

		return result;
	}

	size_t BuddyAllocator::getTotalSize()const
	{
		return m_size;
	}

	BuddyAllocator::PointerType BuddyAllocator::getPointer( uint32_t offset )
	{
		return m_memory.get() + offset;
	}

	size_t BuddyAllocator::getOffset( ConstPointerType pointer )const
	{
		return size_t( pointer - m_memory.get() );
	}

	uint32_t BuddyAllocator::doGetLevel( size_t size )const
	{
		auto levelSize = getTotalSize();
		uint32_t level = 0;

		while ( size < levelSize )
		{
			levelSize >>= 1;
			++level;
		}

		if ( size > levelSize )
		{
			--level;
		}

		return std::min( level, m_numLevels );
	}

	size_t BuddyAllocator::doGetLevelSize( uint32_t level )const
	{
		return getTotalSize() >> level;
	}

	uint32_t BuddyAllocator::doAllocate( uint32_t level )
	{
		auto & freeList = m_freeLists[level];

		if ( freeList.empty() )
		{
			if ( level == 0 )
			{
				AST_Exception( "Can't allocate, out of memory" );
			}

			// Split a block from the upper level: keep the LHS, the RHS becomes free.
			auto index = doAllocate( level - 1u );
			doAddFree( index + ( m_numBlocks >> level ), level );
			return index;
		}

		auto index = freeList.back();
		freeList.pop_back();
		m_blockStates[index] = 0u;
		return index;
	}

	void BuddyAllocator::doMergeLevel( uint32_t index
		, uint32_t level )
	{
		while ( level > 0u )
		{
			// Blocks of a level are aligned on their size, so the buddy only differs by that bit.
			auto buddy = index ^ ( m_numBlocks >> level );

			if ( m_blockStates[buddy] != uint8_t( FreeFlag | ( level + 1u ) ) )
			{
				break;
			}

			doRemoveFree( buddy, level );
			index = std::min( index, buddy );
			--level;
		}

		doAddFree( index, level );
	}

	void BuddyAllocator::doAddFree( uint32_t index
		, uint32_t level )
	{
		auto & freeList = m_freeLists[level];
		m_freePositions[index] = uint32_t( freeList.size() );
		freeList.push_back( index );
		m_blockStates[index] = uint8_t( FreeFlag | ( level + 1u ) );
	}

	void BuddyAllocator::doRemoveFree( uint32_t index
		, uint32_t level )
	{
		auto & freeList = m_freeLists[level];
		auto position = m_freePositions[index];
		auto last = freeList.back();
		freeList[position] = last;
		m_freePositions[last] = position;
		freeList.pop_back();
		m_blockStates[index] = 0u;
	}

	//*********************************************************************************************

	ShaderAllocatorBlock::ShaderAllocatorBlock( ShaderAllocator & allocator )noexcept
		: m_allocator{ &allocator }
		, m_savedCursor{ allocator.getCursor() }
	{
	}

	ShaderAllocatorBlock::ShaderAllocatorBlock( ShaderAllocatorBlock && rhs )noexcept
		: m_allocator{ rhs.m_allocator }
		, m_savedCursor{ rhs.m_savedCursor }
		, m_allocated{ std::move( rhs.m_allocated ) }
		, m_allocatedCount{ rhs.m_allocatedCount }
	{
		rhs.m_allocator = {};
		rhs.m_savedCursor = {};
		rhs.m_allocated.clear();
		rhs.m_allocatedCount = {};
	}

	ShaderAllocatorBlock & ShaderAllocatorBlock::operator=( ShaderAllocatorBlock && rhs )noexcept
	{
		m_allocator = rhs.m_allocator;
		m_savedCursor = rhs.m_savedCursor;
		m_allocated = std::move( rhs.m_allocated );
		m_allocatedCount = rhs.m_allocatedCount;

		rhs.m_allocator = {};
		rhs.m_savedCursor = {};
		rhs.m_allocated.clear();
		rhs.m_allocatedCount = {};

		return *this;
	}

	ShaderAllocatorBlock::~ShaderAllocatorBlock()noexcept
	{
		if ( m_allocator )
		{
			if ( m_allocator->m_allocationMode == AllocationMode::eIncremental )
			{
				m_allocator->flushTo( m_savedCursor );
			}
			else if ( m_allocator->m_allocationMode == AllocationMode::eFragmented )
			{
				for ( auto const & allocated : m_allocated )
				{
					if ( allocated.mem )
					{
						m_allocator->deallocate( allocated.mem, allocated.size, allocated.count );
					}
				}
			}
		}
	}

	void * ShaderAllocatorBlock::allocate( size_t size, size_t count )
	{
		auto result = m_allocator->allocate( size, count );

		if ( m_allocator->m_allocationMode == AllocationMode::eFragmented )
		{
			doTrack( result, size, count );
		}

		return result;
	}

	void ShaderAllocatorBlock::deallocate( void * mem, size_t size, size_t count )noexcept
	{
		if ( m_allocator->m_allocationMode == AllocationMode::eFragmented )
		{
			doUntrack( mem );
		}

		m_allocator->deallocate( mem, size, count );
	}

	size_t ShaderAllocatorBlock::report()const
	{
		return m_allocator->getMemDiff( m_savedCursor );
	}

	size_t ShaderAllocatorBlock::doGetHomeSlot( void const * mem )const noexcept
	{
		auto hash = uint64_t( reinterpret_cast< uintptr_t >( mem ) ) * 0x9E3779B97F4A7C15ULL;
		return size_t( hash ^ ( hash >> 32u ) ) & ( m_allocated.size() - 1u );
	}

	void ShaderAllocatorBlock::doTrack( void * mem, size_t size, size_t count )
	{
		if ( ( m_allocatedCount + 1u ) * 2u > m_allocated.size() )
		{
			// Keep the load factor under 1/2, the capacity being a power of two.
			auto previous = std::move( m_allocated );
			m_allocated = std::vector< Allocation >( std::max< size_t >( 64u, previous.size() * 2u ) );
			m_allocatedCount = 0u;

			for ( auto const & allocated : previous )
			{
				if ( allocated.mem )
				{
					doTrack( allocated.mem, allocated.size, allocated.count );
				}
			}
		}

		auto mask = m_allocated.size() - 1u;
		auto slot = doGetHomeSlot( mem );

		while ( m_allocated[slot].mem )
		{
			slot = ( slot + 1u ) & mask;
		}

		m_allocated[slot] = Allocation{ mem, size, count };
		++m_allocatedCount;
	}

	void ShaderAllocatorBlock::doUntrack( void const * mem )noexcept
	{
		if ( m_allocatedCount == 0u )
		{
			return;
		}

		auto mask = m_allocated.size() - 1u;
		auto slot = doGetHomeSlot( mem );

		while ( m_allocated[slot].mem != mem )
		{
			if ( !m_allocated[slot].mem )
			{
				return;
			}

			slot = ( slot + 1u ) & mask;
		}

		// Backward shift deletion: move back the following entries that are out of their home slot.
		auto hole = slot;
		auto next = slot;

		while ( true )
		{
			next = ( next + 1u ) & mask;

			if ( !m_allocated[next].mem )
			{
				break;
			}

			auto home = doGetHomeSlot( m_allocated[next].mem );
			bool stays = ( hole <= next )
				? ( hole < home && home <= next )
				: ( hole < home || home <= next );

			if ( !stays )
			{
				m_allocated[hole] = m_allocated[next];
				hole = next;
			}
		}

		m_allocated[hole] = Allocation{};
		--m_allocatedCount;
	}

	//*********************************************************************************************

	ShaderAllocator::ShaderAllocator( AllocationMode allocationMode )
		: m_allocationMode{ allocationMode }
		, m_currentMemory{ allocationMode == AllocationMode::eIncremental
			? &m_memory.emplace_back( Memory::BlockAllocSize )
			: &m_memory.emplace_back() }
	{
	}

	void * ShaderAllocator::allocate( size_t size, size_t count )
	{
		auto wholeSize = size * count;

		if ( m_allocationMode == AllocationMode::eNone )
		{
			return malloc( wholeSize );
		}

		if ( m_allocationMode == AllocationMode::eIncremental )
		{
			if ( wholeSize > m_currentMemory->size - m_currentMemory->offset )
			{
				if ( m_pending.empty() )
				{
					m_currentMemory = &m_memory.emplace_back( wholeSize );
				}
				else
				{
					auto it = std::find_if( m_pending.begin()
						, m_pending.end()
						, [wholeSize]( Memory const & lookup )
						{
							return wholeSize <= lookup.size - lookup.offset;
						} );

					if ( it == m_pending.end() )
					{
						m_currentMemory = &m_memory.emplace_back( wholeSize );
					}
					else
					{
						m_currentMemory = &m_memory.emplace_back( std::move( *it ) );
						m_pending.erase( it );
					}
				}
			}

			auto result = m_currentMemory->data.get() + m_currentMemory->offset;
			m_currentMemory->offset += wholeSize;
			m_maxAllocated = std::max( m_maxAllocated
				, std::distance( m_memory.data(), m_currentMemory ) * Memory::BlockAllocSize + m_currentMemory->offset );
			return result;
		}

		auto it = m_buddies.try_emplace( size ).first;

		if ( !it->second )
		{
			it->second = std::make_unique < BuddyAllocator >( 17u, uint32_t( size ) );
		}

		auto & buddy = *it->second;
		auto result = buddy.allocate( wholeSize );
		AST_Assert( result != nullptr );
		return result;
	}

	void ShaderAllocator::deallocate( void * mem, size_t size, [[maybe_unused]] size_t count )noexcept
	{
		if ( m_allocationMode == AllocationMode::eNone )
		{
			return free( mem );
		}

		if ( m_allocationMode == AllocationMode::eFragmented )
		{
			auto it = m_buddies.find( size );

			if ( it != m_buddies.end() )
			{
				it->second->deallocate( reinterpret_cast< std::byte * >( mem ) );
			}
		}
	}

	MemoryCursor ShaderAllocator::getCursor()const noexcept
	{
		return { std::distance( m_memory.data(), const_cast< Memory const * >( m_currentMemory ) )
			, m_currentMemory->offset };
	}

	size_t ShaderAllocator::getMemDiff( MemoryCursor const & cursor )const noexcept
	{
		size_t result{ m_memory[size_t( cursor.index )].offset - cursor.offset };

		if ( auto currentIt = std::next( m_memory.begin(), cursor.index + 1 ); currentIt != m_memory.end() )
		{
			for ( auto it = currentIt; it != m_memory.end(); ++it )
			{
				result += it->offset;
			}
		}

		return result;
	}

	size_t ShaderAllocator::report()const
	{
		return m_maxAllocated;
	}

	void ShaderAllocator::flushTo( MemoryCursor const & cursor )noexcept
	{
		if ( m_allocationMode == AllocationMode::eIncremental )
		{
			m_memory[size_t( cursor.index )].offset = cursor.offset;
			auto currentIt = std::next( m_memory.begin(), cursor.index + 1 );

			if ( currentIt != m_memory.end() )
			{
				for ( auto it = currentIt; it != m_memory.end(); ++it )
				{
					it->offset = 0u;
					m_pending.push_back( std::move( *it ) );
				}

				m_memory.erase( currentIt, m_memory.end() );
				m_currentMemory = &m_memory[size_t( cursor.index )];
			}
		}
	}

	//*********************************************************************************************
}
