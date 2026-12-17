/*
See LICENSE file in root folder
*/
#ifndef ___SDW_WriterSpirV_H___
#define ___SDW_WriterSpirV_H___

#include <ShaderAST/ShaderASTPrerequisites.hpp>

#include <set>
#include <vector>

/**
*\def SDWSPIRV_API
*\brief
*	Import/export macro for the CompilerSpirV library (empty for static builds and non Windows platforms).
*/
#if defined( CompilerSpirV_Static )
#	define SDWSPIRV_API
#elif defined( _WIN32 )
#	if defined( CompilerSpirV_Exports )
#		define SDWSPIRV_API __declspec( dllexport )
#	else
#		define SDWSPIRV_API __declspec( dllimport )
#	endif
#else
#	define SDWSPIRV_API
#endif

/**
*\brief
*	SPIR-V compiler.
*/
namespace spirv
{
	/**
	*\brief
	*	Builds a SPIR-V version number, as written in the module header.
	*\remarks
	*	Computed as ( major << 16 ) | ( minor << 8 ) (e.g. 1.3 gives 0x00010300).
	*\param[in] major
	*	The major version.
	*\param[in] minor
	*	The minor version.
	*\return
	*	The encoded version.
	*/
	constexpr uint32_t makeVersion( uint8_t major, uint8_t minor )
	{
		return ( uint32_t( major ) << 16u )
			| ( uint32_t( minor ) << 8u );
	}

	/**
	*\name
	*	SPIR-V versions.
	*\remarks
	*	vUnk (0x00FFFF00) stands for an unknown, or not yet existing, version.
	*/
	/**@{*/
	static uint32_t constexpr vUnk = makeVersion( 0xFFu, 0xFFu );	//!< Unknown, or not yet existing, SPIR-V version.
	static uint32_t constexpr v1_0 = makeVersion( 1u, 0u );	//!< SPIR-V 1.0.
	static uint32_t constexpr v1_1 = makeVersion( 1u, 1u );	//!< SPIR-V 1.1.
	static uint32_t constexpr v1_2 = makeVersion( 1u, 2u );	//!< SPIR-V 1.2.
	static uint32_t constexpr v1_3 = makeVersion( 1u, 3u );	//!< SPIR-V 1.3.
	static uint32_t constexpr v1_4 = makeVersion( 1u, 4u );	//!< SPIR-V 1.4.
	static uint32_t constexpr v1_5 = makeVersion( 1u, 5u );	//!< SPIR-V 1.5.
	static uint32_t constexpr v1_6 = makeVersion( 1u, 6u );	//!< SPIR-V 1.6.
	/**@}*/

	/**
	*\brief
	*	Thrown when a required extension (or marker) needs a higher SPIR-V version than SpirVConfig::specVersion.
	*/
	class UnsupportedExtensionException
		: public ast::Exception
	{
		using ast::Exception::Exception;
	};

	/**
	*\brief
	*	Thrown when a required extension is not in SpirVConfig::availableExtensions.
	*/
	class ExtensionNotFoundException
		: public ast::Exception
	{
		using ast::Exception::Exception;
	};

	/**
	*\brief
	*	Description of a SPIR-V extension, or of an internal marker.
	*/
	struct SpirVExtension
	{
		uint32_t reqVersion{ vUnk };	//!< The minimal SPIR-V version needed to use the extension.
		uint32_t specVersion{ vUnk };	//!< The SPIR-V version from which an optional extension is used.
		uint32_t coreInVersion{ vUnk };	//!< The SPIR-V version in which the extension became core (vUnk if never).
		std::string name{};	//!< The extension name.
		bool isMarker{};	//!< \p true for internal markers, which are never written as OpExtension.
	};

	/**
	*\brief
	*	Comparison functor for SpirVExtension, comparing by name only.
	*/
	struct CompSpirVExtension
	{
		/**
		*\param[in] lhs, rhs
		*	The extensions to compare.
		*\return
		*	\p true if lhs' name is lexicographically less than rhs' name.
		*/
		bool operator()( SpirVExtension const & lhs, SpirVExtension const & rhs )const
		{
			return lhs.name < rhs.name;
		}
	};

	/**
	*\brief
	*	A set of SPIR-V extensions, unique by name.
	*/
	using SpirVExtensionSet = std::set< SpirVExtension, CompSpirVExtension >;

