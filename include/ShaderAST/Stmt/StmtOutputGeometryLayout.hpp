/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtOutputGeometryLayout_H___
#define ___AST_StmtOutputGeometryLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Geometry shader output layout declaration.
	*/
	class OutputGeometryLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The geometry output type.
		*\param[in] layout
		*	The output primitive layout.
		*\param[in] primCount
		*	The maximum number of output vertices.
		*/
		SDAST_API OutputGeometryLayout( StmtCache & stmtCache
			, type::TypePtr type
			, type::OutputLayout layout
			, uint32_t primCount );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the geometry output type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the output primitive layout.
		*\return
		*	The layout.
		*/
		type::OutputLayout getLayout()const
		{
			return m_layout;
		}

		/**
		*\brief
		*	Retrieves the maximum number of output vertices.
		*\return
		*	The count.
		*/
		uint32_t getPrimCount()const
		{
			return m_primCount;
		}

	private:
		type::TypePtr m_type{};
		type::OutputLayout m_layout;
		uint32_t m_primCount;
	};
}

#endif
