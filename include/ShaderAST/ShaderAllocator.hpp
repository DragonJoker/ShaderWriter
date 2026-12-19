/*
See LICENSE file in root folder
*/
#ifndef ___AST_ShaderAllocator_H___
#define ___AST_ShaderAllocator_H___
#pragma once

#include "ShaderASTPrerequisites.hpp"

#include <list>
#include <memory>
#include <unordered_map>
#include <vector>

namespace ast
{
	/**
	*\brief
	*	Buddy allocator, managing a fixed size memory pool split in power of two sized blocks.
	*/
	class BuddyAllocator
	{
	private:
		using PointerType = std::byte *;
		using ConstPointerType = std::byte const *;

		BuddyAllocator( BuddyAllocator const & ) = delete;
		BuddyAllocator & operator=( BuddyAllocator const & ) = delete;
		BuddyAllocator( BuddyAllocator && )noexcept = delete;
		BuddyAllocator & operator=( BuddyAllocator && )noexcept = delete;

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in]	numLevels
		*	The allocator maximum tree size.
		*\param[in]	minBlockSize
		*	The minimum size for a block.
		*/
		SDAST_API BuddyAllocator( uint32_t numLevels
			, uint32_t minBlockSize );
		/**
		*\brief
		*	Destructor.
		*	Reports memory leaks.
		*/
		SDAST_API ~BuddyAllocator();
		/**
		*\brief
		*	Allocates memory.
		*	Throws an ast::Exception if the size is larger than the pool, or if the pool is out of memory.
		*\param[in]	size
		*	The requested memory size.
		*\return
		*	The memory chunk.
		*/
		SDAST_API PointerType allocate( size_t size );
		/**
		*\brief
		*	Deallocates memory.
		*	Merges the freed block with its buddy when possible.
		*\param[in]	pointer
		*	The memory chunk.
		*\return
		*	\p false if the chunk was not allocated (double delete, which is logged).
		*/
		SDAST_API bool deallocate( PointerType pointer );
		/**
		*\brief
		*	Retrieves the pool size.
		*\return
		*	The pool total size.
		*/
		SDAST_API size_t getTotalSize()const;
		/**
		*\brief
		*	Retrieves the address of an offset in the pool.
		*\param[in]	offset
		*	The offset from the pool start.
		*\return
		*	The pointer.
		*/
		SDAST_API PointerType getPointer( uint32_t offset );
		/**
		*\brief
		*	Retrieves the offset of a pointer in the pool.
		*\param[in]	pointer
		*	The pointer, inside the pool.
		*\return
		*	The offset from the pool start.
		*/
		SDAST_API size_t getOffset( ConstPointerType pointer )const;

	private:
		uint32_t doGetLevel( size_t size )const;
		size_t doGetLevelSize( uint32_t level )const;
		uint32_t doAllocate( uint32_t level );
		void doMergeLevel( uint32_t index
			, uint32_t level );
		void doAddFree( uint32_t index
			, uint32_t level );
		void doRemoveFree( uint32_t index
			, uint32_t level );

	private:
		// Per min block state: FreeFlag | ( level + 1 ) for the start of a free block,
		// level + 1 for the start of an allocated block, 0 otherwise.
		static uint8_t constexpr FreeFlag = 0x80u;

