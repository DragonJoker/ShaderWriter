/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprLShift_H___
#define ___AST_ExprLShift_H___
#pragma once

#include "ExprBinary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Left shift expression (<tt>lhs \<\< rhs</tt>).
	*/
	class LShift
		: public Binary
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
		SDAST_API LShift( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Calls the visitor's visitLShiftExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
