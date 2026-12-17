/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprRShiftAssign_H___
#define ___AST_ExprRShiftAssign_H___
#pragma once

#include "ExprAssign.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Right shift assignment expression (<tt>lhs \>\>= rhs</tt>).
	*/
	class RShiftAssign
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
		SDAST_API RShiftAssign( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Calls the visitor's visitRShiftAssignExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
