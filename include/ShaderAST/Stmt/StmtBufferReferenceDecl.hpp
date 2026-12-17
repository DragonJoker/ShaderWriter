/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtBufferReferenceDecl_H___
#define ___AST_StmtBufferReferenceDecl_H___
#pragma once

#include "Stmt.hpp"
#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a buffer reference type.
	*/
	class BufferReferenceDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The buffer reference type.
		*/
		SDAST_API explicit BufferReferenceDecl( StmtCache & stmtCache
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
		*	Retrieves the buffer reference type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

	private:
		type::TypePtr m_type{};
	};
}

#endif
