/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprCast_H___
#define ___AST_ExprCast_H___
#pragma once

#include "ExprUnary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Cast expression, converting the operand to a destination type.
	*/
	class Cast
		: public Unary
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] dstType
		*	The destination type.
		*\param[in] operand
		*	The casted operand.
		*/
		SDAST_API Cast( ExprCache & exprCache
			, type::TypePtr dstType
			, ExprPtr operand );

		/**
		*\brief
		*	Calls the visitor's visitCastExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};

	/**
	*\brief
	*	Skips the nested cast expressions.
	*\param[in] expr
	*	The expression.
	*\return
	*	The first expression, starting from \p expr, that is not a cast.
	*/
	SDAST_API Expr const * removeCasts( Expr const & expr );
}

#endif