	/**
	*\def makeSpirVExtension( reqVersion, specVersion, coreInVersion, name )
	*\brief
	*	Declares a SpirVExtension constant named \p name, whose extension name is "SPV_" followed by \p name.
	*	The macro is undefined right after the list below.
	*/
#define makeSpirVExtension( reqVersion, specVersion, coreInVersion, name )\
	static SpirVExtension const name{ reqVersion, specVersion, coreInVersion, "SPV_"#name }

	/**
	*\def makeSpirVMarker( reqVersion, specVersion, coreInVersion, name )
	*\brief
	*	Declares a marker SpirVExtension constant (isMarker set to \p true) named \p name, whose name is "SDW_" followed by \p name.
	*	The macro is undefined right after the list below.
	*/
#define makeSpirVMarker( reqVersion, specVersion, coreInVersion, name )\
	static SpirVExtension const name{ reqVersion, specVersion, coreInVersion, "SDW_"#name, true }

	/**
	*\name
	*	Known SPIR-V extensions and markers.
	*\remarks
	*	Parameters are: required version, specification version, core version, name.
	*/
	/**@{*/
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_1, v1_3, KHR_device_group );
	//! Enable this extension if you need baseVertex, baseInstance or drawIndex builtins.
	makeSpirVExtension( v1_0, v1_1, v1_3, KHR_shader_draw_parameters );
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_1, v1_3, KHR_multiview );
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_1, v1_5, KHR_shader_ballot );
	//! Enable this extension if you need layer built-in from any shader stage other than mesh or geometry.
	makeSpirVExtension( v1_0, v1_2, v1_5, EXT_shader_viewport_index_layer );
	//! Enable this extension if you need sampled images or image runtime arrays.
	makeSpirVExtension( v1_0, v1_3, v1_5, EXT_descriptor_indexing );
	//! Enable this extension to prevent mapping of terminate instruction to discard instruction.
	makeSpirVExtension( v1_0, v1_5, v1_6, KHR_terminate_invocation );
	//! Not used yet
	makeSpirVExtension( v1_0, v1_1, vUnk, EXT_shader_stencil_export );
	//! Enable this extension if you need to use viewportMask builtin.
	makeSpirVExtension( v1_0, v1_1, vUnk, NV_viewport_array2 );
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_1, vUnk, NV_stereo_view_rendering );
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_1, vUnk, NVX_multiview_per_view_attributes );
	//! Allows conversions from/to int16/uint16.
	makeSpirVExtension( v1_0, v1_1, v1_1, KHR_16bit_storage );
	//! Allows conversions from/to int8/uint8.
	makeSpirVExtension( v1_0, v1_2, v1_2, KHR_8bit_storage );
	//! Enable this extension to be able to use NVIDIA Mesh and Task shader stages.
	makeSpirVExtension( v1_0, v1_3, vUnk, NV_mesh_shader );
	//! Enable this extension to be able to enable use derivatives in compute shader stage.
	makeSpirVExtension( v1_0, v1_3, vUnk, NV_compute_shader_derivatives );
	//! Enable this extension to allow use of beginInvocationInterlock and endInvocationInterlock intrinsic functions.
	makeSpirVExtension( v1_0, v1_3, vUnk, EXT_fragment_shader_interlock );
	//! Enable this extension to prevent mapping of demote instruction to discard instruction.
	makeSpirVExtension( v1_0, v1_4, v1_6, EXT_demote_to_helper_invocation );
	//! Enable this extension if you need any of the following intrinsic functions:
	//! atomicAddF, atomicAdd2H, atomicAdd4H
	//! atomicExchangeF, atomicExchange2H, atomicExchange4H
	//! imageAtomicAdd1DF, imageAtomicAdd2DF, imageAtomicAdd3DF, imageAtomicAddCubeF, imageAtomicAddBufferF, imageAtomicAdd2DMSF
	//! imageAtomicAdd1DArrayF, imageAtomicAdd2DArrayF, imageAtomicAddCubeArrayF, imageAtomicAdd2DMSArrayF
	//! imageAtomicExchange1DF, imageAtomicExchange2DF, imageAtomicExchange3DF, imageAtomicExchangeCubeF, imageAtomicExchangeBufferF
	//! imageAtomicExchange1DArrayF, imageAtomicExchange2DArrayF, imageAtomicExchangeCubeArrayF, imageAtomicExchange2DMSF, imageAtomicExchange2DMSArrayF
	makeSpirVExtension( v1_0, v1_5, vUnk, EXT_shader_atomic_float_add );
	//! Not used yet.
	makeSpirVExtension( v1_0, v1_5, vUnk, KHR_ray_query );
	//! Enable this extension to be able to use buffer references.
	makeSpirVExtension( v1_3, v1_3, v1_5, EXT_physical_storage_buffer );
	//! KHR version of EXT_physical_storage_buffer, registered first (EXT_physical_storage_buffer is the fallback).
	makeSpirVExtension( v1_3, v1_3, v1_5, KHR_physical_storage_buffer );
	//! Used for debug info
	makeSpirVExtension( v1_0, v1_0, v1_3, KHR_non_semantic_info );
	//! Enable this extension to be able to use any ray tracing shader stage.
	makeSpirVExtension( v1_4, v1_5, vUnk, KHR_ray_tracing );
	//! Enable this extension to be able to use EXT Mesh and Task shader stages
	makeSpirVExtension( v1_6, v1_6, vUnk, EXT_mesh_shader );
	//! Enable this extension to be able to use ast::stmt::FunctionFlag::eMaximalReconvergence flag
	makeSpirVExtension( v1_0, v1_6, vUnk, KHR_maximal_reconvergence );
	//! Enable this extension to be able to use ast::stmt::FunctionFlag::eFullQuads flag, subgroupQuadAll and subgroupQuadAny
	makeSpirVExtension( v1_3, v1_6, vUnk, KHR_quad_control );
	//! Marker used to tell that the shader uses subgroup intrinsics.
	makeSpirVMarker( v1_3, v1_3, v1_3, KHR_shader_subgroup );
	/**@}*/

