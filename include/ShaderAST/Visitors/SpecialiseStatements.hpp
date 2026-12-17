/*
See LICENSE file in root folder
*/
#ifndef ___SDW_SpecialiseStatements_H___
#define ___SDW_SpecialiseStatements_H___
#pragma once

#include "ShaderAST/Stmt/Stmt.hpp"

namespace ast
{
	/**
	*\brief
	*	Replaces the specialisation constants uses by literals holding their values.
	*\param[in] stmtCache
	*	The cache used to create the resulting statements.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] container
	*	The statements.
	*\param[in] specialisation
	*	The specialisation constants values (each declared constant must have a value, matched by its location).
	*\return
	*	The resulting statements.
	*/
	SDAST_API stmt::ContainerPtr specialiseStatements( stmt::StmtCache & stmtCache
		, expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, stmt::Container const & container
		, SpecialisationInfo const & specialisation );
}

#endif
