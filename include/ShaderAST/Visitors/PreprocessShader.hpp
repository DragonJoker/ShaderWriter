/*
See LICENSE file in root folder
*/
#ifndef ___SDW_PreprocessShader_H___
#define ___SDW_PreprocessShader_H___
#pragma once

#include "ShaderAST/Expr/ExprCache.hpp"
#include "ShaderAST/Stmt/StmtCache.hpp"
#include "ShaderAST/Visitors/TransformSSA.hpp"

#include <utility>

namespace ast
{
	/**
	*\brief
	*	The result of preprocessShader: the processed statements, and the caches holding them.
	*/
	struct PreprocessResult
	{
		PreprocessResult( PreprocessResult const & ) = delete;
		PreprocessResult & operator=( PreprocessResult const & ) = delete;

		/**
		*\brief
		*	Move constructor.
		*/
		PreprocessResult( PreprocessResult && )noexcept = default;
		/**
		*\brief
		*	Move assignment operator.
		*\return
		*	A reference to this object.
		*/
		PreprocessResult & operator=( PreprocessResult && )noexcept = default;
		/**
		*\brief
		*	Constructor, creates the caches and initialises the SSA data from the shader's variable IDs.
		*\param[in] allocator
		*	The allocation block used by the caches.
		*\param[in] shader
		*	The source shader.
		*/
		SDAST_API PreprocessResult( ShaderAllocatorBlock & allocator
			, Shader const & shader );

		ast::SSAData ssaData;	//!< The SSA transformation data.
		std::unique_ptr< ast::stmt::StmtCache > stmtCache;	//!< The cache holding the processed statements.
		std::unique_ptr< ast::expr::ExprCache > exprCache;	//!< The cache holding the processed expressions.
		ast::stmt::ContainerPtr statements;	//!< The processed statements.
	};

	/**
	*\brief
	*	Preprocesses statements of a shader: applies transformSSA (with structures normalisation), then simplify, then resolveConstants.
	*\param[in] allocator
	*	The allocation block used by the result caches.
	*\param[in] shader
	*	The shader.
	*\param[in] stmt
	*	The statements to process.
	*\return
	*	The processed statements and their caches.
	*/
	SDAST_API PreprocessResult preprocessShader( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const & stmt );
}

#endif
