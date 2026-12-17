/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtSimple_H___
#define ___AST_StmtSimple_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Expression statement.
	*/
	class Simple
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] expr
		*	The expression.
		*/
		SDAST_API explicit Simple( StmtCache & stmtCache
			, expr::ExprPtr expr );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the expression.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getExpr()const
		{
			return m_expr.get();
		}

	private:
		expr::ExprPtr m_expr{};
	};
}

#endif
