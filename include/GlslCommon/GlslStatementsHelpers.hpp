/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GlslStatementsHelpers_H___
#define ___SDW_GlslStatementsHelpers_H___
#pragma once

#include <ShaderAST/Type/Type.hpp>
#include <ShaderAST/Type/TypeCombinedImage.hpp>
#include <ShaderAST/Type/TypeImage.hpp>
#include <ShaderAST/Type/TypeSampledImage.hpp>

#include <map>
#include <set>
#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <sstream>
#pragma warning( pop )

/**
*\def SDWGLC_API
*\brief
*	Import/export macro for the GlslCommon library (empty for static builds and non Windows platforms).
*/
#if defined( GlslCommon_Static )
#	define SDWGLC_API
#elif defined( _WIN32 )
#	if defined( GlslCommon_Exports )
#		define SDWGLC_API __declspec( dllexport )
#	else
#		define SDWGLC_API __declspec( dllimport )
#	endif
#else
#	define SDWGLC_API
#endif

/**
*\brief
*	GLSL generation: the common helpers and the GLSL compiler.
*/
namespace glsl
{
	/**
	*\brief
	*	Value used for an unset binding or descriptor set index.
	*/
	static uint32_t constexpr InvalidIndex = ~0u;

	/**
	*\brief
	*	Builds a GLSL version number, as written in the \#version directive.
	*\remarks
	*	Computed as major * 100 + minor * 10 (e.g. 4.3 gives 430).
	*\param[in] major
	*	The major version.
	*\param[in] minor
	*	The minor version.
	*\return
	*	The encoded version.
	*/
	constexpr uint32_t makeVersion( uint8_t major, uint8_t minor )
	{
		return ( uint32_t( major ) * 100
			+ ( uint32_t( minor ) * 10u ) );
	}

	/**
	*\name
	*	GLSL versions.
	*\remarks
	*	vUnk (990) stands for an unknown, or not yet existing, version.
	*/
	/**@{*/
	static uint32_t constexpr vUnk = makeVersion( 9u, 9u );	//!< Unknown, or not yet existing, GLSL version (990).
	static uint32_t constexpr v1_1 = makeVersion( 1u, 1u );	//!< GLSL 1.1 (110).
	static uint32_t constexpr v1_2 = makeVersion( 1u, 2u );	//!< GLSL 1.2 (120).
	static uint32_t constexpr v1_3 = makeVersion( 1u, 3u );	//!< GLSL 1.3 (130).
	static uint32_t constexpr v1_4 = makeVersion( 1u, 4u );	//!< GLSL 1.4 (140).
	static uint32_t constexpr v1_5 = makeVersion( 1u, 5u );	//!< GLSL 1.5 (150).
	static uint32_t constexpr v3_3 = makeVersion( 3u, 3u );	//!< GLSL 3.3 (330).
	static uint32_t constexpr v4_0 = makeVersion( 4u, 0u );	//!< GLSL 4.0 (400).
	static uint32_t constexpr v4_1 = makeVersion( 4u, 1u );	//!< GLSL 4.1 (410).
	static uint32_t constexpr v4_2 = makeVersion( 4u, 2u );	//!< GLSL 4.2 (420).
	static uint32_t constexpr v4_3 = makeVersion( 4u, 3u );	//!< GLSL 4.3 (430).
	static uint32_t constexpr v4_4 = makeVersion( 4u, 4u );	//!< GLSL 4.4 (440).
	static uint32_t constexpr v4_5 = makeVersion( 4u, 5u );	//!< GLSL 4.5 (450).
	static uint32_t constexpr v4_6 = makeVersion( 4u, 6u );	//!< GLSL 4.6 (460).
	/**@}*/

	/**
	*\brief
	*	Thrown when the shader needs a GLSL version or extension that the configuration doesn't allow.
	*/
	class UnsupportedExtensionException
		: public ast::Exception
	{
		using ast::Exception::Exception;
	};

	/**
	*\brief
	*	Description of a GLSL extension.
	*/
	struct GlslExtension
	{
		uint32_t reqVersion{ vUnk };	//!< The minimal GLSL version needed to use the extension.
		uint32_t specVersion{ vUnk };	//!< The GLSL version from which the extension is considered available.
		uint32_t coreVersion{ vUnk };	//!< The GLSL version in which the extension became core (vUnk if never).
		std::string name{};	//!< The extension name, as written in the \#extension directive.
	};

