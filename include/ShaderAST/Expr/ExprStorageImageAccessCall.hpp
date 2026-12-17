/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprImageAccessCall_H___
#define ___AST_ExprImageAccessCall_H___
#pragma once

#include "ExprList.hpp"
#include "EnumStorageImageAccess.hpp"
#include "IntrinsicCallHelpers.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Call to a storage image access function.
	*/
	class StorageImageAccessCall
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The call result type.
		*\param[in] imageAccess
		*	The storage image access function.
		*\param[in] argList
		*	The call arguments.
		*/
		SDAST_API StorageImageAccessCall( ExprCache & exprCache
			, type::TypePtr type
			, StorageImageAccess imageAccess
			, ExprList argList );

		/**
		*\brief
		*	Calls the visitor's visitImageAccessCallExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the call arguments.
		*\return
		*	The call arguments.
		*/
		inline ExprList const & getArgList()const
		{
			return m_argList;
		}

		/**
		*\brief
		*	Retrieves the storage image access function.
		*\return
		*	The storage image access function.
		*/
		inline StorageImageAccess getImageAccess()const
		{
			return m_imageAccess;
		}

	private:
		StorageImageAccess m_imageAccess;
		ExprList m_argList;
	};
}

#endif
