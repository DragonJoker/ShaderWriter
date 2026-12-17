/*
See LICENSE file in root folder
*/
#ifndef ___SDW_SelectEntryPoint_H___
#define ___SDW_SelectEntryPoint_H___
#pragma once

#include "ShaderAST/ShaderStlTypes.hpp"
#include "ShaderAST/Stmt/StmtFunctionDecl.hpp"

namespace ast
{
	/**
	*\brief
	*	Identifies an entry point, by stage and name.
	*/
	struct EntryPointConfig
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] pstage
		*	The entry point stage.
		*\param[in] pname
		*	The entry point function name, empty to select any entry point for the stage.
		*/
		explicit EntryPointConfig( ShaderStage pstage
			, std::string pname = {} )
			: stage{ pstage }
			, name{ std::move( pname ) }
		{
		}

		/**
		*\brief
		*	The entry point stage.
		*/
		ShaderStage stage;
		/**
		*\brief
		*	The entry point function name.
		*/
		std::string name;
	};
	/**
	*\brief
	*	A list of entry point configurations.
	*/
	using EntryPointConfigArray = Vector< EntryPointConfig >;

	/**
	*\brief
	*	Extracts the statements used by an entry point: the entry point function (renamed "main") and the functions, variables and declarations it uses.
	*	For the tessellation control stage, the patch routine is kept as well.
	*\param[in] stmtCache
	*	The cache used to create the resulting statements.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] config
	*	The entry point to select.
	*\param[in] stmt
	*	The source statements.
	*\return
	*	The selected statements.
	*/
	SDAST_API stmt::ContainerPtr selectEntryPoint( stmt::StmtCache & stmtCache
		, expr::ExprCache & exprCache
		, EntryPointConfig const & config
		, stmt::Container const & stmt );
	/**
	*\brief
	*	Lists the entry point functions declared directly in a container.
	*\param[in] stmt
	*	The container.
	*\return
	*	The entry points stages and names.
	*/
	SDAST_API EntryPointConfigArray listEntryPoints( stmt::Container const & stmt );
}

#endif
