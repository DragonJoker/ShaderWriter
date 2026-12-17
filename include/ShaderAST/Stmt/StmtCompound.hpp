/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtCompound_H___
#define ___AST_StmtCompound_H___
#pragma once

#include "StmtContainer.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	A container statement that introduces a scope (a block).
	*/
	class Compound
		: public Container
	{
	protected:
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
		SDAST_API Compound( StmtCache & stmtCache
			, size_t size
			, Kind kind );

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit Compound( StmtCache & stmtCache );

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
