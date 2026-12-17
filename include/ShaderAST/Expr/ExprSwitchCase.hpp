/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprSwitchCase_H___
#define ___AST_ExprSwitchCase_H___
#pragma once

#include "ExprLiteral.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Switch case label expression.
	*/
	class SwitchCase
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] label
		*	The case label literal.
		*/
		SDAST_API explicit SwitchCase( ExprCache & exprCache
			, LiteralPtr label );

		/**
		*\brief
		*	Calls the visitor's visitSwitchCaseExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the case label literal.
		*\return
		*	The case label literal.
		*/
		inline Literal * getLabel()const
		{
			return m_label.get();
		}

	private:
		LiteralPtr m_label{};
	};
}

#endif
