/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtFor_H___
#define ___AST_StmtFor_H___
#pragma once

#include "StmtLoop.hpp"

#include "ShaderAST/Expr/ExprInit.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	For loop statement.
	*/
	class For
		: public Loop
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] initExpr
		*	The initialisation expression.
		*\param[in] ctrlExpr
		*	The loop condition.
		*\param[in] incrExpr
		*	The increment expression.
		*/
		SDAST_API For( StmtCache & stmtCache
			, expr::ExprPtr initExpr
			, expr::ExprPtr ctrlExpr
			, expr::ExprPtr incrExpr );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the initialisation expression.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getInitExpr()const
		{
			return m_initExpr.get();
		}

		/**
		*\brief
		*	Retrieves the loop condition.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getCtrlExpr()const
		{
			return m_ctrlExpr.get();
		}

		/**
		*\brief
		*	Retrieves the increment expression.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getIncrExpr()const
		{
			return m_incrExpr.get();
		}

	private:
		expr::ExprPtr m_initExpr{};
		expr::ExprPtr m_ctrlExpr{};
		expr::ExprPtr m_incrExpr{};
	};
}

#endif
