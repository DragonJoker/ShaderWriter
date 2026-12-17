/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtLoop_H___
#define ___AST_StmtLoop_H___
#pragma once

#include "StmtCompound.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Base class for loop statements.
	*/
	class Loop
		: public Compound
	{
	public:
		/**
		*\brief
		*	Constructor for derived classes.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] size
		*	The size of the concrete statement object.
		*\param[in] kind
		*	The statement kind.
		*/
		SDAST_API explicit Loop( StmtCache & stmtCache
			, size_t size
			, Kind kind );
	};
}

#endif
