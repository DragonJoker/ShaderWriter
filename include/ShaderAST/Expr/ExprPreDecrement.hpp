/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprPreDecrement_H___
#define ___AST_ExprPreDecrement_H___
#pragma once

#include "ExprUnary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Pre-decrement expression (<tt>--operand</tt>).
	*/
	class PreDecrement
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
		SDAST_API PreDecrement( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr operand );

		/**
		*\brief
		*	Calls the visitor's visitPreDecrementExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
