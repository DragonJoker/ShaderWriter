/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtDemote_H___
#define ___AST_StmtDemote_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Demote to helper invocation statement.
	*/
	class Demote
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit Demote( StmtCache & stmtCache );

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
