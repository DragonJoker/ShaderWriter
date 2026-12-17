/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprModulo_H___
#define ___AST_ExprModulo_H___
#pragma once

#include "ExprBinary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Modulo expression (<tt>lhs \% rhs</tt>).
	*/
	class Modulo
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
		SDAST_API Modulo( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Calls the visitor's visitModuloExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
