/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtTerminateRay_H___
#define ___AST_StmtTerminateRay_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Terminate ray statement (ray tracing).
	*/
	class TerminateRay
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit TerminateRay( StmtCache & stmtCache );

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
