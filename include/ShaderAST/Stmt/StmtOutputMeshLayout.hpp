/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtOutputMeshLayout_H___
#define ___AST_StmtOutputMeshLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Mesh shader output layout declaration.
	*/
	class OutputMeshLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The mesh output type.
		*\param[in] topology
		*	The output topology.
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*/
		SDAST_API OutputMeshLayout( StmtCache & stmtCache
			, type::TypePtr type
			, type::OutputTopology topology
			, uint32_t maxVertices
			, uint32_t maxPrimitives );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the mesh output type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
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
		*	Retrieves the maximum number of output vertices.
		*\return
		*	The count.
		*/
		uint32_t getMaxVertices()const
		{
			return m_maxVertices;
		}

		/**
		*\brief
		*	Retrieves the maximum number of output primitives.
		*\return
		*	The count.
		*/
		uint32_t getMaxPrimitives()const
		{
			return m_maxPrimitives;
		}

	private:
		type::TypePtr m_type{};
		type::OutputTopology m_topology;
		uint32_t m_maxVertices;
		uint32_t m_maxPrimitives;
	};
}

#endif
