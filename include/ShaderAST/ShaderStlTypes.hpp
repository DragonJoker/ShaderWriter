/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ShaderStlTypes_H___
#define ___SDW_ShaderStlTypes_H___

#include "ShaderAST/ShaderAllocator.hpp"

#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace ast
{
	/**
	*\brief
	*	Transparent string hasher, allowing heterogeneous lookup with std::string_view.
	*/
	struct StringHash
	{
		using is_transparent = void;//!< Enables heterogeneous lookup.

		/**
		*\brief
		*	Computes the hash of a string.
		*\param[in] v
		*	The string.
		*\return
		*	The hash value.
		*/
		std::size_t operator()( std::string_view v )const
		{
			return std::hash<std::string_view>{}( v );
		}
	};

	/**
	*\brief
	*	STL compatible allocator, allocating through a ShaderAllocatorBlock.
	*\tparam TypeT
	*	The allocated elements type.
	*/
	template< typename TypeT >
	class StlAllocatorT
	{
	public:
		using value_type = TypeT;//!< The allocated elements type.
		using size_type = std::size_t;//!< The size type.
		using propagate_on_container_copy_assignment = std::true_type;//!< The allocator is propagated on container copy assignment.
		using propagate_on_container_move_assignment = std::true_type;//!< The allocator is propagated on container move assignment.
		using propagate_on_container_swap = std::true_type;//!< The allocator is propagated on container swap.
		using is_always_equal = std::true_type;//!< All instances compare equal.

		template< typename TypeU >
		friend class StlAllocatorT;

		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocation block used for allocations.
		*/
		StlAllocatorT( ast::ShaderAllocatorBlock * allocator )noexcept
			: m_allocator{ allocator }
		{
		}

		/**
		*\brief
		*	Conversion constructor, from an allocator of another type, sharing its allocation block.
		*\param[in] rhs
		*	The other allocator.
		*/
		template< typename TypeU >
		StlAllocatorT( const StlAllocatorT< TypeU > & rhs )noexcept
			: m_allocator{ rhs.m_allocator }
		{
		}

		/**
		*\brief
		*	Allocates memory for \p count elements.
		*\param[in] count
		*	The number of elements.
		*\return
		*	The allocated memory.
		*/
		value_type * allocate( size_type const count )
		{
			return reinterpret_cast< value_type * >( m_allocator->allocate( sizeof( value_type ), count ) );
		}

		/**
		*\brief
		*	Deallocates memory for \p count elements.
		*\param[in] value
		*	The memory to deallocate.
		*\param[in] count
		*	The number of elements.
		*/
		void deallocate( value_type * value, size_type const count )
		{
			m_allocator->deallocate( value, sizeof( value_type ), count );
		}

		/**
		*\brief
		*	Retrieves the allocation block.
		*\return
		*	The allocation block.
		*/
		ast::ShaderAllocatorBlock * getAllocator()const
		{
			return m_allocator;
		}

	private:
		ast::ShaderAllocatorBlock * m_allocator;
	};

	/**
	*\brief
	*	Equality operator, StlAllocatorT instances always compare equal.
	*\return
	*	\p true.
	*/
	template< typename TypeT >
	inline bool operator==( const StlAllocatorT< TypeT > &, const StlAllocatorT< TypeT > & )
	{
		return true;
	}

	/**
	*\brief
	*	Difference operator, StlAllocatorT instances always compare equal.
	*\return
	*	\p false.
	*/
	template< typename TypeT >
	inline bool operator!=( const StlAllocatorT< TypeT > &, const StlAllocatorT< TypeT > & )
	{
		return false;
	}

	/**
	*\brief
	*	StlAllocatorT for std::pair elements.
	*/
	template< typename FirstT, typename SecondT >
	using StlPairAllocatorT = StlAllocatorT< std::pair< FirstT, SecondT > >;

	/**
	*\brief
	*	StlAllocatorT for map elements (std::pair< KeyT const, ValueT >).
	*/
	template< typename KeyT, typename ValueT >
	using StlMapAllocatorT = StlPairAllocatorT< KeyT const, ValueT >;

	/**
	*\brief
	*	std::vector using StlAllocatorT.
	*/
	template< typename ValueT >
	using Vector = std::vector< ValueT, StlAllocatorT< ValueT > >;

	/**
	*\brief
	*	std::set using StlAllocatorT.
	*/
	template< typename ValueT, typename CompareT = std::less< ValueT > >
	using Set = std::set< ValueT, CompareT, StlAllocatorT< ValueT > >;

	/**
	*\brief
	*	std::unordered_set using StlAllocatorT.
	*/
	template< typename ValueT, typename HashT = std::hash< ValueT >, typename KeyEqualT = std::equal_to< ValueT > >
	using UnorderedSet = std::unordered_set< ValueT, HashT, KeyEqualT, StlAllocatorT< ValueT > >;

	/**
	*\brief
	*	std::map using StlAllocatorT.
	*/
	template< typename KeyT, typename ValueT, typename CompareT = std::less< KeyT > >
	using Map = std::map< KeyT, ValueT, CompareT, StlMapAllocatorT< KeyT, ValueT > >;

	/**
	*\brief
	*	std::unordered_map using StlAllocatorT.
	*/
	template< typename KeyT, typename ValueT, typename HashT = std::hash< KeyT >, typename KeyEqualT = std::equal_to< KeyT > >
	using UnorderedMap = std::unordered_map< KeyT, ValueT, HashT, KeyEqualT, StlMapAllocatorT< KeyT, ValueT > >;

	/**
	*\brief
	*	std::unordered_set of std::string, with heterogeneous lookup (default allocator).
	*/
	using UnorderedStringSet = std::unordered_set< std::string, StringHash, std::equal_to<> >;
}

#endif
