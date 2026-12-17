/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprAggrInit_H___
#define ___AST_ExprAggrInit_H___
#pragma once

#include "ExprIdentifier.hpp"
#include "ExprList.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Aggregate initialisation expression (array or structure initialised from a list of expressions).
	*/
	class AggrInit
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor, initialising a variable; the expression type is the identifier type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] identifier
		*	The initialised variable identifier.
		*\param[in] initialisers
		*	The initialisers.
		*/
		SDAST_API AggrInit( ExprCache & exprCache
			, IdentifierPtr identifier
			, ExprList initialisers );
		/**
		*\brief
		*	Constructor, without identifier.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The expression type.
		*\param[in] initialisers
		*	The initialisers.
		*/
		SDAST_API AggrInit( ExprCache & exprCache
			, type::TypePtr type
			, ExprList initialisers );

		/**
		*\brief
		*	Calls the visitor's visitAggrInitExpr function on this expression.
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
		*	Retrieves the initialisers.
		*\return
		*	The initialisers.
		*/
		ExprList const & getInitialisers()const noexcept
		{
			return m_initialisers;
		}

	private:
		IdentifierPtr m_identifier;
		ExprList m_initialisers;
	};
}

#endif
