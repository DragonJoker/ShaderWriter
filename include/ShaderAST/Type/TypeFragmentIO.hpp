/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeFragmentIO_H___
#define ___AST_TypeFragmentIO_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Fragment shader input type (Kind::eFragmentInput), holding the fragment coordinates layout and invocation ordering.
	*/
	struct FragmentInput
		: public Type
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment invocations ordering.
		*/
		SDAST_API FragmentInput( TypePtr type
			, FragmentOrigin origin
			, FragmentCenter center
			, InvocationOrdering ordering );

		/**
		*\brief
		*	Retrieves the wrapped input type.
		*\return
		*	The input type.
		*/
		TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the fragment coordinates origin.
		*\return
		*	The origin.
		*/
		FragmentOrigin getOrigin()const
		{
			return m_origin;
		}

		/**
		*\brief
		*	Retrieves the fragment coordinates center.
		*\return
		*	The center.
		*/
		FragmentCenter getCenter()const
		{
			return m_center;
		}

		/**
		*\brief
		*	Retrieves the fragment invocations ordering.
		*\return
		*	The ordering.
		*/
		InvocationOrdering getOrdering()const
		{
			return m_ordering;
		}

	private:
		TypePtr m_type{};
		FragmentOrigin m_origin;
		FragmentCenter m_center;
		InvocationOrdering m_ordering;
	};
	using FragmentInputPtr = FragmentInput *;//!< Pointer to a FragmentInput.

	/**
	*\brief
	*	Computes the hash of a fragment input type from its components.
	*\param[in] type
	*	The wrapped input type.
	*\param[in] origin
	*	The fragment coordinates origin.
	*\param[in] center
	*	The fragment coordinates center.
	*\param[in] ordering
	*	The fragment invocations ordering.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, FragmentOrigin origin
		, FragmentCenter center
		, InvocationOrdering ordering );
}

#endif
