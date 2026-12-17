/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeArray_H___
#define ___AST_TypeArray_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	static uint32_t constexpr NotArray = 0u;//!< Array size value meaning the type is not an array.
	static uint32_t constexpr UnknownArraySize = ~0u;//!< Array size value for runtime sized (unsized) arrays.

	/**
	*\brief
	*	Array type (Kind::eArray), holding an element type and an array size.
	*/
	class Array
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The element type.
		*\param[in] arraySize
		*	The array size, must not be NotArray (throws otherwise).
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*/
		SDAST_API explicit Array( TypePtr type
			, uint32_t arraySize
			, bool explicitLayout );
		/**
		*\brief
		*	Constructor for a struct member array type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] index
		*	The member index in the parent struct.
		*\param[in] type
		*	The element type.
		*\param[in] nonMbr
		*	The equivalent non member array type, from which the array size is taken.
		*/
		SDAST_API Array( Struct * parent
			, uint32_t index
			, TypePtr type
			, ArrayPtr nonMbr );
		/**
		*\brief
		*	Constructor for a struct member array type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] index
		*	The member index in the parent struct.
		*\param[in] type
		*	The element type.
		*\param[in] nonMbr
		*	The equivalent non member array type, from which the array size is taken.
		*/
		SDAST_API Array( Struct & parent
			, uint32_t index
			, TypePtr type
			, ArrayPtr nonMbr );

		/**
		*\brief
		*	Retrieves the element type.
		*\return
		*	The element type.
		*/
		inline TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the array size.
		*\return
		*	The array size (UnknownArraySize for runtime sized arrays).
		*/
		inline uint32_t getArraySize()const
		{
			return m_arraySize;
		}

	private:
		TypePtr m_type{};
		uint32_t m_arraySize;
	};
	using ArrayPtr = Array *;

	/**
	*\brief
	*	Computes the hash of an array type from its components.
	*\param[in] type
	*	The element type.
	*\param[in] arraySize
	*	The array size.
	*\param[in] needsExplicitLayout
	*	Tells if the type requires an explicit memory layout.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, uint32_t arraySize
		, bool needsExplicitLayout )noexcept;

	/**
	*\brief
	*	Compares two array types.
	*\param[in] lhs, rhs
	*	The array types to compare.
	*\return
	*	\p true if the element types are equal and the array sizes match.
	*/
	SDAST_API bool operator==( Array const & lhs, Array const & rhs )noexcept;
}

#endif