	/**
	*\brief
	*	Comparison functor for GlslExtension, comparing by name only.
	*/
	struct CompGlslVExtension
	{
		/**
		*\param[in] lhs, rhs
		*	The extensions to compare.
		*\return
		*	\p true if lhs' name is lexicographically less than rhs' name.
		*/
		bool operator()( GlslExtension const & lhs, GlslExtension const & rhs )const
		{
			return lhs.name < rhs.name;
		}
	};

	/**
	*\brief
	*	A set of GLSL extensions, unique by name.
	*/
	using GlslExtensionSet = std::set< GlslExtension, CompGlslVExtension >;

	/**
	*\def makeGlExtension( reqVersion, specVersion, coreVersion, name )
	*\brief
	*	Declares a GlslExtension constant named \p name, whose extension name is "GL_" followed by \p name.
	*	The macro is undefined right after the list below.
	*/
#define makeGlExtension( reqVersion, specVersion, coreVersion, name )\
	static GlslExtension const name{ reqVersion, specVersion, coreVersion, "GL_"#name }

	/**
	*\name
	*	Known GLSL extensions.
	*\remarks
	*	Parameters are: required version, specification version, core version, name.
	*	EXT_separate_samplers is only added to StmtConfig's extension sets when separate samplers are used,
	*	it is not emitted as an \#extension directive.
	*/
	/**@{*/
	makeGlExtension( v1_1, v1_1, v4_0, EXT_gpu_shader4 );	//!< GL_EXT_gpu_shader4: requires GLSL 1.1, core since GLSL 4.0.
	makeGlExtension( v1_1, v1_1, v4_1, EXT_gpu_shader4_1 );	//!< GL_EXT_gpu_shader4_1: requires GLSL 1.1, core since GLSL 4.1.
	makeGlExtension( v1_3, v1_3, v4_0, ARB_sample_shading );	//!< GL_ARB_sample_shading: requires GLSL 1.3, core since GLSL 4.0.
	makeGlExtension( v1_3, v1_3, v4_0, ARB_texture_query_lod );	//!< GL_ARB_texture_query_lod: requires GLSL 1.3, core since GLSL 4.0.
	makeGlExtension( v1_1, v1_1, v4_0, EXT_texture_shadow_lod );	//!< GL_EXT_texture_shadow_lod: requires GLSL 1.1, core since GLSL 4.0.
	makeGlExtension( v1_3, v1_3, v4_3, ARB_texture_query_levels );	//!< GL_ARB_texture_query_levels: requires GLSL 1.3, core since GLSL 4.3.
	makeGlExtension( v1_4, v1_4, v4_2, ARB_shading_language_420pack );	//!< GL_ARB_shading_language_420pack: requires GLSL 1.4, core since GLSL 4.2.
	makeGlExtension( v1_4, v1_4, vUnk, ARB_shader_stencil_export );	//!< GL_ARB_shader_stencil_export: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, KHR_vulkan_glsl );	//!< GL_KHR_vulkan_glsl: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_multiview );	//!< GL_EXT_multiview: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_shader_explicit_arithmetic_types_int8 );	//!< GL_EXT_shader_explicit_arithmetic_types_int8: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_shader_explicit_arithmetic_types_int16 );	//!< GL_EXT_shader_explicit_arithmetic_types_int16: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_shader_explicit_arithmetic_types_int64 );	//!< GL_EXT_shader_explicit_arithmetic_types_int64: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_demote_to_helper_invocation );	//!< GL_EXT_demote_to_helper_invocation: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_6, vUnk, EXT_maximal_reconvergence );	//!< GL_EXT_maximal_reconvergence: requires GLSL 1.4, not core.
	makeGlExtension( v1_4, v4_5, vUnk, EXT_shader_quad );	//!< GL_EXT_shader_quad: requires GLSL 1.4, not core.
	makeGlExtension( v1_5, v1_5, v4_0, ARB_gpu_shader5 );	//!< GL_ARB_gpu_shader5: requires GLSL 1.5, core since GLSL 4.0.
	makeGlExtension( v1_5, v1_5, v4_0, ARB_gpu_shader_fp64 );	//!< GL_ARB_gpu_shader_fp64: requires GLSL 1.5, core since GLSL 4.0.
	makeGlExtension( v1_5, v1_5, v4_0, ARB_tessellation_shader );	//!< GL_ARB_tessellation_shader: requires GLSL 1.5, core since GLSL 4.0.
	makeGlExtension( v1_5, v1_5, v4_2, ARB_shader_image_load_store );	//!< GL_ARB_shader_image_load_store: requires GLSL 1.5, core since GLSL 4.2.
	makeGlExtension( v1_5, v1_5, v4_3, ARB_fragment_layer_viewport );	//!< GL_ARB_fragment_layer_viewport: requires GLSL 1.5, core since GLSL 4.3.
	makeGlExtension( v1_5, v1_5, v4_3, ARB_explicit_attrib_location );	//!< GL_ARB_explicit_attrib_location: requires GLSL 1.5, core since GLSL 4.3.
	makeGlExtension( v1_5, v1_5, vUnk, NV_gpu_shader5 );	//!< GL_NV_gpu_shader5: requires GLSL 1.5, not core.
	makeGlExtension( v1_5, v1_5, vUnk, ARB_viewport_array );	//!< GL_ARB_viewport_array: requires GLSL 1.5, not core.
	makeGlExtension( v4_0, v4_0, v4_1, ARB_separate_shader_objects );	//!< GL_ARB_separate_shader_objects: requires GLSL 4.0, core since GLSL 4.1.
	makeGlExtension( v4_0, v4_0, vUnk, ARB_texture_cube_map_array );	//!< GL_ARB_texture_cube_map_array: requires GLSL 4.0, not core.
	makeGlExtension( v4_0, v4_0, vUnk, ARB_texture_gather );	//!< GL_ARB_texture_gather: requires GLSL 4.0, not core.
	makeGlExtension( v4_0, v4_0, vUnk, ARB_gpu_shader_int64 );	//!< GL_ARB_gpu_shader_int64: requires GLSL 4.0, not core.
	makeGlExtension( v4_0, v4_2, v4_3, ARB_shader_storage_buffer_object );	//!< GL_ARB_shader_storage_buffer_object: requires GLSL 4.0, core since GLSL 4.3.
	makeGlExtension( v4_1, v4_1, v4_2, ARB_shading_language_packing );	//!< GL_ARB_shading_language_packing: requires GLSL 4.1, core since GLSL 4.2.
	makeGlExtension( v4_2, v4_2, v4_3, ARB_shader_image_size );	//!< GL_ARB_shader_image_size: requires GLSL 4.2, core since GLSL 4.3.
	makeGlExtension( v4_2, v4_2, v4_3, ARB_explicit_uniform_location );	//!< GL_ARB_explicit_uniform_location: requires GLSL 4.2, core since GLSL 4.3.
	makeGlExtension( v4_2, v4_2, vUnk, ARB_compute_shader );	//!< GL_ARB_compute_shader: requires GLSL 4.2, not core.
	makeGlExtension( v4_2, v4_2, vUnk, NV_shader_atomic_float );	//!< GL_NV_shader_atomic_float: requires GLSL 4.2, not core.
	makeGlExtension( v4_2, v4_5, vUnk, ARB_fragment_shader_interlock );	//!< GL_ARB_fragment_shader_interlock: requires GLSL 4.2, not core.
	makeGlExtension( v4_3, v4_3, vUnk, NV_viewport_array2 );	//!< GL_NV_viewport_array2: requires GLSL 4.3, not core.
	makeGlExtension( v4_3, v4_3, vUnk, NV_shader_atomic_fp16_vector );	//!< GL_NV_shader_atomic_fp16_vector: requires GLSL 4.3, not core.
	makeGlExtension( v4_4, v4_4, v4_5, ARB_derivative_control );	//!< GL_ARB_derivative_control: requires GLSL 4.4, core since GLSL 4.5.
	makeGlExtension( v4_5, v4_5, vUnk, ARB_shader_ballot );	//!< GL_ARB_shader_ballot: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, ARB_shader_viewport_layer_array );	//!< GL_ARB_shader_viewport_layer_array: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, NV_stereo_view_rendering );	//!< GL_NV_stereo_view_rendering: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, NVX_multiview_per_view_attributes );	//!< GL_NVX_multiview_per_view_attributes: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, EXT_nonuniform_qualifier );	//!< GL_EXT_nonuniform_qualifier: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, NV_mesh_shader );	//!< GL_NV_mesh_shader: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_5, vUnk, EXT_mesh_shader );	//!< GL_EXT_mesh_shader: requires GLSL 4.5, not core.
	makeGlExtension( v4_5, v4_6, vUnk, EXT_buffer_reference2 );	//!< GL_EXT_buffer_reference2: requires GLSL 4.5, not core.
	makeGlExtension( v4_6, v4_6, vUnk, EXT_shader_atomic_float );	//!< GL_EXT_shader_atomic_float: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, EXT_ray_tracing );	//!< GL_EXT_ray_tracing: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, EXT_ray_query );	//!< GL_EXT_ray_query: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, EXT_scalar_block_layout );	//!< GL_EXT_scalar_block_layout: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, ARB_shader_draw_parameters );	//!< GL_ARB_shader_draw_parameters: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup );	//!< GL_KHR_shader_subgroup: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_basic );	//!< GL_KHR_shader_subgroup_basic: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_vote );	//!< GL_KHR_shader_subgroup_vote: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_arithmetic );	//!< GL_KHR_shader_subgroup_arithmetic: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_ballot );	//!< GL_KHR_shader_subgroup_ballot: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_shuffle );	//!< GL_KHR_shader_subgroup_shuffle: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_shuffle_relative );	//!< GL_KHR_shader_subgroup_shuffle_relative: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_clustered );	//!< GL_KHR_shader_subgroup_clustered: requires GLSL 4.6, not core.
	makeGlExtension( v4_6, v4_6, vUnk, KHR_shader_subgroup_quad );	//!< GL_KHR_shader_subgroup_quad: requires GLSL 4.6, not core.
	makeGlExtension( vUnk, vUnk, vUnk, EXT_separate_samplers );	//!< Marks the use of separate samplers, never written as an \#extension directive.
	/**@}*/

#undef makeGlExtension

	/**
	*\brief
	*	Configuration of the GLSL statements generation.
	*/
	struct StmtConfig
	{
		ast::ShaderStage shaderStage{};	//!< The shader stage (overwritten by the compile functions).
		uint32_t wantedVersion{ v4_3 };	//!< The GLSL version to generate (see makeVersion).
		GlslExtensionSet availableExtensions{};	//!< The extensions the target supports.
		bool vulkanGlsl{ false };	//!< Tells if Vulkan GLSL (GL_KHR_vulkan_glsl) can be generated.
		bool flipVertY{ false };	//!< For vertex shaders, negates gl_Position.y at the end of the entry point.
		bool fixupClipDepth{ false };	//!< For vertex shaders, remaps gl_Position.z to (z + w) * 0.5 at the end of the entry point.
		bool hasStd430Layout{ false };	//!< Tells if std430 layout is supported (an exception is thrown otherwise when it is used).
		bool hasShaderStorageBuffers{ false };	//!< Tells if shader storage buffers are supported.
		bool hasDescriptorSets{ false };	//!< Tells if descriptor sets are supported.
		bool hasBaseInstance{ false };	//!< Tells if gl_BaseInstance is supported.
		// Filled by writeGlsl
		uint32_t requiredVersion{ vUnk };	//!< The GLSL version required by the shader.
		GlslExtensionSet requiredExtensions{};	//!< The extensions required by the shader.
	};

	/**
	*\brief
	*	A range of lines or columns in the generated source.
	*/
	struct RangeInfo
	{
		uint32_t start{ 1u };	//!< The start line/column.
		uint32_t end{ 1u };	//!< The end line/column (for columns, start + text length).
	};

	/**
	*\brief
	*	Location of a statement in the generated source.
	*/
	struct SourceInfo
	{
		RangeInfo lines{};	//!< The lines range.
		RangeInfo columns{};	//!< The columns range.
		ast::stmt::Stmt const * scope{};	//!< The statement of the enclosing scope.
	};

	/**
	*\brief
	*	The kinds of generated GLSL statements (lines).
	*/
	enum class StatementType
	{
		eNone,	//!< No specific kind.
		eStructureDecl,	//!< Structure declaration.
		eStructureMemberDecl,	//!< Structure member declaration.
		eFunctionDecl,	//!< Function declaration.
		eVariableDecl,	//!< Variable declaration.
		eVariableBlockDecl,	//!< Variables block (interface block, buffer) declaration.
		eBuiltinVariableDecl,	//!< Builtin variable declaration.
		eScopeLine,	//!< Regular line inside a scope.
		eStructureScopeBegin,	//!< Opening of a structure scope.
		eStructureScopeEnd,	//!< Closing of a structure scope.
		eFunctionScopeBegin,	//!< Opening of a function scope.
		eFunctionScopeEnd,	//!< Closing of a function scope.
		eLexicalScopeBegin,	//!< Opening of a lexical scope.
		eLexicalScopeEnd,	//!< Closing of a lexical scope.
		eControlBegin,	//!< Opening of a control statement (if, loop, switch...).
		eControlEnd,	//!< Closing of a control statement.
	};

	/**
	*\brief
	*	Maps expressions to their columns range in a generated statement.
	*/
	using ExprsColumns = std::map< ast::expr::Expr const *, RangeInfo >;

	/**
	*\brief
	*	A generated GLSL statement, with its source location.
	*/
	struct Statement
	{
		StatementType type{};	//!< The statement kind.
		SourceInfo source{};	//!< The location in the generated source.
		ast::stmt::Stmt const * stmt{};	//!< The AST statement it was generated from.
		ExprsColumns exprs;	//!< The columns of its expressions (only filled when requested).
	};

	/**
	*\brief
	*	A list of generated statements.
	*/
	using StatementsList = std::vector< Statement >;

	/**
	*\brief
	*	The result of the GLSL statements generation.
	*/
	struct Statements
	{
		std::string source;	//!< The generated GLSL source.
		StatementsList statements;	//!< The generated statements, with their locations.
	};

	/**
	*\brief
	*	Requirements of a shader, gathered from its statements.
	*/
	struct IntrinsicsConfig
	{
		ast::ShaderStage stage;	//!< The shader stage.

		bool requiresFma1F{ false };	//!< The shader uses fma on float.
		bool requiresFma2F{ false };	//!< The shader uses fma on vec2.
		bool requiresFma3F{ false };	//!< The shader uses fma on vec3.
		bool requiresFma4F{ false };	//!< The shader uses fma on vec4.
		bool requiresFma1D{ false };	//!< The shader uses fma on double.
		bool requiresFma2D{ false };	//!< The shader uses fma on dvec2.
		bool requiresFma3D{ false };	//!< The shader uses fma on dvec3.
		bool requiresFma4D{ false };	//!< The shader uses fma on dvec4.
		bool requiresRayDescDecl{ false };	//!< The shader needs the RayDesc structure declaration.
		bool requiresBlendIndex{ false };	//!< The shader uses blend index output attributes.
		bool requiresSeparateSamplers{ false };	//!< The shader uses separate samplers or sampled images.
		bool requiresInt8{ false };	//!< The shader uses 8 bits integers.
		bool requiresInt16{ false };	//!< The shader uses 16 bits integers.
		bool requiresInt64{ false };	//!< The shader uses 64 bits integers.
		bool requiresQuadControl{ false };	//!< The shader needs layout(quad_derivatives).
		bool requiresFullQuads{ false };	//!< The shader needs layout(full_quads).

		GlslExtensionSet requiredExtensions{};	//!< The extensions required by the shader.
	};

	/**
	*\brief
	*	Converts a value to a string, using the "C" locale.
	*\param[in] v
	*	The value.
	*\return
	*	The string.
	*/
	template< typename ValueT >
	inline std::string writeValue( ValueT const & v )
	{
		std::stringstream stream;
		stream.imbue( std::locale::classic() );
		stream << v;
		return stream.str();
	}

	/**
	*\name
	*	GLSL type names.
	*/
	/**@{*/
	/**
	*\brief
	*	Retrieves the GLSL name of a type kind (e.g. "vec4", "uint").
	*\param[in] kind
	*	The type kind.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::Kind kind );
	/**
	*\brief
	*	Retrieves the GLSL name of a storage image type ("image" + dimension, + "Array" if arrayed).
	*\param[in] type
	*	The image type.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::ImagePtr type );
	/**
	*\brief
	*	Retrieves the GLSL name of a sampler type ("sampler", or "samplerShadow" for comparison samplers).
	*\param[in] type
	*	The sampler type.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::SamplerPtr type );
	/**
	*\brief
	*	Retrieves the GLSL name of a combined image type ("sampler" + dimension, + "Array" if arrayed, + "Shadow" for comparison).
	*\param[in] type
	*	The combined image type.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::CombinedImagePtr type );
	/**
	*\brief
	*	Retrieves the GLSL name of a sampled image type ("texture" + dimension, + "Array" if arrayed).
	*\param[in] type
	*	The sampled image type.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::SampledImagePtr type );
	/**
	*\brief
	*	Retrieves the GLSL name of a type.
	*\remarks
	*	Structures give their name, wrapper types (arrays, pointers, buffers, payloads, tessellation patches...) give their inner type's name.
	*\param[in] type
	*	The type.
	*\return
	*	The type name.
	*/
	SDWGLC_API std::string getTypeName( ast::type::TypePtr type );
	/**@}*/
	/**
	*\brief
	*	Updates the shader requirements from the use of a type (and its sub-types).
	*\remarks
	*	Registers the needed extensions (ray tracing/query, half, double, fragment shader interlock)
	*	and sets the separate samplers and int8/int16/int64 flags.
	*\param[in] type
	*	The type.
	*\param[in,out] config
	*	Receives the requirements.
	*/
	SDWGLC_API void checkType( ast::type::TypePtr type
		, IntrinsicsConfig & config );

	/**
	*\brief
	*	Retrieves the columns range of an expression in a generated statement.
	*\param[in] statement
	*	The statement (can be null).
	*\param[in] expr
	*	The expression.
	*\return
	*	The expression's range if it was recorded, the statement's columns range otherwise,
	*	a default RangeInfo if \p statement is null.
	*/
	SDWGLC_API RangeInfo getColumnData( Statement const * statement
		, ast::expr::Expr const & expr );
	/**
	*\brief
	*	Retrieves the columns range of a generated statement.
	*\param[in] statement
	*	The statement (can be null).
	*\return
	*	The range recorded for the null expression if any, the statement's columns range otherwise,
	*	a default RangeInfo if \p statement is null.
	*/
	SDWGLC_API RangeInfo getColumnData( Statement const * statement );

	/**
	*\name
	*	Memory barrier helpers.
	*/
	/**@{*/
	/**
	*\param[in] semantics
	*	The memory semantics of the barrier.
	*\return
	*	\p true if \p semantics contains eUniformMemory.
	*/
	inline bool checkBufferMemoryBarrier( ast::type::MemorySemantics semantics )
	{
		return ( semantics & ast::type::MemorySemanticsMask::eUniformMemory ) == ast::type::MemorySemanticsMask::eUniformMemory;
	}

	/**
	*\param[in] semantics
	*	The memory semantics of the barrier.
	*\return
	*	\p true if \p semantics contains eWorkgroupMemory.
	*/
	inline bool checkSharedMemoryBarrier( ast::type::MemorySemantics semantics )
	{
		return ( semantics & ast::type::MemorySemanticsMask::eWorkgroupMemory ) == ast::type::MemorySemanticsMask::eWorkgroupMemory;
	}

	/**
	*\param[in] semantics
	*	The memory semantics of the barrier.
	*\return
	*	\p true if \p semantics contains eImageMemory.
	*/
	inline bool checkImageMemoryBarrier( ast::type::MemorySemantics semantics )
	{
		return ( semantics & ast::type::MemorySemanticsMask::eImageMemory ) == ast::type::MemorySemanticsMask::eImageMemory;
	}

	/**
	*\param[in] semantics
	*	The memory semantics of the barrier.
	*\return
	*	\p true if \p semantics contains eUniformMemory, eWorkgroupMemory and eImageMemory.
	*/
	inline bool checkAllMemoryBarrier( ast::type::MemorySemantics semantics )
	{
		return checkBufferMemoryBarrier( semantics ) && checkSharedMemoryBarrier( semantics ) && checkImageMemoryBarrier( semantics );
	}

	/**
	*\param[in] semantics
	*	The memory semantics of the barrier.
	*\return
	*	\p true if \p semantics contains any of eUniformMemory, eWorkgroupMemory or eImageMemory.
	*/
	inline bool checkAnyMemoryBarrier( ast::type::MemorySemantics semantics )
	{
		return checkBufferMemoryBarrier( semantics ) || checkSharedMemoryBarrier( semantics ) || checkImageMemoryBarrier( semantics );
	}
	/**@}*/
}

#endif
