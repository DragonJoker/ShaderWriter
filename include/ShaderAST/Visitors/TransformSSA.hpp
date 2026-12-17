/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TransformSSA_H___
#define ___SDW_TransformSSA_H___
#pragma once

#include "ShaderAST/Stmt/StmtContainer.hpp"

namespace ast
{
	/**
	*\brief
	*	The data shared by the SSA transformation passes.
	*/
	struct SSAData
	{
		/**
		*\brief
		*	The last used variable ID.
		*/
		uint32_t nextVarId{};
		/**
		*\brief
		*	The last used temporary variable index (used to name them "tmp_<index>").
		*/
		uint32_t aliasId{};
	};

	/**
	*\brief
	*	Transforms statements towards static single assignment form, storing intermediate expressions in temporary (or alias) variables.
	*\param[in] stmtCache
	*	The cache used to create the resulting statements.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] container
	*	The statements.
	*\param[in,out] ssaData
	*	The variable and alias IDs, updated with the created variables.
	*\param[in] normaliseStructs
	*	Tells if the used structure types must be declared (in a dedicated container, at the beginning of the result).
	*\return
	*	The resulting statements.
	*/
	SDAST_API stmt::ContainerPtr transformSSA( stmt::StmtCache & stmtCache
		, expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, stmt::Container const & container
		, SSAData & ssaData
		, bool normaliseStructs );
}

#endif
