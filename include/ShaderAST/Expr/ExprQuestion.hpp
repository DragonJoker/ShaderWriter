/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprQuestion_H___
#define ___AST_ExprQuestion_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Ternary conditional expression (<tt>ctrl ? true : false</tt>).
	*/
	class Question
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The expression type.
		*\param[in] ctrlExpr
		*	The condition.
		*\param[in] trueExpr
		*	The expression used when the condition is true.
		*\param[in] falseExpr
		*	The expression used when the condition is false.
		*/
		SDAST_API Question( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr ctrlExpr
			, ExprPtr trueExpr
			, ExprPtr falseExpr );

		/**
		*\brief
		*	Calls the visitor's visitQuestionExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the condition.
		*\return
		*	The condition.
		*/
		inline Expr const * getCtrlExpr()const
		{
			return m_ctrlExpr.get();
		}

		/**
		*\brief
		*	Retrieves the expression used when the condition is true.
		*\return
		*	The expression used when the condition is true.
		*/
		inline Expr const * getTrueExpr()const
		{
			return m_trueExpr.get();
		}

		/**
		*\brief
		*	Retrieves the expression used when the condition is false.
		*\return
		*	The expression used when the condition is false.
		*/
		inline Expr const * getFalseExpr()const
		{
			return m_falseExpr.get();
		}

	private:
		ExprPtr m_ctrlExpr{};
		ExprPtr m_trueExpr{};
		ExprPtr m_falseExpr{};
	};
}

#endif
