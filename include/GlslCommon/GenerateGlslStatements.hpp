/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GenerateGlslStatements_H___
#define ___SDW_GenerateGlslStatements_H___
#pragma once

#include "GlslStatementsHelpers.hpp"

#include <map>
#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <sstream>
#pragma warning( pop )

namespace glsl
{
	/**
	*\brief
	*	Generates the GLSL source of a statements container, with the location of each statement.
	*\param[in] config
	*	The GLSL generation configuration.
	*\param[in] intrinsics
	*	The shader requirements; only used when \p withExprColumns is \p true and \p stmt is a container
	*	without a \#version statement: in that case, a \#version directive, the \#extension directives for the
	*	required extensions (except GL_KHR_vulkan_glsl) and the quad_derivatives/full_quads layouts are written first.
	*\param[in] stmt
	*	The statements to write.
	*\param[in] withExprColumns
	*	\p true to record the columns range of each expression in the statements.
	*\return
	*	The generated source and statements list.
	*/
	SDWGLC_API Statements generateGlslStatements( StmtConfig const & config
		, IntrinsicsConfig const & intrinsics
		, ast::stmt::Container const & stmt
		, bool withExprColumns = false );
	/**
	*\brief
	*	Writes an expression as GLSL text.
	*\param[in] config
	*	The GLSL generation configuration.
	*\param[in] expr
	*	The expression.
	*\return
	*	The GLSL text of the expression.
	*/
	SDWGLC_API std::string getExprName( StmtConfig const & config
		, ast::expr::Expr const & expr );
}

#endif
