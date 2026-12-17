/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtOutputTessellationControlLayout_H___
#define ___AST_StmtOutputTessellationControlLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Tessellation control shader output layout declaration.
	*/
	class OutputTessellationControlLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The tessellation control output type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] order
		*	The primitive ordering.
		*\param[in] outputVertices
		*	The number of vertices in the output patch.
		*/
		SDAST_API OutputTessellationControlLayout( StmtCache & stmtCache
			, type::TypePtr type
			, type::PatchDomain domain
			, type::Partitioning partitioning
			, type::OutputTopology topology
			, type::PrimitiveOrdering order
			, uint32_t outputVertices );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the tessellation control output type.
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
		*	Retrieves the output topology.
		*\return
		*	The topology.
		*/
		type::OutputTopology getTopology()const
		{
			return m_topology;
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

		/**
		*\brief
		*	Retrieves the number of vertices in the output patch.
		*\return
		*	The count.
		*/
		uint32_t getOutputVertices()const
		{
			return m_outputVertices;
		}

	private:
		type::TypePtr m_type{};
		type::PatchDomain m_domain;
		type::Partitioning m_partitioning;
		type::OutputTopology m_topology;
		type::PrimitiveOrdering m_order;
		uint32_t m_outputVertices;
	};
}

#endif
