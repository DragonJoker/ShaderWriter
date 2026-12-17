/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprAssign_H___
#define ___AST_ExprAssign_H___
#pragma once

#include "ExprBinary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Assignment expression (<tt>lhs = rhs</tt>), also base class for compound assignments.
	*/
	class Assign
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
		*	The assigned operand.
		*\param[in] rhs
		*	The assigned value.
		*\param[in] kind
		*	The expression kind (Kind::eAssign or a compound assignment kind).
		*/
		SDAST_API Assign( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs
			, Kind kind = Kind::eAssign );

		/**
		*\brief
		*	Calls the visitor's visitAssignExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
