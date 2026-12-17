/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtElse_H___
#define ___AST_StmtElse_H___
#pragma once

#include "StmtCompound.hpp"

namespace ast::stmt
{
	class If;
	/**
	*\brief
	*	Else block of an If statement, created through If::createElse().
	*/
	class Else
		: public Compound
	{
		friend class If;
		friend class StmtCache;

	private:
		SDAST_API explicit Else( StmtCache & stmtCache );

	public:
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
