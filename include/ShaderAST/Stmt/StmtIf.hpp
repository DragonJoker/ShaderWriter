/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtIf_H___
#define ___AST_StmtIf_H___
#pragma once

#include "StmtElse.hpp"
#include "StmtElseIf.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	If statement, with optional else-if and else blocks.
	*/
	class If
		: public Compound
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] ctrlExpr
		*	The condition.
		*/
		SDAST_API explicit If( StmtCache & stmtCache
			, expr::ExprPtr ctrlExpr );

		/**
		*\brief
		*	Creates the else block.
		*	Throws an ast::Exception if it already exists.
		*\return
		*	The created else block.
		*/
		SDAST_API Else * createElse();
		/**
		*\brief
		*	Creates and appends an else-if block.
		*\param[in] ctrlExpr
		*	The else-if condition.
		*\return
		*	The created else-if block.
		*/
		SDAST_API ElseIf * createElseIf( expr::ExprPtr ctrlExpr );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the condition.
		*\return
		*	The condition expression.
		*/
		inline expr::Expr const * getCtrlExpr()const noexcept
		{
			return m_ctrlExpr.get();
		}

		/**
		*\brief
		*	Retrieves the else block.
		*\return
		*	The else block, \p nullptr if none.
		*/
		inline Else const * getElse()const noexcept
		{
			return m_else.get();
		}

		/**
		*\brief
		*	Retrieves the else-if blocks.
		*\return
		*	The else-if blocks list.
		*/
		inline ElseIfList const & getElseIfList()const noexcept
		{
			return m_elseIfs;
		}

	private:
		expr::ExprPtr m_ctrlExpr{};
		ElsePtr m_else;
		ElseIfList m_elseIfs;
	};
}

#endif
