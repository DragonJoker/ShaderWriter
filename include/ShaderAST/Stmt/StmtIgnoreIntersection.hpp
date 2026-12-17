/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtIgnoreIntersection_H___
#define ___AST_StmtIgnoreIntersection_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Ignore intersection statement (ray tracing).
	*/
	class IgnoreIntersection
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit IgnoreIntersection( StmtCache & stmtCache );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;
	};
}

#endif
