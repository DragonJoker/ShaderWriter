/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprAddAssign_H___
#define ___AST_ExprAddAssign_H___
#pragma once

#include "ExprAssign.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Addition assignment expression (<tt>lhs += rhs</tt>).
	*/
	class AddAssign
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
		SDAST_API AddAssign( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Calls the visitor's visitAddAssignExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
