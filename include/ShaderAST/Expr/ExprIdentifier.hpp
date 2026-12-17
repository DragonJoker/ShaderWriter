/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprIdentifier_H___
#define ___AST_ExprIdentifier_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Identifier expression, referencing a variable.
	*/
	class Identifier
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor; the expression type is the variable type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] var
		*	The variable.
		*/
		SDAST_API Identifier( ExprCache & exprCache
			, type::TypesCache & typesCache
			, var::VariablePtr var );
		/**
		*\brief
		*	Copy constructor, into the given expressions cache.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] rhs
		*	The copied identifier.
		*/
		SDAST_API Identifier( ExprCache & exprCache
			, Identifier const & rhs );

		/**
		*\brief
		*	Calls the visitor's visitIdentifierExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the variable.
		*\return
		*	The variable.
		*/
		inline var::VariablePtr getVariable()const
		{
			return m_var;
		}

	private:
		var::VariablePtr m_var;
	};
}

#endif
