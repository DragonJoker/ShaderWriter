/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprUnary_H___
#define ___AST_ExprUnary_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Base class for expressions with one operand.
	*/
	class Unary
		: public Expr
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
		*\param[in] kind
		*	The expression kind.
		*/
		SDAST_API Unary( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr operand
			, Kind kind );
		/**
		*\brief
		*	Constructor, the expression type is the operand type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] operand
		*	The operand.
		*\param[in] kind
		*	The expression kind.
		*/
		SDAST_API Unary( ExprCache & exprCache
			, ExprPtr operand
			, Kind kind );

		/**
		*\brief
		*	Retrieves the operand.
		*\return
		*	The operand.
		*/
		inline Expr const * getOperand()const
		{
			return m_operand.get();
		}

	private:
		ExprPtr m_operand{};
	};
}

#endif