#undef makeSpirVMarker
#undef makeSpirVExtension

	/**
	*\brief
	*	The amount of debug information written in the SPIR-V module.
	*/
	enum class DebugLevel
	{
		eNone,	//!< No debug information.
		eNames,	//!< Debug names (OpName, OpMemberName...).
		eDebugInfo	//!< Debug names, plus non semantic debug info generated from an equivalent GLSL source.
	};

	/**
	*\brief
	*	The SPIR-V compiler configuration.
	*/
	struct SpirVConfig
	{
		uint32_t specVersion{ v1_1 };	//!< The target SPIR-V version (see makeVersion).
		SpirVExtensionSet * availableExtensions{};	//!< The extensions the target supports (if null, any extension is considered available).
		DebugLevel debugLevel{};	//!< The amount of debug information.
		// Filled by writeSpirv/serialiseSpirv
		uint32_t requiredVersion{ vUnk };	//!< The SPIR-V version required by the shader.
		SpirVExtensionSet requiredExtensions{};	//!< The extensions (and markers) required by the shader.
	};

	class Module;
	/**
	*\brief
	*	Deleter for Module, usable with an incomplete Module type.
	*/
	struct ModuleDeleter
	{
		/**
		*\brief
		*	Deletes the module.
		*\param[in] shaderModule
		*	The module to delete.
		*/
		SDWSPIRV_API void operator()( Module * shaderModule );
	};
	/**
	*\brief
	*	Owning pointer to a SPIR-V module.
	*/
	using ModulePtr = std::unique_ptr< Module, ModuleDeleter >;

	/**
	*\return
	*	The version of the CompilerSpirV library.
	*/
	SDWSPIRV_API ast::LibraryVersion getCompilerVersion();

	/**
	*\brief
	*	Compiles already preprocessed shader statements to a SPIR-V module.
	*\remarks
	*	Gathers the shader requirements, adapts and simplifies the statements, then generates the module.
	*	With DebugLevel::eDebugInfo, a GLSL 4.6 source is also generated to fill the debug info.
	*\param[in,out] allocator
	*	The allocator for the module.
	*\param[in] shader
	*	The shader (gives the types cache).
	*\param[in,out] preprocessResult
	*	The preprocessed statements; its caches receive the new statements and expressions.
	*\param[in] stage
	*	The shader stage.
	*\param[in,out] config
	*	The SPIR-V configuration; its requiredExtensions receive the extensions used by the shader.
	*\return
	*	The module.
	*\exception UnsupportedExtensionException
	*	If a required extension needs a higher SPIR-V version than config.specVersion.
	*\exception ExtensionNotFoundException
	*	If a required extension is not in config.availableExtensions.
	*/
	SDWSPIRV_API ModulePtr compilePreprocessedSpirV( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::PreprocessResult & preprocessResult
		, ast::ShaderStage stage
		, SpirVConfig & config );
	/**
	*\brief
	*	Preprocesses the given statements then compiles them to a SPIR-V module (see compilePreprocessedSpirV).
	*\param[in,out] allocator
	*	The allocator for the preprocessing and the module.
	*\param[in] shader
	*	The shader.
	*\param[in] statements
	*	The statements to compile (must not be null).
	*\param[in] stage
	*	The shader stage.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\return
	*	The module.
	*/
	SDWSPIRV_API ModulePtr compileSpirV( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const * statements
		, ast::ShaderStage stage
		, SpirVConfig & config );
	/**
	*\brief
	*	Compiles the shader's entry point for its own stage (shader.getType()) to a SPIR-V module.
	*\param[in,out] allocator
	*	The allocator for the entry point selection, the preprocessing and the module.
	*\param[in] shader
	*	The shader.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\return
	*	The module, null if the shader has no entry point for its stage.
	*/
	SDWSPIRV_API ModulePtr compileSpirV( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, SpirVConfig & config );
	/**
	*\brief
	*	Writes a SPIR-V module as text (disassembly).
	*\param[in] shaderModule
	*	The module.
	*\param[in] writeHeader
	*	\p true to write the module header.
	*\return
	*	The text, empty if an ast::Exception was thrown (its message is written to std::cerr).
	*/
	SDWSPIRV_API std::string writeModule( Module const & shaderModule
		, bool writeHeader = true );
	/**
	*\brief
	*	Serialises a SPIR-V module to binary.
	*\param[in] shaderModule
	*	The module.
	*\return
	*	The SPIR-V words, empty if an ast::Exception was thrown (its message is written to std::cerr).
	*/
	SDWSPIRV_API std::vector< uint32_t > serialiseModule( Module const & shaderModule );

	/**
	*\brief
	*	Compiles the given statements (see compileSpirV) and writes the module as text.
	*\param[in,out] allocator
	*	The allocator for the compilation.
	*\param[in] shader
	*	The shader.
	*\param[in] statements
	*	The statements to compile (must not be null).
	*\param[in] stage
	*	The shader stage.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\param[in] writeHeader
	*	\p true to write the module header.
	*\return
	*	The text, empty if an ast::Exception was thrown (its message is written to std::cerr).
	*/
	SDWSPIRV_API std::string writeSpirv( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const * statements
		, ast::ShaderStage stage
		, SpirVConfig & config
		, bool writeHeader = true );
	/**
	*\brief
	*	Compiles the shader's entry point for its own stage (shader.getType()) and writes the module as text.
	*\param[in,out] allocator
	*	The allocator for the compilation.
	*\param[in] shader
	*	The shader.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\param[in] writeHeader
	*	\p true to write the module header.
	*\return
	*	The text, empty if the shader has no entry point for its stage, or if an ast::Exception was thrown
	*	(its message is written to std::cerr).
	*/
	SDWSPIRV_API std::string writeSpirv( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, SpirVConfig & config
		, bool writeHeader = true );
	/**
	*\brief
	*	Compiles the given statements (see compileSpirV) and serialises the module to binary.
	*\param[in,out] allocator
	*	The allocator for the compilation.
	*\param[in] shader
	*	The shader.
	*\param[in] statements
	*	The statements to compile (must not be null).
	*\param[in] stage
	*	The shader stage.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\return
	*	The SPIR-V words, empty if an ast::Exception was thrown (its message is written to std::cerr).
	*/
	SDWSPIRV_API std::vector< uint32_t > serialiseSpirv( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, ast::stmt::Container const * statements
		, ast::ShaderStage stage
		, SpirVConfig & config );
	/**
	*\brief
	*	Compiles the shader's entry point for its own stage (shader.getType()) and serialises the module to binary.
	*\param[in,out] allocator
	*	The allocator for the compilation.
	*\param[in] shader
	*	The shader.
	*\param[in,out] config
	*	The SPIR-V configuration, updated as in compilePreprocessedSpirV.
	*\return
	*	The SPIR-V words, empty if the shader has no entry point for its stage, or if an ast::Exception was thrown
	*	(its message is written to std::cerr).
	*/
	SDWSPIRV_API std::vector< uint32_t > serialiseSpirv( ast::ShaderAllocatorBlock & allocator
		, ast::Shader const & shader
		, SpirVConfig & config );
	/**
	*\brief
	*	Deserialises a SPIR-V binary and writes it as text (disassembly), with the module header.
	*\param[in,out] allocator
	*	The allocator for the deserialised module.
	*\param[in] spirv
	*	The SPIR-V words.
	*\return
	*	The text.
	*/
	SDWSPIRV_API std::string displaySpirv( ast::ShaderAllocatorBlock & allocator
		, std::vector< uint32_t > const & spirv );
	/**
	*\brief
	*	Deserialises a SPIR-V binary into a shader.
	*\remarks
	*	Not implemented yet: the module is deserialised and its debug names gathered,
	*	but the returned shader is an empty shader of the given stage.
	*\param[in,out] allocator
	*	The allocator for the deserialised module.
	*\param[in] stage
	*	The shader stage.
	*\param[in] spirv
	*	The SPIR-V words.
	*\return
	*	The shader.
	*/
	SDWSPIRV_API ast::Shader parseSpirv( ast::ShaderAllocatorBlock & allocator
		, ast::ShaderStage stage
		, std::vector< uint32_t > const & spirv );
}

#endif
