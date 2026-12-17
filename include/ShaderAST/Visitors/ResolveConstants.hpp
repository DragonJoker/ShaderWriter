/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ResolveConstants_H___
#define ___SDW_ResolveConstants_H___
#pragma once

#include "ShaderAST/ShaderStlTypes.hpp"
#include "ShaderAST/Expr/ExprIntrinsicCall.hpp"
#include "ShaderAST/Expr/ExprList.hpp"

namespace ast
{
	/**
	*\brief
	*	Evaluates constant expressions in statements, replacing constant variables by their values when possible, and removing if branches whose condition is a literal.
	*\param[in] stmtCache
	*	The cache used to create the resulting statements.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] stmt
	*	The statements.
	*\return
	*	The resulting statements.
	*/
	SDAST_API stmt::ContainerPtr resolveConstants( stmt::StmtCache & stmtCache
		, expr::ExprCache & exprCache
		, stmt::Container const & stmt );
	/**
	*\brief
	*	Evaluates the constant parts of an expression.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] expr
	*	The expression.
	*\return
	*	The resulting expression.
	*/
	SDAST_API expr::ExprPtr resolveConstants( expr::ExprCache & exprCache
		, expr::Expr const & expr );
}

#endif
