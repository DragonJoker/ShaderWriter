/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtElseIf_H___
#define ___AST_StmtElseIf_H___
#pragma once

#include "StmtCompound.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	class If;
	/**
	*\brief
	*	Else-if block of an If statement, created through If::createElseIf().
	*/
	class ElseIf
		: public Compound
	{
		friend class If;
		friend class StmtCache;

	private:
		SDAST_API explicit ElseIf( StmtCache & stmtCache
			, expr::ExprPtr ctrlExpr );

	public:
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
		inline expr::Expr const * getCtrlExpr()const
		{
			return m_ctrlExpr.get();
		}

	private:
		expr::ExprPtr m_ctrlExpr{};
	};
}

#endif
