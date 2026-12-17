/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprIntrinsicCall_H___
#define ___AST_ExprIntrinsicCall_H___
#pragma once

#include "ExprList.hpp"
#include "ExprLiteral.hpp"

#include "EnumIntrinsic.hpp"
#include "IntrinsicCallHelpers.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Call to an intrinsic function.
	*/
	class IntrinsicCall
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The call result type.
		*\param[in] intrinsic
		*	The intrinsic function.
		*\param[in] argList
		*	The call arguments.
		*/
		SDAST_API IntrinsicCall( ExprCache & exprCache
			, type::TypePtr type
			, Intrinsic intrinsic
			, ExprList argList );

		/**
		*\brief
		*	Calls the visitor's visitIntrinsicCallExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the call arguments.
		*\return
		*	The call arguments.
		*/
		inline ExprList const & getArgList()const
		{
			return m_argList;
		}

		/**
		*\brief
		*	Retrieves the intrinsic function.
		*\return
		*	The intrinsic function.
		*/
		inline Intrinsic getIntrinsic()const
		{
			return m_intrinsic;
		}

	private:
		Intrinsic m_intrinsic;
		ExprList m_argList;
	};

	// Shader Invocation and Memory Control Functions

	/**
	*\brief
	*	Creates a call to the Intrinsic::eControlBarrier intrinsic (the scopes and semantics are passed as uint32_t literals).
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*@return
	*	void
	*@param[in] executionScope
	*	type::scope
	*@param[in] memoryScope
	*	type::scope
	*@param[in] semantics
	*	type::memorysemantics
	*/
	SDAST_API IntrinsicCallPtr makeControlBarrier( ExprCache & exprCache
		, type::TypesCache & typesCache
		, type::Scope executionScope
		, type::Scope memoryScope
		, type::MemorySemantics semantics );
	/**
	*\brief
	*	Creates a call to the Intrinsic::eMemoryBarrier intrinsic (the scope and semantics are passed as uint32_t literals).
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*@return
	*	void
	*@param[in] memoryScope
	*	type::scope
	*@param[in] semantics
	*	type::memorysemantics
	*/
	SDAST_API IntrinsicCallPtr makeMemoryBarrier( ExprCache & exprCache
		, type::TypesCache & typesCache
		, type::Scope memoryScope
		, type::MemorySemantics semantics );
}

#endif
