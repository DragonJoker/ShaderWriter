/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtBreak_H___
#define ___AST_StmtBreak_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Break statement.
	*/
	class Break
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] switchCaseBreak
		*	\p true if the break ends a switch case.
		*/
		SDAST_API explicit Break( StmtCache & stmtCache
			, bool switchCaseBreak );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Tells if the break ends a switch case.
		*\return
		*	\p true if it is a switch case break.
		*/
		bool isSwitchCaseBreak()const
		{
			return m_switchCaseBreak;
		}

	private:
		bool m_switchCaseBreak;
	};
}

#endif
