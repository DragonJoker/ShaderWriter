/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprInit_H___
#define ___AST_ExprInit_H___
#pragma once

#include "ExprIdentifier.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Initialisation expression (variable initialised from a single expression).
	*/
	class Init
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor; the expression type is the identifier type if any, the initialiser type otherwise.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] identifier
		*	The initialised variable identifier (can be null).
		*\param[in] initialiser
		*	The initialiser.
		*/
		SDAST_API Init( ExprCache & exprCache
			, IdentifierPtr identifier
			, ExprPtr initialiser );

		/**
		*\brief
		*	Calls the visitor's visitInitExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Tells if the expression has an identifier.
		*\return
		*	\p true if the expression has an identifier.
		*/
		bool hasIdentifier()const noexcept
		{
			return m_identifier != nullptr;
		}

		/**
		*\brief
		*	Retrieves the initialised variable identifier (requires hasIdentifier()).
		*\return
		*	The initialised variable identifier (requires hasIdentifier()).
		*/
		Identifier const & getIdentifier()const noexcept
		{
			assert( hasIdentifier() );
			return *m_identifier;
		}

		/**
		*\brief
		*	Retrieves the initialiser.
		*\return
		*	The initialiser.
		*/
		inline Expr const * getInitialiser()const noexcept
		{
			return m_initialiser.get();
		}

	private:
		IdentifierPtr m_identifier{};
		ExprPtr m_initialiser{};
	};
}

#endif
