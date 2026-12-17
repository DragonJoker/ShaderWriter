/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtWhile_H___
#define ___AST_StmtWhile_H___
#pragma once

#include "StmtLoop.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	While loop statement.
	*/
	class While
		: public Loop
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] ctrlExpr
		*	The loop condition.
		*/
		SDAST_API explicit While( StmtCache & stmtCache
			, expr::ExprPtr ctrlExpr );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the control expression.
		*\return
		*	The control expression.
		*/
		inline expr::Expr const * getCtrlExpr()const
		{
			return m_ctrlExpr.get();
		}

	private:
		expr::ExprPtr m_ctrlExpr{};
	};
}

#endif
