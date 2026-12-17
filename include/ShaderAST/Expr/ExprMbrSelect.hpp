/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprMbrSelect_H___
#define ___AST_ExprMbrSelect_H___
#pragma once

#include "ExprIdentifier.hpp"
#include "ExprUnary.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Structure member selection expression; its type is the member type (as a pointer type if the outer type is a pointer).
	*/
	class MbrSelect
		: public Expr
		, public var::FlagHolder
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] outer
		*	The outer (structure) expression.
		*\param[in] memberIndex
		*	The member index in the structure.
		*\param[in] memberFlags
		*	The variable flags for the member.
		*/
		SDAST_API MbrSelect( ExprCache & exprCache
			, ExprPtr outer
			, uint32_t memberIndex
			, uint64_t memberFlags );

		/**
		*\brief
		*	Calls the visitor's visitMbrSelectExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the outer expression type, as a structure type.
		*\return
		*	The outer expression type, as a structure type.
		*/
		SDAST_API type::StructPtr getOuterType()const;
		
		/**
		*\brief
		*	Retrieves the outer (structure) expression.
		*\return
		*	The outer (structure) expression.
		*/
		inline Expr const * getOuterExpr()const
		{
			return m_outer.get();
		}

		/**
		*\brief
		*	Retrieves the member index in the structure.
		*\return
		*	The member index in the structure.
		*/
		inline uint32_t getMemberIndex()const
		{
			return m_memberIndex;
		}

		/**
		*\brief
		*	Retrieves the variable flags for the member.
		*\return
		*	The variable flags for the member.
		*/
		//\return The variable flags for the member.
		inline uint64_t getMemberFlags()const
		{
			return var::FlagHolder::getFlags();
		}

	private:
		using var::FlagHolder::getFlags;

	private:
		ExprPtr m_outer{};
		uint32_t m_memberIndex;
	};
}

#endif
