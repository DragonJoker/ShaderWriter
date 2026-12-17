/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtSwitch_H___
#define ___AST_StmtSwitch_H___
#pragma once

#include "StmtCompound.hpp"

#include "StmtSwitchCase.hpp"
#include "ShaderAST/Expr/ExprSwitchTest.hpp"

namespace ast::stmt
{
	class SwitchCase;

	/**
	*\brief
	*	Switch statement, holding its case blocks.
	*/
	class Switch
		: public Compound
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] testExpr
		*	The tested expression.
		*/
		SDAST_API explicit Switch( StmtCache & stmtCache
			, expr::SwitchTestPtr testExpr );

		/**
		*\brief
		*	Creates and appends a case block.
		*\param[in] label
		*	The case label.
		*\return
		*	The created case block.
		*/
		SDAST_API SwitchCase * createCase( expr::SwitchCasePtr label );
		/**
		*\brief
		*	Creates and appends a default case block.
		*\return
		*	The created case block.
		*/
		SDAST_API SwitchCase * createDefault();

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the tested expression.
		*\return
		*	The expression.
		*/
		inline expr::SwitchTest * getTestExpr()const
		{
			return m_testExpr.get();
		}

	private:
		using Compound::addStmt;

	private:
		expr::SwitchTestPtr m_testExpr{};
	};
}

#endif
