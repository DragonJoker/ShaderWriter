/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprCopy_H___
#define ___AST_ExprCopy_H___
#pragma once

#include "ExprUnary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Copy expression, with the operand type.
	*/
	class Copy
		: public Unary
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] op
		*	The copied operand.
		*/
		SDAST_API explicit Copy( ExprCache & exprCache
			, ExprPtr op );

		/**
		*\brief
		*	Calls the visitor's visitCopyExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