	private:
		size_t m_size;
		std::unique_ptr< std::byte[] > m_memory;
		uint32_t m_numLevels;
		uint32_t m_minBlockSize;
		uint32_t m_numBlocks;
		std::unique_ptr< uint8_t[] > m_blockStates;
		std::unique_ptr< uint32_t[] > m_freePositions;
		std::vector< std::vector< uint32_t > > m_freeLists;
		size_t m_allocatedCount{};
	};

	class ShaderAllocator;

	/**
	*\brief
	*	The ShaderAllocator allocation strategies.
	*/
	enum class AllocationMode
	{
		eNone,	//!< No custom allocation, uses malloc/free.
		eIncremental,	//!< Linear allocation in 1MB chunks, memory is released when a ShaderAllocatorBlock is destroyed.
		eFragmented	//!< Allocation through buddy allocators (one per element size), memory is released on deallocation.
	};

	/**
	*\brief
	*	A position in the ShaderAllocator incremental memory.
	*/
	struct MemoryCursor
	{
		ptrdiff_t index{};	//!< The memory chunk index.
		size_t offset{};	//!< The offset in the memory chunk.
	};

	/**
	*\brief
	*	A scoped allocation block from a ShaderAllocator.
	*\remarks
	*	On destruction, frees what has been allocated through it (flushes back to the saved cursor in incremental mode).
	*/
	class ShaderAllocatorBlock
	{
	private:
		ShaderAllocatorBlock( ShaderAllocatorBlock const & rhs ) = delete;
		ShaderAllocatorBlock & operator=( ShaderAllocatorBlock const & rhs ) = delete;

	public:
		/**
		*\brief
		*	Constructor, saves the allocator's current cursor.
		*\param[in] allocator
		*	The parent allocator.
		*/
		SDAST_API explicit ShaderAllocatorBlock( ShaderAllocator & allocator )noexcept;
		/**
		*\brief
		*	Move constructor.
		*\param[in,out] rhs
		*	The moved block, left without allocator.
		*/
		SDAST_API ShaderAllocatorBlock( ShaderAllocatorBlock && rhs )noexcept;
		/**
		*\brief
		*	Move assignment operator.
		*\param[in,out] rhs
		*	The moved block, left without allocator.
		*\return
		*	A reference to this block.
		*/
		SDAST_API ShaderAllocatorBlock & operator=( ShaderAllocatorBlock && rhs )noexcept;
		/**
		*\brief
		*	Destructor, releases the memory allocated through this block.
		*/
		SDAST_API ~ShaderAllocatorBlock()noexcept;
		/**
		*\brief
		*	Allocates memory through the parent allocator.
		*\param[in] size
		*	The size of one element.
		*\param[in] count
		*	The number of elements.
		*\return
		*	The allocated memory.
		*/
		SDAST_API void * allocate( size_t size, size_t count = 1u );
		/**
		*\brief
		*	Deallocates memory through the parent allocator.
		*\param[in] mem
		*	The memory to deallocate.
		*\param[in] size
		*	The size of one element.
		*\param[in] count
		*	The number of elements.
		*/
		SDAST_API void deallocate( void * mem, size_t size, size_t count = 1u )noexcept;
		/**
		*\brief
		*	Computes the memory allocated in the parent allocator since this block's creation (incremental memory).
		*\return
		*	The size in bytes.
		*/
		SDAST_API size_t report()const;

	private:
		void doTrack( void * mem, size_t size, size_t count );
		void doUntrack( void const * mem )noexcept;
		size_t doGetHomeSlot( void const * mem )const noexcept;

	private:
		ShaderAllocator * m_allocator;
		MemoryCursor m_savedCursor{};
		struct Allocation
		{
			void * mem{};
			size_t size{};
			size_t count{};
		};
		// Open addressing (linear probing) table of the live allocations, indexed by address.
		std::vector< Allocation > m_allocated;
		size_t m_allocatedCount{};
	};

	/**
	*\brief
	*	The memory allocator used for shader AST entities (expressions, statements, ...).
	*/
	class ShaderAllocator
	{
		friend class ShaderAllocatorBlock;

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocationMode
		*	The allocation strategy.
		*/
		SDAST_API explicit ShaderAllocator( AllocationMode allocationMode = AllocationMode::eFragmented );
		~ShaderAllocator() = default;
		/**
		*\brief
		*	Allocates memory, depending on the allocation mode.
		*\param[in] size
		*	The size of one element.
		*\param[in] count
		*	The number of elements.
		*\return
		*	The allocated memory.
		*/
		SDAST_API void * allocate( size_t size, size_t count = 1u );
		/**
		*\brief
		*	Deallocates memory (no-op in incremental mode).
		*\param[in] mem
		*	The memory to deallocate.
		*\param[in] size
		*	The size of one element.
		*\param[in] count
		*	The number of elements (unused).
		*/
		SDAST_API void deallocate( void * mem, size_t size, size_t count = 1u )noexcept;
		/**
		*\brief
		*	Retrieves the current position in the incremental memory.
		*\return
		*	The cursor.
		*/
		SDAST_API MemoryCursor getCursor()const noexcept;
		/**
		*\brief
		*	Computes the incremental memory allocated since the given cursor.
		*\param[in] cursor
		*	The reference position.
		*\return
		*	The size in bytes.
		*/
		SDAST_API size_t getMemDiff( MemoryCursor const & cursor )const noexcept;
		/**
		*\brief
		*	Retrieves the maximum incremental memory used.
		*\return
		*	The size in bytes.
		*/
		SDAST_API size_t report()const;
		/**
		*\brief
		*	Creates an allocation block from this allocator.
		*\return
		*	The block.
		*/
		ShaderAllocatorBlockPtr getBlock()
		{
			return std::make_unique< ShaderAllocatorBlock >( *this );
		}

	private:
		struct Memory
		{
			static size_t constexpr BlockAllocSize = 1024 * 1024;

			Memory() = default;

			explicit Memory( size_t requested )
				: size{ std::max( requested, BlockAllocSize ) }
				, data{ std::make_unique_for_overwrite< std::byte[] >( this->size ) }
			{
			}

			size_t size{};
			std::unique_ptr< std::byte[] > data;
			size_t offset{};
		};

	private:
		void flushTo( MemoryCursor const & cursor )noexcept;

	private:
		AllocationMode m_allocationMode{};
		std::unordered_map< size_t, std::unique_ptr< BuddyAllocator > > m_buddies;
		std::vector< Memory > m_memory;
		std::vector< Memory > m_pending;
		Memory * m_currentMemory{};
		size_t m_maxAllocated{};
	};
}

#endif
