/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprSwizzle_H___
#define ___AST_ExprSwizzle_H___
#pragma once

#include "Expr.hpp"
#include "SwizzleKind.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Vector swizzle expression; its type is a scalar or vector of the outer scalar type, with the swizzle components count.
	*/
	class Swizzle
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] outer
		*	The swizzled expression.
		*\param[in] swizzle
		*	The swizzle.
		*/
		SDAST_API Swizzle( ExprCache & exprCache
			, ExprPtr outer
			, SwizzleKind swizzle );

		/**
		*\brief
		*	Calls the visitor's visitSwizzleExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the swizzled expression.
		*\return
		*	The swizzled expression.
		*/
		inline Expr const * getOuterExpr()const
		{
			return m_outer.get();
		}

		/**
		*\brief
		*	Retrieves the swizzle.
		*\return
		*	The swizzle.
		*/
		inline SwizzleKind getSwizzle()const
		{
			return m_swizzle;
		}

	private:
		ExprPtr m_outer{};
		SwizzleKind m_swizzle;
	};
}

#endif
