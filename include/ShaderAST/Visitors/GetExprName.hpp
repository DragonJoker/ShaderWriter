/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GetExprName_H___
#define ___SDW_GetExprName_H___
#pragma once

#include "ShaderAST/Expr/ExprIdentifier.hpp"

namespace ast
{
	/**
	*\brief
	*	Lists the first identifier of each operand of a comma expression (recursively).
	*\param[in] expr
	*	The expression (if not a comma expression, it is processed as a single operand).
	*\return
	*	The identifiers.
	*/
	SDAST_API std::vector< expr::Identifier const * > listCommaIdentifiers( expr::Expr const & expr );
	/**
	*\brief
	*	Lists the identifiers in an expression.
	*	When \p kind is type::Kind::eUndefined, only the identifiers designating the expression itself are looked up (not the arguments, initialisers or operands of calls, constructors, ternaries).
	*\param[in] expr
	*	The expression.
	*\param[in] kind
	*	Only identifiers with this (non array) type kind are kept, all are kept if type::Kind::eUndefined.
	*\param[in] flag
	*	Only identifiers whose variable has this flag are kept, all are kept if var::Flag::eNone.
	*\return
	*	The identifiers.
	*/
	SDAST_API std::vector< expr::Identifier const * > listIdentifiers( expr::Expr const & expr
		, type::Kind kind = type::Kind::eUndefined
		, var::Flag flag = var::Flag::eNone );
	/**
	*\brief
	*	Retrieves the first identifier found by listIdentifiers.
	*\param[in] expr
	*	The expression.
	*\param[in] kind
	*	Only identifiers with this (non array) type kind are kept, all are kept if type::Kind::eUndefined.
	*\param[in] flag
	*	Only identifiers whose variable has this flag are kept, all are kept if var::Flag::eNone.
	*\return
	*	The identifier, \p nullptr if none was found.
	*/
	SDAST_API expr::Identifier const * findIdentifier( expr::Expr const & expr
		, type::Kind kind = type::Kind::eUndefined
		, var::Flag flag = var::Flag::eNone );
	/**
	*\brief
	*	Retrieves the variable name of the first identifier found by listIdentifiers.
	*\param[in] expr
	*	The expression.
	*\param[in] kind
	*	Only identifiers with this (non array) type kind are kept, all are kept if type::Kind::eUndefined.
	*\param[in] flag
	*	Only identifiers whose variable has this flag are kept, all are kept if var::Flag::eNone.
	*\return
	*	The name, empty if no identifier was found.
	*/
	SDAST_API std::string findName( expr::Expr const & expr
		, type::Kind kind = type::Kind::eUndefined
		, var::Flag flag = var::Flag::eNone );
}

#endif
