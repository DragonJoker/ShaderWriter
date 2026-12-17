/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtInputGeometryLayout_H___
#define ___AST_StmtInputGeometryLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Geometry shader input layout declaration.
	*/
	class InputGeometryLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The geometry input type.
		*\param[in] layout
		*	The input primitive layout.
		*/
		SDAST_API InputGeometryLayout( StmtCache & stmtCache
			, type::TypePtr type
			, type::InputLayout layout );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the geometry input type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the input primitive layout.
		*\return
		*	The layout.
		*/
		type::InputLayout getLayout()const
		{
			return m_layout;
		}

	private:
		type::TypePtr m_type{};
		type::InputLayout m_layout;
	};
}

#endif
