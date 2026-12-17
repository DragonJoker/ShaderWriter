/*
See LICENSE file in root folder
*/
#ifndef ___SDW_WriterHlsl_H___
#define ___SDW_WriterHlsl_H___

#include <ShaderAST/ShaderASTPrerequisites.hpp>

/**
*\def SDWHLSL_API
*\brief
*	Import/export macro for the CompilerHlsl library (empty for static builds and non Windows platforms).
*/
#if defined( CompilerHlsl_Static )
#	define SDWHLSL_API
#elif defined( _WIN32 )
#	if defined( CompilerHlsl_Exports )
#		define SDWHLSL_API __declspec( dllexport )
#	else
#		define SDWHLSL_API __declspec( dllimport )
#	endif
#else
#	define SDWHLSL_API
#endif

/**
*\brief
*	HLSL compiler.
*/
namespace hlsl
{
	/**
	*\brief
	*	Builds a shader model or ray tracing tier number.
	*\remarks
	*	Computed as major * 10 + minor (e.g. 6.5 gives 65).
	*\param[in] major
	*	The major version.
	*\param[in] minor
	*	The minor version.
	*\return
	*	The encoded version.
	*/
	constexpr uint32_t makeVersion( uint8_t major, uint8_t minor )
	{
		return ( uint32_t( major ) * 10u
			+ ( uint32_t( minor ) ) );
	}

	/**
	*\name
	*	Shader models.
	*\remarks
	*	vUnk (99) stands for an unknown shader model.
	*/
	/**@{*/
	// Shader models
	static uint32_t constexpr vUnk = makeVersion( 9u, 9u );	//!< Unknown shader model (99).
	static uint32_t constexpr v4_0 = makeVersion( 4u, 0u );	//!< Shader model 4.0.
	static uint32_t constexpr v4_1 = makeVersion( 4u, 1u );	//!< Shader model 4.1.
	static uint32_t constexpr v5_0 = makeVersion( 5u, 0u );	//!< Shader model 5.0.
	static uint32_t constexpr v5_1 = makeVersion( 5u, 1u );	//!< Shader model 5.1.
	static uint32_t constexpr v6_0 = makeVersion( 6u, 0u );	//!< Shader model 6.0.
	static uint32_t constexpr v6_1 = makeVersion( 6u, 1u );	//!< Shader model 6.1.
	static uint32_t constexpr v6_2 = makeVersion( 6u, 2u );	//!< Shader model 6.2.
	static uint32_t constexpr v6_3 = makeVersion( 6u, 3u );	//!< Shader model 6.3.
	static uint32_t constexpr v6_4 = makeVersion( 6u, 4u );	//!< Shader model 6.4.
	static uint32_t constexpr v6_5 = makeVersion( 6u, 5u );	//!< Shader model 6.5.
	static uint32_t constexpr v6_6 = makeVersion( 6u, 6u );	//!< Shader model 6.6.
	static uint32_t constexpr v6_7 = makeVersion( 6u, 7u );	//!< Shader model 6.7.
	/**@}*/

	/**
	*\name
	*	Ray tracing tiers.
	*\remarks
	*	tUns means ray tracing is unsupported.
	*/
	/**@{*/
	// Raytracing tiers
	static uint32_t constexpr tUns = makeVersion( 0u, 0u );	//!< Ray tracing unsupported.
	static uint32_t constexpr t1_0 = makeVersion( 1u, 0u );	//!< Ray tracing tier 1.0.
	static uint32_t constexpr t1_1 = makeVersion( 1u, 1u );	//!< Ray tracing tier 1.1.
	/**@}*/

	/**
	*\brief
	*	The HLSL compiler configuration.
	*/
	struct HlslConfig
	{
		uint32_t shaderModel{ v5_0 };	//!< The target shader model.
		uint32_t rayTracingTier{ tUns };	//!< The supported ray tracing tier.
		ast::ShaderStage shaderStage;	//!< The shader stage (overridden by the compile functions).
		bool flipVertY{ false };	//!< For vertex shaders, negates gl_Position.y at the end of the entry point.
	};

	/**
	*\brief
	*	Thrown when the shader needs a feature that the shader model or ray tracing tier doesn't support.
	*/
	class UnsupportedExtensionException
		: public ast::Exception
	{
		using ast::Exception::Exception;
	};

	/**
	*\return
	*	The version of the CompilerHlsl library.
	*/
	SDWHLSL_API ast::LibraryVersion getCompilerVersion();

	/**
	*\brief
	*	Compiles already preprocessed shader statements to HLSL.
	*\remarks
	*	Gathers the shader requirements, checks them against the configuration, adapts the statements to HLSL,
	*	simplifies and specialises them, then generates the source.
	*\param[in] shader
	*	The shader (gives the types cache).
	*\param[in,out] preprocessResult
	*	The preprocessed statements; its caches receive the new statements and expressions.
	*\param[in] stage
	*	The shader stage (replaces writerConfig.shaderStage in a local copy).
	*\param[in] specialisation
	*	The specialisation constants values.
	*\param[in] writerConfig
	*	The HLSL configuration.
	*\return
	*	The HLSL source.
	*\exception UnsupportedExtensionException
	*	If the shader needs a feature that the shader model or ray tracing tier doesn't support.
	*/
	SDWHLSL_API std::string compilePreprocessedHlsl( ast::Shader const & shader
		, ast::PreprocessResult & preprocessResult
		, ast::ShaderStage stage
		, ast::SpecialisationInfo const & specialisation
		, HlslConfig const & writerConfig );
	/**
	*\brief
	*	Preprocesses the given statements then compiles them to HLSL (see compilePreprocessedHlsl).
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
	*\param[in] writerConfig
	*	The HLSL configuration.
	*\return
	*	The HLSL source.
	*/
	SDWHLSL_API std::string compileHlsl( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const * statements
		, ast::ShaderStage stage
		, ast::SpecialisationInfo const & specialisation
		, HlslConfig const & writerConfig );
	/**
	*\brief
	*	Compiles the shader's entry point for its own stage (shader.getType()) to HLSL.
	*\param[in,out] allocator
	*	The allocator used by the preprocessing (the entry point selection uses the shader's allocator).
	*\param[in] shader
	*	The shader.
	*\param[in] specialisation
	*	The specialisation constants values.
	*\param[in] writerConfig
	*	The HLSL configuration.
	*\return
	*	The HLSL source, an empty string if the shader has no entry point for its stage.
	*/
	SDWHLSL_API std::string compileHlsl( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::SpecialisationInfo const & specialisation
		, HlslConfig const & writerConfig );
}

#endif
