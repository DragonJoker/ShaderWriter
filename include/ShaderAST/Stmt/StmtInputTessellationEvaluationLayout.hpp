/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtInputTessellationEvaluationLayout_H___
#define ___AST_StmtInputTessellationEvaluationLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Tessellation evaluation shader input layout declaration.
	*/
	class InputTessellationEvaluationLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The tessellation evaluation input type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] order
		*	The primitive ordering.
		*/
		SDAST_API InputTessellationEvaluationLayout( StmtCache & stmtCache
			, type::TypePtr type
			, type::PatchDomain domain
			, type::Partitioning partitioning
			, type::PrimitiveOrdering order );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the tessellation evaluation input type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the patch domain.
		*\return
		*	The domain.
		*/
		type::PatchDomain getDomain()const
		{
			return m_domain;
		}

		/**
		*\brief
		*	Retrieves the tessellation partitioning.
		*\return
		*	The partitioning.
		*/
		type::Partitioning getPartitioning()const
		{
			return m_partitioning;
		}

		/**
		*\brief
		*	Retrieves the primitive ordering.
		*\return
		*	The ordering.
		*/
		type::PrimitiveOrdering getPrimitiveOrdering()const
		{
			return m_order;
		}

	private:
		type::TypePtr m_type{};
		type::PatchDomain m_domain;
		type::Partitioning m_partitioning;
		type::PrimitiveOrdering m_order;
	};
}

#endif
