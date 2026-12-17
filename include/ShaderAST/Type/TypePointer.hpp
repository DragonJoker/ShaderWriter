/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypePointer_H___
#define ___AST_TypePointer_H___
#pragma once

#include "TypeArray.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Pointer type (Kind::ePointer), pointing to a type in a given storage class.
	*/
	class Pointer
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] pointerType
		*	The pointed type.
		*\param[in] storage
		*	The storage class of the pointed data.
		*\param[in] isForward
		*	Tells if the pointer is a forward pointer.
		*/
		SDAST_API Pointer( TypePtr pointerType
			, Storage storage
			, bool isForward );

		/**
		*\brief
		*	Retrieves the storage class.
		*\return
		*	The storage class.
		*/
		Storage getStorage()const
		{
			return m_storage;
		}

		/**
		*\brief
		*	Retrieves the pointed type.
		*\return
		*	The pointed type.
		*/
		TypePtr getPointerType()const
		{
			return m_pointerType;
		}

		/**
		*\brief
		*	Tells if the pointer is a forward pointer.
		*\return
		*	\p true for a forward pointer.
		*/
		bool isForward()const
		{
			return m_isForward;
		}

	private:
		TypePtr m_pointerType{};
		Storage m_storage;
		bool m_isForward;
	};
	using PointerPtr = Pointer *;//!< Pointer to a Pointer.

	/**
	*\brief
	*	Computes the pointer indirection level of a type.
	*\param[in] pointerType
	*	The type.
	*\return
	*	The number of nested pointer types (0 if \p pointerType is not a pointer).
	*/
	SDAST_API uint32_t getPointerLevel( TypePtr pointerType );
	/**
	*\brief
	*	Computes the hash of a pointer type from its components.
	*\param[in] pointerType
	*	The pointed type.
	*\param[in] storage
	*	The storage class.
	*\param[in] isForward
	*	The forward pointer status.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr pointerType
		, Storage storage
		, bool isForward );

	/**
	*\brief
	*	Compares two pointer types.
	*\param[in] lhs,rhs
	*	The pointer types to compare.
	*\return
	*	\p true if the pointed types are equal and the storage classes and forward statuses match.
	*/
	SDAST_API bool operator==( Pointer const & lhs, Pointer const & rhs );
}

#endif
