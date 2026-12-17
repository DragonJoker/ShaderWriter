/*
See LICENSE file in root folder
*/
#ifndef ___AST_PreprocVersion_H___
#define ___AST_PreprocVersion_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Preprocessor version directive statement.
	*/
	class PreprocVersion
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] name
		*	The version string.
		*/
		SDAST_API explicit PreprocVersion( StmtCache & stmtCache
			, std::string name );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the version string.
		*\return
		*	The version string.
		*/
		inline std::string const & getName()const
		{
			return m_name;
		}

	private:
		std::string m_name;
	};
}

#endif
