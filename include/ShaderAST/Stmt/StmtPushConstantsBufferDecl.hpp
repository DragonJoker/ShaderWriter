/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtPushConstantsBufferDecl_H___
#define ___AST_StmtPushConstantsBufferDecl_H___
#pragma once

#include "StmtCompound.hpp"
#include "StmtVariableDecl.hpp"

#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Push constants buffer declaration, holding its members variable declarations.
	*/
	class PushConstantsBufferDecl
		: public Compound
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] name
		*	The buffer name.
		*\param[in] layout
		*	The buffer memory layout.
		*/
		SDAST_API PushConstantsBufferDecl( StmtCache & stmtCache
			, std::string name
			, type::MemoryLayout layout );
		/**
		*\brief
		*	Adds a member variable declaration.
		*\param[in] decl
		*	The variable declaration.
		*/
		SDAST_API void add( VariableDeclPtr decl );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the buffer name.
		*\return
		*	The name.
		*/
		inline std::string const & getName()const
		{
			return m_name;
		}

		/**
		*\brief
		*	Retrieves the buffer memory layout.
		*\return
		*	The memory layout.
		*/
		inline type::MemoryLayout getMemoryLayout()const
		{
			return m_layout;
		}

	private:
		using Compound::addStmt;

	private:
		std::string m_name;
		type::MemoryLayout m_layout;
	};
}

#endif
