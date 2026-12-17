/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtFragmentLayout_H___
#define ___AST_StmtFragmentLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Fragment shader input layout declaration.
	*/
	class FragmentLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The fragment input type.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment shader invocations ordering.
		*/
		SDAST_API FragmentLayout( StmtCache & stmtCache
			, type::TypePtr type
			, FragmentOrigin origin
			, FragmentCenter center
			, InvocationOrdering ordering );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the fragment input type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the fragment coordinates origin.
		*\return
		*	The origin.
		*/
		FragmentOrigin getFragmentOrigin()const
		{
			return m_origin;
		}

		/**
		*\brief
		*	Retrieves the fragment coordinates center.
		*\return
		*	The center.
		*/
		FragmentCenter getFragmentCenter()const
		{
			return m_center;
		}

		/**
		*\brief
		*	Retrieves the invocations ordering.
		*\return
		*	The ordering.
		*/
		InvocationOrdering getOrdering()const
		{
			return m_ordering;
		}

	private:
		type::TypePtr m_type{};
		FragmentOrigin m_origin{ FragmentOrigin::eUpperLeft };
		FragmentCenter m_center{ FragmentCenter::eHalfPixel };
		InvocationOrdering m_ordering{ InvocationOrdering::eNone };
	};
}

#endif
