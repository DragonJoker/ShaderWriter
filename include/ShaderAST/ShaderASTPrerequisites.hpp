/*
See LICENSE file in root folder
*/
#ifndef ___AST_Prerequisites_H___
#define ___AST_Prerequisites_H___
#pragma once

#pragma warning( push )
#pragma warning( disable: 4365 )
#pragma warning( disable: 5262 )
#include <cassert>
#include <cstdint>

#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#pragma warning( pop )

#if defined( ShaderAST_Static )
#	define SDAST_API
#elif defined( _WIN32 )
#	if defined( ShaderAST_Exports )
#		define SDAST_API __declspec( dllexport )
#	else
#		define SDAST_API __declspec( dllimport )
#	endif
#else
#	define SDAST_API
#endif

/**
*\brief
*	Throws an ast::Exception with the given text.
*/
#define AST_Exception( text )\
	throw ast::Exception{ text }

/**
*\def AST_Assert( pred )
*\brief
*	Checks a predicate: throws an ast::Exception if SDAST_ExceptAssert is enabled, uses assert otherwise.
*\def AST_Failure( msg )
*\brief
*	Reports a failure: throws an ast::Exception if SDAST_ExceptAssert is enabled, asserts otherwise.
*/
#if SDAST_ExceptAssert
#	define AST_Assert( pred )\
		( !!( pred ) ) || ( AST_Exception( #pred ), 0 )
#	define AST_Failure( msg )\
		AST_Exception( msg )
#else
#	define AST_Assert( pred )\
		assert( pred )
#	define AST_Failure( msg )\
		AST_Assert( false && msg )
#endif

/**
*\brief
*	ShaderAST: the shader abstract syntax tree (types, expressions, statements, variables) and the visitors working on it.
*/
namespace ast
{
	class ShaderAllocator;
	class ShaderAllocatorBlock;

	using ShaderAllocatorBlockPtr = std::unique_ptr< ShaderAllocatorBlock >;//!< Owning pointer to a ShaderAllocatorBlock.

	/**
	*\brief
	*	Version of a library: major.minor.patch versions come from the main project,
	*	the build number is the number of commits touching the library's folders
	*	since the last v\<major\>.\<minor\>.* tag (0 if unknown).
	*/
	struct LibraryVersion
	{
		uint32_t majorVersion{};	//!< Major version number.
		uint32_t minorVersion{};	//!< Minor version number.
		uint32_t patchVersion{};	//!< Patch version number.
		uint32_t buildNumber{};	//!< Build number (0 if unknown).
		char const * hash{ "" };	//!< Abbreviated hash of the last commit touching the library's folders (empty if unknown).
		bool dirty{};	//!< Tells if the library's folders had uncommitted changes at build time.
	};

	/**
	*\brief
	*	The shader stages (and stage groups) a shader can be written for.
	*/
	enum class ShaderStage
	{
		eVertex,	//!< Vertex shader.
		eTessellationControl,	//!< Tessellation control (hull) shader.
		eTessellationEvaluation,	//!< Tessellation evaluation (domain) shader.
		eGeometry,	//!< Geometry shader.
		eFragment,	//!< Fragment (pixel) shader.
		eCompute,	//!< Compute shader.
		eTaskNV,	//!< Task shader (NV_mesh_shader).
		eMeshNV,	//!< Mesh shader (NV_mesh_shader).
		eTask,	//!< Task shader (EXT_mesh_shader).
		eMesh,	//!< Mesh shader (EXT_mesh_shader).
		eRayGeneration,	//!< Ray generation shader.
		eRayAnyHit,	//!< Ray any hit shader.
		eRayClosestHit,	//!< Ray closest hit shader.
		eRayMiss,	//!< Ray miss shader.
		eRayIntersection,	//!< Ray intersection shader.
		eCallable,	//!< Callable shader.
		eTraditionalGraphics,	//!< Multiple entry points shader, for the traditional graphics pipeline stages.
		eModernGraphicsNV,	//!< Multiple entry points shader, for the NV mesh pipeline stages.
		eModernGraphicsEXT,	//!< Multiple entry points shader, for the EXT mesh pipeline stages.
		eRayTrace,	//!< Multiple entry points shader, for the ray tracing pipeline stages.
	};
	/**
	*\brief
	*	Tells if a shader stage belongs to the rasterization pipeline.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for vertex, tessellation, geometry, fragment, task and mesh stages (NV and EXT).
	*/
	SDAST_API bool isRasterizerStage( ShaderStage stage );
	/**
	*\brief
	*	Tells if a shader stage is the compute stage.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for ShaderStage::eCompute.
	*/
	SDAST_API bool isComputeStage( ShaderStage stage );
	/**
	*\brief
	*	Tells if a shader stage belongs to the ray tracing pipeline.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for ray generation, any hit, closest hit, miss, intersection and callable stages.
	*/
	SDAST_API bool isRayTraceStage( ShaderStage stage );
	/**
	*\brief
	*	Tells if a shader stage is a task or mesh stage (NV or EXT).
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for task and mesh stages, NV and EXT.
	*/
	SDAST_API bool isMeshStage( ShaderStage stage );
	/**
	*\brief
	*	Tells if a shader stage is a NV task or mesh stage.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for ShaderStage::eTaskNV and ShaderStage::eMeshNV.
	*/
	SDAST_API bool isMeshNVStage( ShaderStage stage );

	/**
	*\brief
	*	The entry point types (single stage) a function can be declared as.
	*/
	enum class EntryPoint : uint32_t
	{
		eNone = 0,	//!< Not an entry point.
		eVertex,	//!< Vertex shader entry point.
		eTessellationControl,	//!< Tessellation control shader entry point.
		eTessellationEvaluation,	//!< Tessellation evaluation shader entry point.
		eGeometry,	//!< Geometry shader entry point.
		eMeshNV,	//!< Mesh shader entry point (NV_mesh_shader).
		eTaskNV,	//!< Task shader entry point (NV_mesh_shader).
		eMesh,	//!< Mesh shader entry point (EXT_mesh_shader).
		eTask,	//!< Task shader entry point (EXT_mesh_shader).
		eFragment,	//!< Fragment shader entry point.
		eRayGeneration,	//!< Ray generation shader entry point.
		eRayAnyHit,	//!< Ray any hit shader entry point.
		eRayClosestHit,	//!< Ray closest hit shader entry point.
		eRayMiss,	//!< Ray miss shader entry point.
		eRayIntersection,	//!< Ray intersection shader entry point.
		eCallable,	//!< Callable shader entry point.
		eCompute,	//!< Compute shader entry point.
	};
	/**
	*\brief
	*	Retrieves the short name of an entry point type.
	*\param[in] entryPoint
	*	The entry point type.
	*\return
	*	A four letters name ("Vert", "Tesc", "Frag", "Rgen", ...), an empty string for EntryPoint::eNone.
	*/
	SDAST_API std::string getName( EntryPoint entryPoint );
	/**
	*\brief
	*	Retrieves the entry point type matching a single shader stage.
	*\param[in] stage
	*	The shader stage (must not be a multiple entry points stage).
	*\return
	*	The matching entry point type.
	*/
	SDAST_API EntryPoint getEntryPointType( ShaderStage stage );
	/**
	*\brief
	*	Retrieves the shader stage matching an entry point type.
	*\param[in] entryPoint
	*	The entry point type (must not be EntryPoint::eNone).
	*\return
	*	The matching shader stage.
	*/
	SDAST_API ShaderStage getShaderStage( EntryPoint entryPoint );

	/**
	*\brief
	*	The origin of the fragment coordinates.
	*/
	enum class FragmentOrigin
	{
		eLowerLeft,	//!< Origin is the lower left corner.
		eUpperLeft,	//!< Origin is the upper left corner.
	};

	/**
	*\brief
	*	The location of the fragment coordinates within the pixel.
	*/
	enum class FragmentCenter
	{
		eHalfPixel,	//!< Pixel centers are at half integer coordinates.
		eCenterInteger,	//!< Pixel centers are at integer coordinates.
	};

	/**
	*\brief
	*	The ray flags, used when tracing rays.
	*/
	enum class RayFlag
	{
		eNone = 0u,	//!< No flag.
		eOpaque = 1u,	//!< Forces all geometries to be opaque.
		eNoOpaque = 2u,	//!< Forces all geometries to be non opaque.
		eTerminateOnFirstHit = 4u,	//!< Terminates traversal on the first accepted hit.
		eSkipClosestHitShader = 8u,	//!< Skips the closest hit shader invocation.
		eCullBackFacingTriangles = 16u,	//!< Culls back facing triangles.
		eCullFrontFacingTriangles = 32u,	//!< Culls front facing triangles.
		eCullOpaque = 64u,	//!< Culls opaque geometries.
		eCullNoOpaque = 128u,	//!< Culls non opaque geometries.
	};

	/**
	*\brief
	*	The hit kinds reported for triangle geometries.
	*/
	enum class RayHitKind
	{
		eFrontFacingTriangle = 0xFEu,	//!< A front facing triangle was hit.
		eBackFacingTriangle = 0xFFu,	//!< A back facing triangle was hit.
	};

	/**
	*\brief
	*	The fragment shader interlock ordering modes.
	*/
	enum class InvocationOrdering
	{
		eNone = 0u,	//!< No interlock.
		ePixelInterlockOrdered = 1u,	//!< Per pixel, ordered.
		ePixelInterlockUnordered = 2u,	//!< Per pixel, unordered.
		eSampleInterlockOrdered = 3u,	//!< Per sample, ordered.
		eSampleInterlockUnordered = 4u,	//!< Per sample, unordered.
		eShadingRateInterlockOrdered = 5u,	//!< Per shading rate region, ordered.
		eShadingRateInterlockUnordered = 6u,	//!< Per shading rate region, unordered.
	};

	/**
	*\brief
	*	The shader built-in variables (named after their SPIR-V BuiltIn counterparts).
	*/
	enum class Builtin
	{
		eNone,	//!< Not a built-in.
		ePosition,	//!< Vertex position.
		ePointSize,	//!< Point size.
		eClipDistance,	//!< Clip distances.
		eCullDistance,	//!< Cull distances.
		ePrimitiveID,	//!< Primitive index (output).
		ePrimitiveIDIn,	//!< Primitive index (geometry shader input).
		eInvocationID,	//!< Invocation index (geometry, tessellation control).
		eLayer,	//!< Render target layer.
		eViewportIndex,	//!< Viewport index.
		eTessLevelOuter,	//!< Outer tessellation levels.
		eTessLevelInner,	//!< Inner tessellation levels.
		eTessCoord,	//!< Tessellation coordinates.
		ePatchVertices,	//!< Number of vertices in the output patch.
		ePatchVerticesIn,	//!< Number of vertices in the input patch.
		eFragCoord,	//!< Fragment coordinates.
		ePointCoord,	//!< Coordinates within a point primitive.
		eFrontFacing,	//!< Tells if the fragment belongs to a front facing primitive.
		eSampleID,	//!< Sample index.
		eSamplePosition,	//!< Sample position within the pixel.
		eSampleMask,	//!< Output sample mask.
		eSampleMaskIn,	//!< Input sample mask.
		eFragDepth,	//!< Fragment depth.
		eHelperInvocation,	//!< Tells if the invocation is a helper invocation.
		eNumWorkGroups,	//!< Number of work groups.
		eWorkGroupSize,	//!< Work group size.
		eWorkGroupID,	//!< Work group index.
		eLocalInvocationID,	//!< Invocation index within the work group.
		eGlobalInvocationID,	//!< Global invocation index.
		eLocalInvocationIndex,	//!< Flattened invocation index within the work group.
		eWorkDim,	//!< Work dimensions (OpenCL).
		eGlobalSize,	//!< Global size (OpenCL).
		eEnqueuedWorkgroupSize,	//!< Enqueued work group size (OpenCL).
		eGlobalLinearID,	//!< Global linear index (OpenCL).
		eSubgroupSize,	//!< Subgroup size.
		eSubgroupMaxSize,	//!< Maximum subgroup size.
		eNumSubgroups,	//!< Number of subgroups.
		eNumEnqueuedSubgroups,	//!< Number of enqueued subgroups.
		eSubgroupID,	//!< Subgroup index.
		eSubgroupLocalInvocationID,	//!< Invocation index within the subgroup.
		eVertexIndex,	//!< Vertex index.
		eInstanceIndex,	//!< Instance index.
		eInstanceID,	//!< Instance index (without base instance).
		eSubgroupEqMask,	//!< Subgroup mask, bits equal to the invocation index.
		eSubgroupGeMask,	//!< Subgroup mask, bits greater than or equal to the invocation index.
		eSubgroupGtMask,	//!< Subgroup mask, bits greater than the invocation index.
		eSubgroupLeMask,	//!< Subgroup mask, bits less than or equal to the invocation index.
		eSubgroupLtMask,	//!< Subgroup mask, bits less than the invocation index.
		eBaseVertex,	//!< Base vertex of the draw call.
		eBaseInstance,	//!< Base instance of the draw call.
		eDrawIndex,	//!< Draw index (multi draw).
		eDeviceIndex,	//!< Device index (device groups).
		eViewIndex,	//!< View index (multiview).
		eBaryCoordNoPerspAMD,	//!< Barycentric coordinates, no perspective (AMD).
		eBaryCoordNoPerspCentroidAMD,	//!< Barycentric coordinates, no perspective, centroid (AMD).
		eBaryCoordNoPerspSampleAMD,	//!< Barycentric coordinates, no perspective, sample (AMD).
		eBaryCoordSmoothAMD,	//!< Barycentric coordinates, smooth (AMD).
		eBaryCoordSmoothCentroidAMD,	//!< Barycentric coordinates, smooth, centroid (AMD).
		eBaryCoordSmoothSampleAMD,	//!< Barycentric coordinates, smooth, sample (AMD).
		eBaryCoordPullModelAMD,	//!< Barycentric coordinates, pull model (AMD).
		eFragStencilRefEXT,	//!< Fragment stencil reference (EXT).
		eViewportMaskNV,	//!< Viewport mask (NV).
		eSecondaryPositionNV,	//!< Secondary position (NV).
		eSecondaryViewportMaskNV,	//!< Secondary viewport mask (NV).
		ePositionPerViewNV,	//!< Per view position (NV).
		eViewportMaskPerViewNV,	//!< Per view viewport mask (NV).
		ePrimitiveIndicesNV,	//!< Mesh shader primitive indices (NV).
		ePrimitiveCountNV,	//!< Mesh shader primitive count (NV).
		eTaskCountNV,	//!< Task count (NV).
		eClipDistancePerViewNV,	//!< Per view clip distances (NV).
		eCullDistancePerViewNV,	//!< Per view cull distances (NV).
		eLayerPerViewNV,	//!< Per view layer (NV).
		eMeshViewCountNV,	//!< Mesh view count (NV).
		eMeshViewIndicesNV,	//!< Mesh view indices (NV).
		eLaunchID,	//!< Ray tracing launch index.
		eLaunchSize,	//!< Ray tracing launch size.
		eInstanceCustomIndex,	//!< Custom index of the hit instance.
		eGeometryIndex,	//!< Index of the hit geometry.
		eWorldRayOrigin,	//!< Ray origin, in world space.
		eWorldRayDirection,	//!< Ray direction, in world space.
		eObjectRayOrigin,	//!< Ray origin, in object space.
		eObjectRayDirection,	//!< Ray direction, in object space.
		eRayTmin,	//!< Ray minimal distance.
		eRayTmax,	//!< Ray maximal distance.
		eIncomingRayFlags,	//!< Incoming ray flags.
		eHitKind,	//!< Hit kind.
		eObjectToWorld,	//!< Object to world transform matrix.
		eWorldToObject,	//!< World to object transform matrix.
		ePrimitivePointIndices,	//!< Mesh shader point primitive indices (EXT).
		ePrimitiveLineIndices,	//!< Mesh shader line primitive indices (EXT).
		ePrimitiveTriangleIndices,	//!< Mesh shader triangle primitive indices (EXT).
		eCullPrimitive,	//!< Mesh shader primitive culling flag (EXT).
	};
	/**
	*\brief
	*	Retrieves the name of a built-in.
	*\param[in] value
	*	The built-in.
	*\return
	*	The enumerant name, without the \p e prefix ("Position", "FragCoord", ...).
	*/
	SDAST_API std::string getName( Builtin value );
	/**
	*\brief
	*	Tells if a built-in is a per vertex one (gl_PerVertex member) for a given stage.
	*\param[in] value
	*	The built-in.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for position, point size and cull distances (and their per view variants),
	*	and for clip distances (and their per view variant) outside of the fragment stage.
	*/
	SDAST_API bool isPerVertex( Builtin value
		, ShaderStage stage );
	/**
	*\brief
	*	Tells if a built-in is a per primitive one for a given stage.
	*\param[in] value
	*	The built-in.
	*\param[in] stage
	*	The shader stage.
	*\return
	*	\p true for primitive index, layer, viewport index and viewport mask (and their per view variants),
	*	when the stage is a mesh stage (NV or EXT).
	*/
	SDAST_API bool isPerPrimitive( Builtin value
		, ShaderStage stage );

	/**
	*\brief
	*	The exception type thrown by AST_Exception (and by AST_Assert/AST_Failure when SDAST_ExceptAssert is enabled).
	*/
	class Exception
		: public std::runtime_error
	{
		using std::runtime_error::runtime_error;
	};

	/**
	*\brief
	*	An entity name, associated to a unique ID.
	*/
	struct EntityName
	{
		uint32_t id;	//!< The entity ID.
		std::string name;	//!< The entity name.
	};

	/**
	*\brief
	*	Expression nodes, their cache and their visitors.
	*/
	namespace expr
	{
		class Expr;
		class ExprCache;
		class Binary;
		class Unary;
		class Visitor;

		class Add;
		class AddAssign;
		class AggrInit;
		class Alias;
		class AndAssign;
		class ArrayAccess;
		class Assign;
		class BitAnd;
		class BitNot;
		class BitOr;
		class BitXor;
		class Cast;
		class CombinedImageAccessCall;
		class Comma;
		class CompositeConstruct;
		class Copy;
		class Divide;
		class DivideAssign;
		class Equal;
		class FnCall;
		class Greater;
		class GreaterEqual;
		class Identifier;
		class Init;
		class IntrinsicCall;
		class Less;
		class LessEqual;
		class Literal;
		class LogAnd;
		class LogNot;
		class LogOr;
		class LShift;
		class LShiftAssign;
		class MbrSelect;
		class Minus;
		class MinusAssign;
		class Modulo;
		class ModuloAssign;
		class NotEqual;
		class OrAssign;
		class PostDecrement;
		class PostIncrement;
		class PreDecrement;
		class PreIncrement;
		class Question;
		class RShift;
		class RShiftAssign;
		class StorageImageAccessCall;
		class StreamAppend;
		class SwitchCase;
		class SwitchTest;
		class Swizzle;
		class Times;
		class TimesAssign;
		class UnaryMinus;
		class UnaryPlus;
		class XorAssign;

		/**
		*\brief
		*	Deleter for expressions, giving them back to their ExprCache.
		*/
		struct DeleteExpr
		{
			/**
			*\brief
			*	Frees the expression through its ExprCache, if not null.
			*\param[in] expr
			*	The expression.
			*/
			SDAST_API void operator()( Expr * expr )const noexcept;
		};

		/**
		*\brief
		*	Owning pointer to an expression, deleted through DeleteExpr.
		*\tparam ExprT
		*	The expression type.
		*/
		template< typename ExprT >
		using ExprPtrT = std::unique_ptr< ExprT, DeleteExpr >;

		using ExprPtr = ExprPtrT< Expr >;//!< Owning pointer to an Expr.
		using AddPtr = ExprPtrT< Add >;//!< Owning pointer to an Add.
		using AddAssignPtr = ExprPtrT< AddAssign >;//!< Owning pointer to an AddAssign.
		using AggrInitPtr = ExprPtrT< AggrInit >;//!< Owning pointer to an AggrInit.
		using AliasPtr = ExprPtrT< Alias >;//!< Owning pointer to an Alias.
		using AndAssignPtr = ExprPtrT< AndAssign >;//!< Owning pointer to an AndAssign.
		using ArrayAccessPtr = ExprPtrT< ArrayAccess >;//!< Owning pointer to an ArrayAccess.
		using AssignPtr = ExprPtrT< Assign >;//!< Owning pointer to an Assign.
		using BitAndPtr = ExprPtrT< BitAnd >;//!< Owning pointer to a BitAnd.
		using BitNotPtr = ExprPtrT< BitNot >;//!< Owning pointer to a BitNot.
		using BitOrPtr = ExprPtrT< BitOr >;//!< Owning pointer to a BitOr.
		using BitXorPtr = ExprPtrT< BitXor >;//!< Owning pointer to a BitXor.
		using CastPtr = ExprPtrT< Cast >;//!< Owning pointer to a Cast.
		using CombinedImageAccessCallPtr = ExprPtrT< CombinedImageAccessCall >;//!< Owning pointer to a CombinedImageAccessCall.
		using CommaPtr = ExprPtrT< Comma >;//!< Owning pointer to a Comma.
		using CompositeConstructPtr = ExprPtrT< CompositeConstruct >;//!< Owning pointer to a CompositeConstruct.
		using CopyPtr = ExprPtrT< Copy >;//!< Owning pointer to a Copy.
		using DividePtr = ExprPtrT< Divide >;//!< Owning pointer to a Divide.
		using DivideAssignPtr = ExprPtrT< DivideAssign >;//!< Owning pointer to a DivideAssign.
		using EqualPtr = ExprPtrT< Equal >;//!< Owning pointer to an Equal.
		using FnCallPtr = ExprPtrT< FnCall >;//!< Owning pointer to a FnCall.
		using GreaterPtr = ExprPtrT< Greater >;//!< Owning pointer to a Greater.
		using GreaterEqualPtr = ExprPtrT< GreaterEqual >;//!< Owning pointer to a GreaterEqual.
		using IdentifierPtr = ExprPtrT< Identifier >;//!< Owning pointer to an Identifier.
		using InitPtr = ExprPtrT< Init >;//!< Owning pointer to an Init.
		using IntrinsicCallPtr = ExprPtrT< IntrinsicCall >;//!< Owning pointer to an IntrinsicCall.
		using LessPtr = ExprPtrT< Less >;//!< Owning pointer to a Less.
		using LessEqualPtr = ExprPtrT< LessEqual >;//!< Owning pointer to a LessEqual.
		using LiteralPtr = ExprPtrT< Literal >;//!< Owning pointer to a Literal.
		using LogAndPtr = ExprPtrT< LogAnd >;//!< Owning pointer to a LogAnd.
		using LogNotPtr = ExprPtrT< LogNot >;//!< Owning pointer to a LogNot.
		using LogOrPtr = ExprPtrT< LogOr >;//!< Owning pointer to a LogOr.
		using LShiftPtr = ExprPtrT< LShift >;//!< Owning pointer to a LShift.
		using LShiftAssignPtr = ExprPtrT< LShiftAssign >;//!< Owning pointer to a LShiftAssign.
		using MbrSelectPtr = ExprPtrT< MbrSelect >;//!< Owning pointer to a MbrSelect.
		using MinusPtr = ExprPtrT< Minus >;//!< Owning pointer to a Minus.
		using MinusAssignPtr = ExprPtrT< MinusAssign >;//!< Owning pointer to a MinusAssign.
		using ModuloPtr = ExprPtrT< Modulo >;//!< Owning pointer to a Modulo.
		using ModuloAssignPtr = ExprPtrT< ModuloAssign >;//!< Owning pointer to a ModuloAssign.
		using NotEqualPtr = ExprPtrT< NotEqual >;//!< Owning pointer to a NotEqual.
		using OrAssignPtr = ExprPtrT< OrAssign >;//!< Owning pointer to an OrAssign.
		using PostDecrementPtr = ExprPtrT< PostDecrement >;//!< Owning pointer to a PostDecrement.
		using PostIncrementPtr = ExprPtrT< PostIncrement >;//!< Owning pointer to a PostIncrement.
		using PreDecrementPtr = ExprPtrT< PreDecrement >;//!< Owning pointer to a PreDecrement.
		using PreIncrementPtr = ExprPtrT< PreIncrement >;//!< Owning pointer to a PreIncrement.
		using QuestionPtr = ExprPtrT< Question >;//!< Owning pointer to a Question.
		using RShiftPtr = ExprPtrT< RShift >;//!< Owning pointer to a RShift.
		using RShiftAssignPtr = ExprPtrT< RShiftAssign >;//!< Owning pointer to a RShiftAssign.
		using StorageImageAccessCallPtr = ExprPtrT< StorageImageAccessCall >;//!< Owning pointer to a StorageImageAccessCall.
		using StreamAppendPtr = ExprPtrT< StreamAppend >;//!< Owning pointer to a StreamAppend.
		using SwitchCasePtr = ExprPtrT< SwitchCase >;//!< Owning pointer to a SwitchCase.
		using SwitchTestPtr = ExprPtrT< SwitchTest >;//!< Owning pointer to a SwitchTest.
		using SwizzlePtr = ExprPtrT< Swizzle >;//!< Owning pointer to a Swizzle.
		using TimesPtr = ExprPtrT< Times >;//!< Owning pointer to a Times.
		using TimesAssignPtr = ExprPtrT< TimesAssign >;//!< Owning pointer to a TimesAssign.
		using UnaryMinusPtr = ExprPtrT< UnaryMinus >;//!< Owning pointer to an UnaryMinus.
		using UnaryPlusPtr = ExprPtrT< UnaryPlus >;//!< Owning pointer to an UnaryPlus.
		using XorAssignPtr = ExprPtrT< XorAssign >;//!< Owning pointer to a XorAssign.

		using VisitorPtr = Visitor *;//!< Pointer to a Visitor.
		using ExprList = std::vector< ExprPtr >;//!< List of Expr elements.
		using SwitchCaseList = std::vector< SwitchCase * >;//!< List of SwitchCase elements.

		/**
		*\brief
		*	The composite types a CompositeConstruct expression can build.
		*/
		enum class CompositeType
		{
			eScalar,	//!< Scalar.
			eVec2,	//!< 2 components vector.
			eVec3,	//!< 3 components vector.
			eVec4,	//!< 4 components vector.
			eMat2x2,	//!< 2 columns, 2 rows matrix.
			eMat2x3,	//!< 2 columns, 3 rows matrix.
			eMat2x4,	//!< 2 columns, 4 rows matrix.
			eMat3x2,	//!< 3 columns, 2 rows matrix.
			eMat3x3,	//!< 3 columns, 3 rows matrix.
			eMat3x4,	//!< 3 columns, 4 rows matrix.
			eMat4x2,	//!< 4 columns, 2 rows matrix.
			eMat4x3,	//!< 4 columns, 3 rows matrix.
			eMat4x4,	//!< 4 columns, 4 rows matrix.
			eCombine,	//!< Combined image and sampler.
		};
	}

	/**
	*\brief
	*	Statement nodes, their cache and their visitors.
	*/
	namespace stmt
	{
		class Stmt;
		class StmtCache;
		class Visitor;

		class PreprocExtension;
		class PreprocVersion;
		class AccelerationStructureDecl;
		class Break;
		class BufferReferenceDecl;
		class CombinedImageDecl;
		class Comment;
		class Compound;
		class ConstantBufferDecl;
		class Container;
		class Continue;
		class Demote;
		class DispatchMesh;
		class DoWhile;
		class Else;
		class ElseIf;
		class For;
		class FragmentLayout;
		class FunctionDecl;
		class HitAttributeVariableDecl;
		class If;
		class IgnoreIntersection;
		class ImageDecl;
		class InOutCallableDataVariableDecl;
		class InOutRayPayloadVariableDecl;
		class InOutVariableDecl;
		class InputComputeLayout;
		class InputGeometryLayout;
		class InputTessellationEvaluationLayout;
		class OutputGeometryLayout;
		class OutputMeshLayout;
		class OutputTessellationControlLayout;
		class PerVertexDecl;
		class PushConstantsBufferDecl;
		class Return;
		class SampledImageDecl;
		class SamplerDecl;
		class ShaderBufferDecl;
		class Simple;
		class SpecialisationConstantDecl;
		class StructureDecl;
		class Switch;
		class SwitchCase;
		class TerminateInvocation;
		class TerminateRay;
		class VariableDecl;
		class While;

		/**
		*\brief
		*	Deleter for statements, giving them back to their StmtCache.
		*/
		struct DeleteStmt
		{
			/**
			*\brief
			*	Frees the statement through its StmtCache, if not null.
			*\param[in] stmt
			*	The statement.
			*/
			SDAST_API void operator()( Stmt * stmt )const noexcept;
		};

		/**
		*\brief
		*	Owning pointer to a statement, deleted through DeleteStmt.
		*\tparam StmtT
		*	The statement type.
		*/
		template< typename StmtT >
		using StmtPtrT = std::unique_ptr< StmtT, DeleteStmt >;

		using StmtPtr = StmtPtrT< Stmt >;//!< Owning pointer to a Stmt.
		using PreprocExtensionPtr = StmtPtrT< PreprocExtension >;//!< Owning pointer to a PreprocExtension.
		using PreprocVersionPtr = StmtPtrT< PreprocVersion >;//!< Owning pointer to a PreprocVersion.
		using AccelerationStructureDeclPtr = StmtPtrT< AccelerationStructureDecl >;//!< Owning pointer to an AccelerationStructureDecl.
		using BreakPtr = StmtPtrT< Break >;//!< Owning pointer to a Break.
		using BufferReferenceDeclPtr = StmtPtrT< BufferReferenceDecl >;//!< Owning pointer to a BufferReferenceDecl.
		using CombinedImageDeclPtr = StmtPtrT< CombinedImageDecl >;//!< Owning pointer to a CombinedImageDecl.
		using CommentPtr = StmtPtrT< Comment >;//!< Owning pointer to a Comment.
		using CompoundPtr = StmtPtrT< Compound >;//!< Owning pointer to a Compound.
		using ConstantBufferDeclPtr = StmtPtrT< ConstantBufferDecl >;//!< Owning pointer to a ConstantBufferDecl.
		using ContainerPtr = StmtPtrT< Container >;//!< Owning pointer to a Container.
		using ContinuePtr = StmtPtrT< Continue >;//!< Owning pointer to a Continue.
		using DemotePtr = StmtPtrT< Demote >;//!< Owning pointer to a Demote.
		using DispatchMeshPtr = StmtPtrT< DispatchMesh >;//!< Owning pointer to a DispatchMesh.
		using DoWhilePtr = StmtPtrT< DoWhile >;//!< Owning pointer to a DoWhile.
		using ElsePtr = StmtPtrT< Else >;//!< Owning pointer to an Else.
		using ElseIfPtr = StmtPtrT< ElseIf >;//!< Owning pointer to an ElseIf.
		using ForPtr = StmtPtrT< For >;//!< Owning pointer to a For.
		using FragmentLayoutPtr = StmtPtrT< FragmentLayout >;//!< Owning pointer to a FragmentLayout.
		using FunctionDeclPtr = StmtPtrT< FunctionDecl >;//!< Owning pointer to a FunctionDecl.
		using HitAttributeVariableDeclPtr = StmtPtrT< HitAttributeVariableDecl >;//!< Owning pointer to a HitAttributeVariableDecl.
		using IfPtr = StmtPtrT< If >;//!< Owning pointer to an If.
		using IgnoreIntersectionPtr = StmtPtrT< IgnoreIntersection >;//!< Owning pointer to an IgnoreIntersection.
		using ImageDeclPtr = StmtPtrT< ImageDecl >;//!< Owning pointer to an ImageDecl.
		using InOutCallableDataVariableDeclPtr = StmtPtrT< InOutCallableDataVariableDecl >;//!< Owning pointer to an InOutCallableDataVariableDecl.
		using InOutRayPayloadVariableDeclPtr = StmtPtrT< InOutRayPayloadVariableDecl >;//!< Owning pointer to an InOutRayPayloadVariableDecl.
		using InOutVariableDeclPtr = StmtPtrT< InOutVariableDecl >;//!< Owning pointer to an InOutVariableDecl.
		using InputComputeLayoutPtr = StmtPtrT< InputComputeLayout >;//!< Owning pointer to an InputComputeLayout.
		using InputGeometryLayoutPtr = StmtPtrT< InputGeometryLayout >;//!< Owning pointer to an InputGeometryLayout.
		using InputTessellationEvaluationLayoutPtr = StmtPtrT< InputTessellationEvaluationLayout >;//!< Owning pointer to an InputTessellationEvaluationLayout.
		using OutputGeometryLayoutPtr = StmtPtrT< OutputGeometryLayout >;//!< Owning pointer to an OutputGeometryLayout.
		using OutputMeshLayoutPtr = StmtPtrT< OutputMeshLayout >;//!< Owning pointer to an OutputMeshLayout.
		using OutputTessellationControlLayoutPtr = StmtPtrT< OutputTessellationControlLayout >;//!< Owning pointer to an OutputTessellationControlLayout.
		using PerVertexDeclPtr = StmtPtrT< PerVertexDecl >;//!< Owning pointer to a PerVertexDecl.
		using PushConstantsBufferDeclPtr = StmtPtrT< PushConstantsBufferDecl >;//!< Owning pointer to a PushConstantsBufferDecl.
		using ReturnPtr = StmtPtrT< Return >;//!< Owning pointer to a Return.
		using SampledImageDeclPtr = StmtPtrT< SampledImageDecl >;//!< Owning pointer to a SampledImageDecl.
		using SamplerDeclPtr = StmtPtrT< SamplerDecl >;//!< Owning pointer to a SamplerDecl.
		using ShaderBufferDeclPtr = StmtPtrT< ShaderBufferDecl >;//!< Owning pointer to a ShaderBufferDecl.
		using SimplePtr = StmtPtrT< Simple >;//!< Owning pointer to a Simple.
		using SpecialisationConstantDeclPtr = StmtPtrT< SpecialisationConstantDecl >;//!< Owning pointer to a SpecialisationConstantDecl.
		using StructureDeclPtr = StmtPtrT< StructureDecl >;//!< Owning pointer to a StructureDecl.
		using SwitchPtr = StmtPtrT< Switch >;//!< Owning pointer to a Switch.
		using SwitchCasePtr = StmtPtrT< SwitchCase >;//!< Owning pointer to a SwitchCase.
		using TerminateInvocationPtr = StmtPtrT< TerminateInvocation >;//!< Owning pointer to a TerminateInvocation.
		using TerminateRayPtr = StmtPtrT< TerminateRay >;//!< Owning pointer to a TerminateRay.
		using VariableDeclPtr = StmtPtrT< VariableDecl >;//!< Owning pointer to a VariableDecl.
		using WhilePtr = StmtPtrT< While >;//!< Owning pointer to a While.

		using StmtList = std::vector< StmtPtr >;//!< List of Stmt elements.
		using ElseIfList = std::vector< ElseIfPtr >;//!< List of ElseIf elements.

		using VisitorPtr = Visitor * ;//!< Pointer to a Visitor.
	}
	/**
	*\brief
	*	Variables and their flags.
	*/
	namespace var
	{
		class Variable;
		using VariablePtr = std::shared_ptr< Variable >;//!< Shared pointer to a Variable.
	}
	/**
	*\brief
	*	Types, and the types cache.
	*/
	namespace type
	{
		class TypesCache;
		class Type;
		using TypeUPtr = std::unique_ptr< Type >;//!< Unique pointer to a Type.
		using TypePtr = Type *;//!< Pointer to a Type.

		template< typename TypeT
			, typename ... ParamsT >
		class TypeCache;
		class Function;
		using FunctionPtr = Function *;//!< Pointer to a Function.
		class Struct;
		using StructPtr = Struct *;//!< Pointer to a Struct.
		class BaseStruct;
		using BaseStructPtr = BaseStruct *;//!< Pointer to a BaseStruct.
		class IOStruct;
		using IOStructPtr = IOStruct *;//!< Pointer to an IOStruct.
		class Array;
		using ArrayPtr = Array *;//!< Pointer to an Array.
		struct ImageConfiguration;
		class Sampler;
		using SamplerPtr = Sampler *;//!< Pointer to a Sampler.
		class Image;
		using ImagePtr = Image *;//!< Pointer to an Image.
		class CombinedImage;
		using CombinedImagePtr = CombinedImage *;//!< Pointer to a CombinedImage.
	}

	/**
	*\brief
	*	Located attribute information (type and location), ordered by location.
	*/
	struct AttributeInfo
	{
		type::TypePtr type{};	//!< The attribute type.
		uint32_t location{};	//!< The attribute location.

	private:
		friend bool operator==( AttributeInfo const & lhs, AttributeInfo const & rhs )noexcept = default;

		friend std::strong_ordering operator<=>( AttributeInfo const & lhs, AttributeInfo const & rhs )noexcept
		{
			return lhs.location <=> rhs.location;
		}
	};

	/**
	*\brief
	*	Specialisation constant information (type and constant ID).
	*/
	struct SpecConstantInfo
		: AttributeInfo
	{
	};

	/**
	*\brief
	*	Shader input information (type and location).
	*/
	struct InputInfo
		: AttributeInfo
	{
	};

	/**
	*\brief
	*	Shader output information (type and location).
	*/
	struct OutputInfo
		: AttributeInfo
	{
	};

	/**
	*\brief
	*	Shader input/output information (type only), ordered by type pointer.
	*/
	struct InOutInfo
	{
		type::TypePtr type{};	//!< The input/output type.

	private:
		friend bool operator<( InOutInfo const & lhs, InOutInfo const & rhs )noexcept
		{
			return lhs.type < rhs.type;
		}
	};

	/**
	*\brief
	*	A specialisation constant value.
	*/
	struct SpecConstantData
	{
		SpecConstantInfo info;	//!< The specialisation constant information.
		std::vector< uint8_t > data;	//!< The raw value.
	};

	/**
	*\brief
	*	The specialisation constants values given to the compilers.
	*/
	struct SpecialisationInfo
	{
		std::vector< SpecConstantData > data;	//!< The specialisation constants values.
	};

	/**
	*\brief
	*	A descriptor binding point, ordered by set then binding.
	*/
	struct DescriptorBinding
	{
		uint32_t binding;	//!< The binding index.
		uint32_t set;	//!< The descriptor set index.

	private:
		friend bool operator==( DescriptorBinding const & lhs, DescriptorBinding const & rhs )noexcept = default;

		friend std::strong_ordering operator<=>( DescriptorBinding const & lhs, DescriptorBinding const & rhs )noexcept
		{
			if ( auto c = lhs.set <=> rhs.set; c != std::strong_ordering::equal )
				return c;
			return lhs.binding <=> rhs.binding;
		}
	};

	/**
	*\brief
	*	Descriptor information (type and binding point).
	*\tparam TypeT
	*	The descriptor type class.
	*/
	template< typename TypeT = ast::type::Type >
	struct DescriptorInfoT
	{
		TypeT * type;	//!< The descriptor type.
		DescriptorBinding binding;	//!< The descriptor binding point.
	};

	/**
	*\brief
	*	Generic descriptor information.
	*/
	using DescriptorInfo = DescriptorInfoT<>;

	/**
	*\brief
	*	Sampler descriptor information.
	*/
	struct SamplerInfo
		: DescriptorInfo
	{
	};

	/**
	*\brief
	*	Texture (combined or sampled image) descriptor information.
	*/
	struct TextureInfo
		: DescriptorInfo
	{
	};

	/**
	*\brief
	*	Storage image descriptor information.
	*/
	struct ImageInfo
		: DescriptorInfo
	{
	};

	class Shader;
	class ShaderBuilder;

	struct PreprocessResult;

	using ShaderPtr = std::unique_ptr< Shader >;//!< Owning pointer to a Shader.
	using ShaderArray = std::vector< Shader >;//!< Array of Shader.
	using ShaderPtrArray = std::vector< ShaderPtr >;//!< Array of Shader pointers.
}

#endif
