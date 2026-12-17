/*
See LICENSE file in root folder
*/
#ifndef ___SDW_WriterGlsl_H___
#define ___SDW_WriterGlsl_H___

#include <ShaderAST/ShaderASTPrerequisites.hpp>
#include <GlslCommon/GlslStatementsHelpers.hpp>

/**
*\def SDWGLSL_API
*\brief
*	Import/export macro for the CompilerGlsl library (empty for static builds and non Windows platforms).
*/
#if defined( CompilerGlsl_Static )
#	define SDWGLSL_API
#elif defined( _WIN32 )
#	if defined( CompilerGlsl_Exports )
#		define SDWGLSL_API __declspec( dllexport )
#	else
#		define SDWGLSL_API __declspec( dllimport )
#	endif
#else
#	define SDWGLSL_API
#endif

namespace glsl
{
	/**
	*\brief
	*	The GLSL compiler configuration.
	*/
	using GlslConfig = StmtConfig;

	/**
	*\return
	*	The version of the CompilerGlsl library.
	*/
	SDWGLSL_API ast::LibraryVersion getCompilerVersion();

	/**
	*\brief
	*	Compiles already preprocessed shader statements to GLSL.
	*\remarks
	*	Gathers the shader requirements, checks them against \p config, adapts the statements to GLSL,
	*	simplifies and specialises them, then generates the source.
	*\param[in] shader
	*	The shader (gives the types cache).
	*\param[in,out] preprocessResult
	*	The preprocessed statements; its caches receive the new statements and expressions.
	*\param[in] stage
	*	The shader stage.
	*\param[in] specialisation
	*	The specialisation constants values.
	*\param[in,out] config
	*	The GLSL configuration; its shaderStage is set to \p stage, its extension sets are updated.
	*\return
	*	The GLSL source.
	*\exception UnsupportedExtensionException
	*	If the shader needs a version or an extension that \p config doesn't allow.
	*/
	SDWGLSL_API std::string compilePreprocessedGlsl( ast::Shader const & shader
		, ast::PreprocessResult & preprocessResult
		, ast::ShaderStage stage
		, ast::SpecialisationInfo const & specialisation
		, GlslConfig & config );
	/**
	*\brief
	*	Preprocesses the given statements then compiles them to GLSL (see compilePreprocessedGlsl).
	*\param[in,out] allocator
	*	The allocator used by the preprocessing.
	*\param[in] shader
	*	The shader.
	*\param[in] statements
	*	The statements to compile (must not be null).
	*\param[in] stage
	*	The shader stage.
	*\param[in] specialisation
	*	The specialisation constants values.
	*\param[in,out] config
	*	The GLSL configuration, updated as in compilePreprocessedGlsl.
	*\return
	*	The GLSL source.
	*/
	SDWGLSL_API std::string compileGlsl( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const * statements
		, ast::ShaderStage stage
		, ast::SpecialisationInfo const & specialisation
		, GlslConfig & config );
	/**
	*\brief
	*	Compiles the shader's entry point for its own stage (shader.getType()) to GLSL.
	*\param[in,out] allocator
	*	The allocator used for the entry point selection and the preprocessing.
	*\param[in] shader
	*	The shader.
	*\param[in] specialisation
	*	The specialisation constants values.
	*\param[in,out] config
	*	The GLSL configuration, updated as in compilePreprocessedGlsl.
	*\return
	*	The GLSL source, an empty string if the shader has no entry point for its stage.
	*/
	SDWGLSL_API std::string compileGlsl( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::SpecialisationInfo const & specialisation
		, GlslConfig & config );
}

#endif
