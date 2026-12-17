/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprBinary_H___
#define ___AST_ExprBinary_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Base class for expressions with two operands.
	*/
	class Binary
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
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\param[in] kind
		*	The expression kind.
		*/
		SDAST_API Binary( ExprCache & exprCache
			, type::TypePtr type
			, ExprPtr lhs
			, ExprPtr rhs
			, Kind kind );

		/**
		*\brief
		*	Retrieves the left hand operand.
		*\return
		*	The left hand operand.
		*/
		inline Expr const * getLHS()const
		{
			return m_lhs.get();
		}

		/**
		*\brief
		*	Retrieves the right hand operand.
		*\return
		*	The right hand operand.
		*/
		inline Expr const * getRHS()const
		{
			return m_rhs.get();
		}

	private:
		ExprPtr m_lhs{};
		ExprPtr m_rhs{};
	};
}

#endif
