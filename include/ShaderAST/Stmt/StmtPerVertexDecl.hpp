/*
See LICENSE file in root folder
*/
#ifndef ___AST_PerVertexDecl_H___
#define ___AST_PerVertexDecl_H___
#pragma once

#include "Stmt.hpp"
#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a per-vertex (gl_PerVertex like) builtin block.
	*/
	class PerVertexDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	The shader stage interface the block belongs to.
		*/
		enum Source
		{
			eVertexOutput, //!< Vertex shader output.
			eTessellationControlInput, //!< Tessellation control shader input.
			eTessellationControlOutput, //!< Tessellation control shader output.
			eTessellationEvaluationInput, //!< Tessellation evaluation shader input.
			eTessellationEvaluationOutput, //!< Tessellation evaluation shader output.
			eGeometryInput, //!< Geometry shader input.
			eGeometryOutput, //!< Geometry shader output.
			eMeshOutput, //!< Mesh shader output.
		};

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] source
		*	The shader stage interface.
		*\param[in] type
		*	The block type.
		*/
		SDAST_API PerVertexDecl( StmtCache & stmtCache
			, Source source
			, type::TypePtr type );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the shader stage interface.
		*\return
		*	The source.
		*/
		inline Source getSource()const
		{
			return m_source;
		}

		/**
		*\brief
		*	Retrieves the block type.
		*\return
		*	The type.
		*/
		inline type::TypePtr getType()const
		{
			return m_type;
		}

	private:
		Source m_source;
		type::TypePtr m_type{};
	};
}

#endif
