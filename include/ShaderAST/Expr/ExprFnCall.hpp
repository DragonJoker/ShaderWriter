/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprFnCall_H___
#define ___AST_ExprFnCall_H___
#pragma once

#include "ExprIdentifier.hpp"
#include "ExprList.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Function call expression.
	*/
	class FnCall
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor, for a free function call.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The call result type.
		*\param[in] fn
		*	The function identifier.
		*\param[in] argList
		*	The call arguments.
		*/
		SDAST_API FnCall( ExprCache & exprCache
			, type::TypePtr type
			, IdentifierPtr fn
			, ExprList argList );
		/**
		*\brief
		*	Constructor, for a member function call.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The call result type.
		*\param[in] fn
		*	The function identifier.
		*\param[in] instance
		*	The instance the function is called on (can be null).
		*\param[in] argList
		*	The call arguments.
		*/
		SDAST_API FnCall( ExprCache & exprCache
			, type::TypePtr type
			, IdentifierPtr fn
			, ExprPtr instance
			, ExprList argList );

		/**
		*\brief
		*	Calls the visitor's visitFnCallExpr function on this expression.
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
		*	Retrieves the function identifier.
		*\return
		*	The function identifier.
		*/
		inline Identifier const * getFn()const
		{
			return m_fn.get();
		}

		/**
		*\brief
		*	Tells if the call has an instance (member function call).
		*\return
		*	\p true if the call has an instance (member function call).
		*/
		inline bool isMember()const
		{
			return m_instance != nullptr;
		}

		/**
		*\brief
		*	Retrieves the instance the function is called on, null for a free function call.
		*\return
		*	The instance the function is called on, null for a free function call.
		*/
		inline Expr const * getInstance()const
		{
			return m_instance.get();
		}

	private:
		IdentifierPtr m_fn{};
		ExprList m_argList;
		ExprPtr m_instance{};
	};
}

#endif
