/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtStructureDecl_H___
#define ___AST_StmtStructureDecl_H___
#pragma once

#include "StmtCompound.hpp"
#include "StmtVariableDecl.hpp"

#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Structure type declaration.
	*/
	class StructureDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The structure type.
		*/
		SDAST_API explicit StructureDecl( StmtCache & stmtCache
			, type::StructPtr type );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the structure type.
		*\return
		*	The type.
		*/
		inline type::StructPtr getType()const
		{
			return m_type;
		}

	private:
		type::StructPtr m_type{};
	};
}

#endif
