/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtComment_H___
#define ___AST_StmtComment_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Comment statement.
	*/
	class Comment
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] text
		*	The comment text.
		*/
		SDAST_API explicit Comment( StmtCache & stmtCache
			, std::string text );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the comment text.
		*\return
		*	The text.
		*/
		inline std::string const & getText()const noexcept
		{
			return m_text;
		}

	private:
		std::string m_text;
	};
}

#endif
