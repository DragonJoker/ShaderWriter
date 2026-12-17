/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtTerminateInvocation_H___
#define ___AST_StmtTerminateInvocation_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Terminate invocation statement.
	*/
	class TerminateInvocation
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit TerminateInvocation( StmtCache & stmtCache );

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
