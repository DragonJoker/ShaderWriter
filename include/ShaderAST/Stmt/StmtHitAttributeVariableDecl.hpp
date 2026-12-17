/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtHitAttributeVariableDecl_H___
#define ___AST_StmtHitAttributeVariableDecl_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a hit attribute variable (ray tracing).
	*/
	class HitAttributeVariableDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] variable
		*	The declared variable.
		*/
		SDAST_API explicit HitAttributeVariableDecl( StmtCache & stmtCache
			, var::VariablePtr variable );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the declared variable.
		*\return
		*	The variable.
		*/
		inline var::VariablePtr getVariable()const
		{
			return m_variable;
		}

	private:
		var::VariablePtr m_variable;
	};
}

#endif
