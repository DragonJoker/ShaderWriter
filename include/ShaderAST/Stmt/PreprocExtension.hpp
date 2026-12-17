/*
See LICENSE file in root folder
*/
#ifndef ___AST_PreprocExtension_H___
#define ___AST_PreprocExtension_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Preprocessor extension directive statement.
	*/
	class PreprocExtension
		: public Stmt
	{
	public:
		/**
		*\brief
		*	The extension status.
		*/
		enum class ExtStatus
		{
			eDisabled, //!< The extension is disabled.
			eEnabled, //!< The extension is enabled.
			eRequired, //!< The extension is required.
		};

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] name
		*	The extension name.
		*\param[in] status
		*	The extension status.
		*/
		SDAST_API PreprocExtension( StmtCache & stmtCache
			, std::string name
			, ExtStatus status );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the extension name.
		*\return
		*	The name.
		*/
		inline std::string const & getName()const
		{
			return m_name;
		}

		/**
		*\brief
		*	Retrieves the extension status.
		*\return
		*	The status.
		*/
		inline ExtStatus getStatus()const
		{
			return m_status;
		}

	private:
		std::string m_name;
		ExtStatus m_status;
	};
}

#endif
