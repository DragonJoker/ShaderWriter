/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtReturn_H___
#define ___AST_StmtReturn_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Return statement.
	*/
	class Return
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] expr
		*	The returned expression, may be \p nullptr.
		*/
		SDAST_API explicit Return( StmtCache & stmtCache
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
		*	Retrieves the returned expression.
		*\return
		*	The expression, \p nullptr if none.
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
