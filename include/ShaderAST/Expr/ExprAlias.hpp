/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprAlias_H___
#define ___AST_ExprAlias_H___
#pragma once

#include "ExprBinary.hpp"
#include "ExprIdentifier.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Alias expression, binding an identifier to an aliased expression.
	*/
	class Alias
		: public Binary
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The alias identifier.
		*\param[in] rhs
		*	The aliased expression.
		*/
		SDAST_API Alias( ExprCache & exprCache
			, type::TypePtr type
			, IdentifierPtr lhs
			, ExprPtr rhs );

		/**
		*\brief
		*	Tells if the alias has an identifier.
		*\return
		*	\p true if the alias has an identifier.
		*/
		bool hasIdentifier()const noexcept
		{
			return getLHS() != nullptr;
		}

		/**
		*\brief
		*	Retrieves the alias identifier (requires hasIdentifier()).
		*\return
		*	The alias identifier (requires hasIdentifier()).
		*/
		Identifier const & getIdentifier()const noexcept
		{
			assert( hasIdentifier() );
			return *static_cast< Identifier const * >( Binary::getLHS() );
		}

		/**
		*\brief
		*	Retrieves the aliased expression.
		*\return
		*	The aliased expression.
		*/
		Expr const * getAliasedExpr()const noexcept
		{
			return Binary::getRHS();
		}

		/**
		*\brief
		*	Calls the visitor's visitAliasExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

	private:
		using Binary::getLHS;
		using Binary::getRHS;
	};
}

#endif
