/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtInOutCallableDataVariableDecl_H___
#define ___AST_StmtInOutCallableDataVariableDecl_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of an input/output callable data variable (ray tracing).
	*/
	class InOutCallableDataVariableDecl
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
		*\param[in] location
		*	The location.
		*/
		SDAST_API InOutCallableDataVariableDecl( StmtCache & stmtCache
			, var::VariablePtr variable
			, uint32_t location );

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

		/**
		*\brief
		*	Retrieves the location.
		*\return
		*	The location.
		*/
		inline uint32_t getLocation()const
		{
			return m_location;
		}

	private:
		var::VariablePtr m_variable;
		uint32_t m_location;
	};
}

#endif
