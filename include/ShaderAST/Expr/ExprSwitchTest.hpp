/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprSwitchTest_H___
#define ___AST_ExprSwitchTest_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Switch tested value expression.
	*/
	class SwitchTest
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] value
		*	The tested value.
		*/
		SDAST_API explicit SwitchTest( ExprCache & exprCache
			, ExprPtr value );

		/**
		*\brief
		*	Calls the visitor's visitSwitchTestExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the tested value.
		*\return
		*	The tested value.
		*/
		inline Expr const * getValue()const
		{
			return m_value.get();
		}

	private:
		ExprPtr m_value{};
	};
}

#endif
