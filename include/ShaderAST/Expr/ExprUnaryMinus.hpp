/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprUnaryMinus_H___
#define ___AST_ExprUnaryMinus_H___
#pragma once

#include "ExprUnary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Unary minus expression (<tt>-operand</tt>).
	*/
	class UnaryMinus
		: public Unary
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The expression type.
		*\param[in] operand
		*	The operand.
		*/
		SDAST_API UnaryMinus( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr operand );

		/**
		*\brief
		*	Calls the visitor's visitUnaryMinusExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
