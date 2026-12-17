/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtInOutVariableDecl_H___
#define ___AST_StmtInOutVariableDecl_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a shader input or output variable.
	*/
	class InOutVariableDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\param[in] streamIndex
		*	The geometry shader output stream index.
		*\param[in] blendIndex
		*	The fragment shader output blend index.
		*/
		SDAST_API InOutVariableDecl( StmtCache & stmtCache
			, var::VariablePtr variable
			, uint32_t location
			, uint32_t streamIndex
			, uint32_t blendIndex );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the declared variable.
		*\return
		*	The variable.
		*/
		inline var::VariablePtr getVariable()const
		{
			return m_variable;
		}

		/**
		*\brief
		*	Retrieves the location.
		*\return
		*	The location.
		*/
		inline uint32_t getLocation()const
		{
			return m_location;
		}

		/**
		*\brief
		*	Retrieves the geometry shader output stream index.
		*\return
		*	The stream index.
		*/
		inline uint32_t getStreamIndex()const
		{
			return m_streamIndex;
		}

		/**
		*\brief
		*	Retrieves the fragment shader output blend index.
		*\return
		*	The blend index.
		*/
		inline uint32_t getBlendIndex()const
		{
			return m_blendIndex;
		}

	private:
		var::VariablePtr m_variable;
		uint32_t m_location;
		uint32_t m_streamIndex;
		uint32_t m_blendIndex;
	};
}

#endif
