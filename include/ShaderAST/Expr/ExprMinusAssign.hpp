/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprMinusAssign_H___
#define ___AST_ExprMinusAssign_H___
#pragma once

#include "ExprAssign.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Subtraction assignment expression (<tt>lhs -= rhs</tt>).
	*/
	class MinusAssign
		: public Assign
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*/
		SDAST_API MinusAssign( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Calls the visitor's visitMinusAssignExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
