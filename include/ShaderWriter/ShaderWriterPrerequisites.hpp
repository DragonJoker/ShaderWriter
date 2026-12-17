/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Prerequisites_H___
#define ___SDW_Prerequisites_H___

#include <ShaderAST/Type/Type.hpp>
#include <ShaderAST/Type/TypeArray.hpp>
#include <ShaderAST/Type/TypeCache.hpp>
#include <ShaderAST/Type/TypeGeometryIO.hpp>
#include <ShaderAST/Type/ImageConfiguration.hpp>

#pragma warning( push )
#pragma warning( disable: 5262 )
#include <map>
#include <type_traits>
#include <vector>
#pragma warning( pop )

/**
*\brief
*	Value identifying the EXT mesh shading extension.
*\remarks
*	Compared against SDW_PreferredMeshShadingExtension, to select the mesh/task writers flavour.
*/
#if !defined( SDW_MeshShadingEXT )
#	define SDW_MeshShadingEXT 1
#endif

/**
*\brief
*	Value identifying the NV mesh shading extension.
*\remarks
*	Compared against SDW_PreferredMeshShadingExtension, to select the mesh/task writers flavour.
*/
#if !defined( SDW_MeshShadingNV )
#	define SDW_MeshShadingNV 2
#endif

/**
*\brief
*	Declares the function parameter aliases for a type.
*\remarks
*	Declares PTypeName (Param), InTypeName (InParam), OutTypeName (OutParam), InOutTypeName (InOutParam) and RetTypeName (ReturnWrapperT).
*\param[in] TypeName
*	The type name.
*/
#define Writer_Parameter( TypeName )\
	using P##TypeName = sdw::Param< TypeName >;\
	using In##TypeName = sdw::InParam< TypeName >;\
	using Out##TypeName = sdw::OutParam< TypeName >;\
	using InOut##TypeName = sdw::InOutParam< TypeName >;\
	using Ret##TypeName = sdw::ReturnWrapperT< TypeName >

/**
*\brief
*	Declares the function parameter aliases for an array of a type.
*\remarks
*	Declares PTypeNameArray (Param), InTypeNameArray (InParam), OutTypeNameArray (OutParam), InOutTypeNameArray (InOutParam) and RetTypeNameArray (ReturnWrapperT), using sdw::Array< TypeName >.
*\param[in] TypeName
*	The array element type name.
*/
#define Writer_ArrayParameter( TypeName )\
	using P##TypeName##Array = sdw::Param< sdw::Array< TypeName > >;\
	using In##TypeName##Array = sdw::InParam< sdw::Array< TypeName > >;\
	using Out##TypeName##Array = sdw::OutParam< sdw::Array< TypeName > >;\
	using InOut##TypeName##Array = sdw::InOutParam< sdw::Array< TypeName > >;\
	using Ret##TypeName##Array = sdw::ReturnWrapperT< sdw::Array< TypeName > >

/**
*\brief
*	Definition of SDW_API and SDW_INL_API, the ShaderWriter symbols export macros.
*\remarks
*	Both are empty for static builds (ShaderWriter_Static) and on non Windows platforms.
*	On Windows, they are dllexport when ShaderWriter_Exports is defined, dllimport otherwise.
*	SDW_INL_API (used for inline members) is always empty with MinGW.
*/
#if defined( ShaderWriter_Static )
#	define SDW_API
#	define SDW_INL_API
#elif defined( _WIN32 )
#	if defined( ShaderWriter_Exports )
#		define SDW_API __declspec( dllexport )
#		if defined( __MINGW32__ )
#			define SDW_INL_API
#		else
#			define SDW_INL_API __declspec( dllexport )
#		endif
#	else
#		define SDW_API __declspec( dllimport )
#		if defined( __MINGW32__ )
#			define SDW_INL_API
#		else
#			define SDW_INL_API __declspec( dllimport )
#		endif
#	endif
#else
#	define SDW_API
#	define SDW_INL_API
#endif

/**
*\brief
*	ShaderWriter: the C++ API used to write shaders, building a ShaderAST shader.
*/
namespace sdw
{
#pragma region Base
	/**
	*\name
	*	Base.
	*/
	/**@{*/
	using ShaderArray = ast::ShaderArray; //!< Array of shaders (alias of ast::ShaderArray).
	class ShaderWriter;
	/**@}*/
#pragma endregion
#pragma region Base types
	/**
	*\name
	*	Base types.
	*/
	/**@{*/
	struct Value;
	struct Void;
	struct Boolean;
	struct AccelerationStructure;
	struct RayDesc;
	struct RayQuery;

	template< ast::type::Kind KindT >
	struct ArithmeticValue;
	using Half = ArithmeticValue< ast::type::Kind::eHalf >; //!< Half float value.
	using Float = ArithmeticValue< ast::type::Kind::eFloat >; //!< Float value.
	using Double = ArithmeticValue< ast::type::Kind::eDouble >; //!< Double value.

	template< ast::type::Kind KindT >
	struct IntegerValue;
	using Int8 = IntegerValue< ast::type::Kind::eInt8 >; //!< 8 bits signed integer value.
	using Int16 = IntegerValue< ast::type::Kind::eInt16 >; //!< 16 bits signed integer value.
	using Int32 = IntegerValue< ast::type::Kind::eInt32 >; //!< 32 bits signed integer value.
	using Int64 = IntegerValue< ast::type::Kind::eInt64 >; //!< 64 bits signed integer value.
	using UInt8 = IntegerValue< ast::type::Kind::eUInt8 >; //!< 8 bits unsigned integer value.
	using UInt16 = IntegerValue< ast::type::Kind::eUInt16 >; //!< 16 bits unsigned integer value.
	using UInt32 = IntegerValue< ast::type::Kind::eUInt32 >; //!< 32 bits unsigned integer value.
	using UInt64 = IntegerValue< ast::type::Kind::eUInt64 >; //!< 64 bits unsigned integer value.

	template< typename TypeT >
	struct Array;
	template< typename TypeT >
	struct DefaultedT;
	template< typename TypeT >
	struct Vec2T;
	template< typename TypeT >
	struct Vec3T;
	template< typename TypeT >
	struct Vec4T;
	template< typename TypeT >
	struct Mat2x2T;
	template< typename TypeT >
	struct Mat2x3T;
	template< typename TypeT >
	struct Mat2x4T;
	template< typename TypeT >
	struct Mat3x3T;
	template< typename TypeT >
	struct Mat3x2T;
	template< typename TypeT >
	struct Mat3x4T;
	template< typename TypeT >
	struct Mat4x4T;
	template< typename TypeT >
	struct Mat4x2T;
	template< typename TypeT >
	struct Mat4x3T;
	template< typename TypeT >
	struct NonUniformT;

	using Vec2 = Vec2T< Float >; //!< 2 components float vector.
	using Vec3 = Vec3T< Float >; //!< 3 components float vector.
	using Vec4 = Vec4T< Float >; //!< 4 components float vector.
	using DVec2 = Vec2T< Double >; //!< 2 components double vector.
	using DVec3 = Vec3T< Double >; //!< 3 components double vector.
	using DVec4 = Vec4T< Double >; //!< 4 components double vector.
	using HVec2 = Vec2T< Half >; //!< 2 components half float vector.
	using HVec4 = Vec4T< Half >; //!< 4 components half float vector.
	using I8Vec2 = Vec2T< Int8 >; //!< 2 components 8 bits signed integer vector.
	using I8Vec3 = Vec3T< Int8 >; //!< 3 components 8 bits signed integer vector.
	using I8Vec4 = Vec4T< Int8 >; //!< 4 components 8 bits signed integer vector.
	using I16Vec2 = Vec2T< Int16 >; //!< 2 components 16 bits signed integer vector.
	using I16Vec3 = Vec3T< Int16 >; //!< 3 components 16 bits signed integer vector.
	using I16Vec4 = Vec4T< Int16 >; //!< 4 components 16 bits signed integer vector.
	using I32Vec2 = Vec2T< Int32 >; //!< 2 components 32 bits signed integer vector.
	using I32Vec3 = Vec3T< Int32 >; //!< 3 components 32 bits signed integer vector.
	using I32Vec4 = Vec4T< Int32 >; //!< 4 components 32 bits signed integer vector.
	using I64Vec2 = Vec2T< Int64 >; //!< 2 components 64 bits signed integer vector.
	using I64Vec3 = Vec3T< Int64 >; //!< 3 components 64 bits signed integer vector.
	using I64Vec4 = Vec4T< Int64 >; //!< 4 components 64 bits signed integer vector.
	using U8Vec2 = Vec2T< UInt8 >; //!< 2 components 8 bits unsigned integer vector.
	using U8Vec3 = Vec3T< UInt8 >; //!< 3 components 8 bits unsigned integer vector.
	using U8Vec4 = Vec4T< UInt8 >; //!< 4 components 8 bits unsigned integer vector.
	using U16Vec2 = Vec2T< UInt16 >; //!< 2 components 16 bits unsigned integer vector.
	using U16Vec3 = Vec3T< UInt16 >; //!< 3 components 16 bits unsigned integer vector.
	using U16Vec4 = Vec4T< UInt16 >; //!< 4 components 16 bits unsigned integer vector.
	using U32Vec2 = Vec2T< UInt32 >; //!< 2 components 32 bits unsigned integer vector.
	using U32Vec3 = Vec3T< UInt32 >; //!< 3 components 32 bits unsigned integer vector.
	using U32Vec4 = Vec4T< UInt32 >; //!< 4 components 32 bits unsigned integer vector.
	using U64Vec2 = Vec2T< UInt64 >; //!< 2 components 64 bits unsigned integer vector.
	using U64Vec3 = Vec3T< UInt64 >; //!< 3 components 64 bits unsigned integer vector.
	using U64Vec4 = Vec4T< UInt64 >; //!< 4 components 64 bits unsigned integer vector.
	using BVec2 = Vec2T< Boolean >; //!< 2 components boolean vector.
	using BVec3 = Vec3T< Boolean >; //!< 3 components boolean vector.
	using BVec4 = Vec4T< Boolean >; //!< 4 components boolean vector.
	using Mat2 = Mat2x2T< Float >; //!< Float matrix with 2 columns and 2 rows.
	using Mat2x2 = Mat2x2T< Float >; //!< Float matrix with 2 columns and 2 rows.
	using Mat2x3 = Mat2x3T< Float >; //!< Float matrix with 2 columns and 3 rows.
	using Mat2x4 = Mat2x4T< Float >; //!< Float matrix with 2 columns and 4 rows.
	using Mat3 = Mat3x3T< Float >; //!< Float matrix with 3 columns and 3 rows.
	using Mat3x3 = Mat3x3T< Float >; //!< Float matrix with 3 columns and 3 rows.
	using Mat3x2 = Mat3x2T< Float >; //!< Float matrix with 3 columns and 2 rows.
	using Mat3x4 = Mat3x4T< Float >; //!< Float matrix with 3 columns and 4 rows.
	using Mat4 = Mat4x4T< Float >; //!< Float matrix with 4 columns and 4 rows.
	using Mat4x4 = Mat4x4T< Float >; //!< Float matrix with 4 columns and 4 rows.
	using Mat4x2 = Mat4x2T< Float >; //!< Float matrix with 4 columns and 2 rows.
	using Mat4x3 = Mat4x3T< Float >; //!< Float matrix with 4 columns and 3 rows.
	using DMat2 = Mat2x2T< Double >; //!< Double matrix with 2 columns and 2 rows.
	using DMat2x2 = Mat2x2T< Double >; //!< Double matrix with 2 columns and 2 rows.
	using DMat2x3 = Mat2x3T< Double >; //!< Double matrix with 2 columns and 3 rows.
	using DMat2x4 = Mat2x4T< Double >; //!< Double matrix with 2 columns and 4 rows.
	using DMat3 = Mat3x3T< Double >; //!< Double matrix with 3 columns and 3 rows.
	using DMat3x2 = Mat3x2T< Double >; //!< Double matrix with 3 columns and 2 rows.
	using DMat3x3 = Mat3x3T< Double >; //!< Double matrix with 3 columns and 3 rows.
	using DMat3x4 = Mat3x4T< Double >; //!< Double matrix with 3 columns and 4 rows.
	using DMat4 = Mat4x4T< Double >; //!< Double matrix with 4 columns and 4 rows.
	using DMat4x2 = Mat4x2T< Double >; //!< Double matrix with 4 columns and 2 rows.
	using DMat4x3 = Mat4x3T< Double >; //!< Double matrix with 4 columns and 3 rows.
	using DMat4x4 = Mat4x4T< Double >; //!< Double matrix with 4 columns and 4 rows.

	using Int = Int32; //!< 32 bits signed integer value (alias of Int32).
	using UInt = UInt32; //!< 32 bits unsigned integer value (alias of UInt32).
	using IVec2 = I32Vec2; //!< 2 components 32 bits signed integer vector (alias of I32Vec2).
	using IVec3 = I32Vec3; //!< 3 components 32 bits signed integer vector (alias of I32Vec3).
	using IVec4 = I32Vec4; //!< 4 components 32 bits signed integer vector (alias of I32Vec4).
	using UVec2 = U32Vec2; //!< 2 components 32 bits unsigned integer vector (alias of U32Vec2).
	using UVec3 = U32Vec3; //!< 3 components 32 bits unsigned integer vector (alias of U32Vec3).
	using UVec4 = U32Vec4; //!< 4 components 32 bits unsigned integer vector (alias of U32Vec4).

	using DoubleArray = Array< Double >; //!< Double array.
	using FloatArray = Array< Float >; //!< Float array.
	using Int8Array = Array< Int8 >; //!< 8 bits signed integer array.
	using Int16Array = Array< Int16 >; //!< 16 bits signed integer array.
	using Int32Array = Array< Int32 >; //!< 32 bits signed integer array.
	using Int64Array = Array< Int64 >; //!< 64 bits signed integer array.
	using UInt8Array = Array< UInt8 >; //!< 8 bits unsigned integer array.
	using UInt16Array = Array< UInt16 >; //!< 16 bits unsigned integer array.
	using UInt32Array = Array< UInt32 >; //!< 32 bits unsigned integer array.
	using UInt64Array = Array< UInt64 >; //!< 64 bits unsigned integer array.
	using BooleanArray = Array< Boolean >; //!< Boolean array.
	using Vec2Array = Array< Vec2 >; //!< 2 components float vector array.
	using Vec3Array = Array< Vec3 >; //!< 3 components float vector array.
	using Vec4Array = Array< Vec4 >; //!< 4 components float vector array.
	using DVec2Array = Array< DVec2 >; //!< 2 components double vector array.
	using DVec3Array = Array< DVec3 >; //!< 3 components double vector array.
	using DVec4Array = Array< DVec4 >; //!< 4 components double vector array.
	using I8Vec2Array = Array< I8Vec2 >; //!< 2 components 8 bits signed integer vector array.
	using I8Vec3Array = Array< I8Vec3 >; //!< 3 components 8 bits signed integer vector array.
	using I8Vec4Array = Array< I8Vec4 >; //!< 4 components 8 bits signed integer vector array.
	using I16Vec2Array = Array< I16Vec2 >; //!< 2 components 16 bits signed integer vector array.
	using I16Vec3Array = Array< I16Vec3 >; //!< 3 components 16 bits signed integer vector array.
	using I16Vec4Array = Array< I16Vec4 >; //!< 4 components 16 bits signed integer vector array.
	using I32Vec2Array = Array< I32Vec2 >; //!< 2 components 32 bits signed integer vector array.
	using I32Vec3Array = Array< I32Vec3 >; //!< 3 components 32 bits signed integer vector array.
	using I32Vec4Array = Array< I32Vec4 >; //!< 4 components 32 bits signed integer vector array.
	using I64Vec2Array = Array< I64Vec2 >; //!< 2 components 64 bits signed integer vector array.
	using I64Vec3Array = Array< I64Vec3 >; //!< 3 components 64 bits signed integer vector array.
	using I64Vec4Array = Array< I64Vec4 >; //!< 4 components 64 bits signed integer vector array.
	using U8Vec2Array = Array< U8Vec2 >; //!< 2 components 8 bits unsigned integer vector array.
	using U8Vec3Array = Array< U8Vec3 >; //!< 3 components 8 bits unsigned integer vector array.
	using U8Vec4Array = Array< U8Vec4 >; //!< 4 components 8 bits unsigned integer vector array.
	using U16Vec2Array = Array< U16Vec2 >; //!< 2 components 16 bits unsigned integer vector array.
	using U16Vec3Array = Array< U16Vec3 >; //!< 3 components 16 bits unsigned integer vector array.
	using U16Vec4Array = Array< U16Vec4 >; //!< 4 components 16 bits unsigned integer vector array.
	using U32Vec2Array = Array< U32Vec2 >; //!< 2 components 32 bits unsigned integer vector array.
	using U32Vec3Array = Array< U32Vec3 >; //!< 3 components 32 bits unsigned integer vector array.
	using U32Vec4Array = Array< U32Vec4 >; //!< 4 components 32 bits unsigned integer vector array.
	using U64Vec2Array = Array< U64Vec2 >; //!< 2 components 64 bits unsigned integer vector array.
	using U64Vec3Array = Array< U64Vec3 >; //!< 3 components 64 bits unsigned integer vector array.
	using U64Vec4Array = Array< U64Vec4 >; //!< 4 components 64 bits unsigned integer vector array.
	using BVec2Array = Array< BVec2 >; //!< 2 components boolean vector array.
	using BVec3Array = Array< BVec3 >; //!< 3 components boolean vector array.
	using BVec4Array = Array< BVec4 >; //!< 4 components boolean vector array.
	using Mat2Array = Array< Mat2 >; //!< Array of float matrices with 2 columns and 2 rows.
	using Mat2x3Array = Array< Mat2x3 >; //!< Array of float matrices with 2 columns and 3 rows.
	using Mat2x4Array = Array< Mat2x4 >; //!< Array of float matrices with 2 columns and 4 rows.
	using Mat3Array = Array< Mat3 >; //!< Array of float matrices with 3 columns and 3 rows.
	using Mat3x2Array = Array< Mat3x2 >; //!< Array of float matrices with 3 columns and 2 rows.
	using Mat3x4Array = Array< Mat3x4 >; //!< Array of float matrices with 3 columns and 4 rows.
	using Mat4Array = Array< Mat4 >; //!< Array of float matrices with 4 columns and 4 rows.
	using Mat4x2Array = Array< Mat4x2 >; //!< Array of float matrices with 4 columns and 2 rows.
	using Mat4x3Array = Array< Mat4x3 >; //!< Array of float matrices with 4 columns and 3 rows.
	using DMat2Array = Array< DMat2 >; //!< Array of double matrices with 2 columns and 2 rows.
	using DMat2x3Array = Array< DMat2x3 >; //!< Array of double matrices with 2 columns and 3 rows.
	using DMat2x4Array = Array< DMat2x4 >; //!< Array of double matrices with 2 columns and 4 rows.
	using DMat3Array = Array< DMat3 >; //!< Array of double matrices with 3 columns and 3 rows.
	using DMat3x2Array = Array< DMat3x2 >; //!< Array of double matrices with 3 columns and 2 rows.
	using DMat3x4Array = Array< DMat3x4 >; //!< Array of double matrices with 3 columns and 4 rows.
	using DMat4Array = Array< DMat4 >; //!< Array of double matrices with 4 columns and 4 rows.
	using DMat4x2Array = Array< DMat4x2 >; //!< Array of double matrices with 4 columns and 2 rows.
	using DMat4x3Array = Array< DMat4x3 >; //!< Array of double matrices with 4 columns and 3 rows.

	using IntArray = Int32Array; //!< 32 bits signed integer array (alias of Int32Array).
	using UIntArray = UInt32Array; //!< 32 bits unsigned integer array (alias of UInt32Array).
	using IVec2Array = I32Vec2Array; //!< 2 components 32 bits signed integer vector array (alias of I32Vec2Array).
	using IVec3Array = I32Vec3Array; //!< 3 components 32 bits signed integer vector array (alias of I32Vec3Array).
	using IVec4Array = I32Vec4Array; //!< 4 components 32 bits signed integer vector array (alias of I32Vec4Array).
	using UVec2Array = U32Vec2Array; //!< 2 components 32 bits unsigned integer vector array (alias of U32Vec2Array).
	using UVec3Array = U32Vec3Array; //!< 3 components 32 bits unsigned integer vector array (alias of U32Vec3Array).
	using UVec4Array = U32Vec4Array; //!< 4 components 32 bits unsigned integer vector array (alias of U32Vec4Array).
	/**@}*/
#pragma endregion
#pragma region Shader interface types
	/**
	*\name
	*	Shader interface types.
	*/
	/**@{*/
	class Struct;
	class StructInstance;

	class PushConstantBuffer;
	struct StorageBuffer;
	struct UniformBuffer;

	template< typename InstanceT >
	struct ArrayStorageBufferT;

	using ArrayStorageBuffer = ArrayStorageBufferT< StructInstance >; //!< Storage buffer holding a runtime sized array of struct instances.
	/**@}*/
#pragma endregion
#pragma region Shader I/O
	/**
	*\name
	*	Shader I/O.
	*/
	/**@{*/
	struct PerVertex;

	struct InTessellationEvaluation;
	struct OutTessellationEvaluation;

	template< ast::var::Flag FlagT >
	struct VoidT;
	template< ast::EntryPoint EntryPointT, ast::var::Flag FlagT, template< ast::var::Flag DataFlagT > typename DataT >
	struct EntryTypeT;
	template< template< ast::var::Flag FlagT > typename DataT >
	struct PatchInT;
	template< template< ast::var::Flag FlagT > typename DataT >
	struct PatchOutT;
	template< ast::EntryPoint EntryPointT, template< ast::var::Flag FlagT > typename DataT >
	struct InputT;
	template< ast::EntryPoint EntryPointT, template< ast::var::Flag FlagT > typename DataT >
	struct OutputT;
	template< ast::var::Flag FlagT, typename TypeT >
	struct RayPayloadBaseT;
	template< ast::var::Flag FlagT, typename TypeT >
	struct CallableDataBaseT;
	template< typename TypeT >
	struct HitAttributeT;

	/**
	*\brief
	*	Incoming ray payload type.
	*\tparam DataT
	*	The payload data type.
	*/
	template< typename DataT >
	using RayPayloadInT = RayPayloadBaseT< ast::var::Flag::eShaderInput, DataT >;
	/**
	*\brief
	*	Outgoing ray payload type.
	*\tparam DataT
	*	The payload data type.
	*/
	template< typename DataT >
	using RayPayloadT = RayPayloadBaseT< ast::var::Flag::eShaderOutput, DataT >;
	/**
	*\brief
	*	Incoming callable data type.
	*\tparam DataT
	*	The callable data type.
	*/
	template< typename DataT >
	using CallableDataInT = CallableDataBaseT< ast::var::Flag::eShaderInput, DataT >;
	/**
	*\brief
	*	Outgoing callable data type.
	*\tparam DataT
	*	The callable data type.
	*/
	template< typename DataT >
	using CallableDataT = CallableDataBaseT< ast::var::Flag::eShaderOutput, DataT >;

	/**
	*\brief
	*	Shader stage input without user data.
	*\tparam EntryPointT
	*	The shader entry point kind.
	*/
	template< ast::EntryPoint EntryPointT >
	using Input = InputT< EntryPointT, VoidT >;
	/**
	*\brief
	*	Shader stage output without user data.
	*\tparam EntryPointT
	*	The shader entry point kind.
	*/
	template< ast::EntryPoint EntryPointT >
	using Output = OutputT< EntryPointT, VoidT >;
	using PatchIn = PatchInT< VoidT >; //!< Tessellation patch input without user data.
	using PatchOut = PatchOutT< VoidT >; //!< Tessellation patch output without user data.
	/**@}*/
#pragma endregion
#pragma region Images
	/**
	*\name
	*	Images.
	*/
	/**@{*/
	struct StorageImage;
	template< ast::type::ImageFormat FormatT
		, ast::type::AccessKind AccessT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT >
	struct StorageImageT;

	/**
	*\brief
	*	Buffer storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImageBufferT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::eBuffer
		, false
		, false >;
	/**
	*\brief
	*	1D storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage1DT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e1D
		, false
		, false >;
	/**
	*\brief
	*	2D storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage2DT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e2D
		, false
		, false >;
	/**
	*\brief
	*	3D storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage3DT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e3D
		, false
		, false >;
	/**
	*\brief
	*	Cube storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImageCubeT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::eCube
		, false
		, false >;
	/**
	*\brief
	*	1D array storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage1DArrayT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e1D
		, true
		, false >;
	/**
	*\brief
	*	2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage2DArrayT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e2D
		, true
		, false >;
	/**
	*\brief
	*	Cube array storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImageCubeArrayT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::eCube
		, true
		, false >;
	/**
	*\brief
	*	Multisampled 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage2DMST = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e2D
		, false
		, true >;
	/**
	*\brief
	*	Multisampled 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*/
	template< ast::type::ImageFormat FormatT, ast::type::AccessKind AccessT >
	using StorageImage2DMSArrayT = StorageImageT< FormatT
		, AccessT
		, ast::type::ImageDim::e2D
		, true
		, true >;

	/**
	*\brief
	*	Read only buffer storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImageBufferT = StorageImageBufferT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only 1D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage1DT = StorageImage1DT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage2DT = StorageImage2DT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only 3D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage3DT = StorageImage3DT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only cube storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImageCubeT = StorageImageCubeT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only 1D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage1DArrayT = StorageImage1DArrayT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage2DArrayT = StorageImage2DArrayT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only cube array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImageCubeArrayT = StorageImageCubeArrayT< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only multisampled 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage2DMST = StorageImage2DMST< FormatT, ast::type::AccessKind::eRead >;
	/**
	*\brief
	*	Read only multisampled 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RImage2DMSArrayT = StorageImage2DMSArrayT< FormatT, ast::type::AccessKind::eRead >;

	/**
	*\brief
	*	Write only buffer storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImageBufferT = StorageImageBufferT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only 1D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage1DT = StorageImage1DT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage2DT = StorageImage2DT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only 3D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage3DT = StorageImage3DT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only cube storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImageCubeT = StorageImageCubeT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only 1D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage1DArrayT = StorageImage1DArrayT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage2DArrayT = StorageImage2DArrayT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only cube array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImageCubeArrayT = StorageImageCubeArrayT< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only multisampled 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage2DMST = StorageImage2DMST< FormatT, ast::type::AccessKind::eWrite >;
	/**
	*\brief
	*	Write only multisampled 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using WImage2DMSArrayT = StorageImage2DMSArrayT< FormatT, ast::type::AccessKind::eWrite >;

	/**
	*\brief
	*	Read/write buffer storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImageBufferT = StorageImageBufferT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write 1D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage1DT = StorageImage1DT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage2DT = StorageImage2DT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write 3D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage3DT = StorageImage3DT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write cube storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImageCubeT = StorageImageCubeT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write 1D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage1DArrayT = StorageImage1DArrayT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage2DArrayT = StorageImage2DArrayT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write cube array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImageCubeArrayT = StorageImageCubeArrayT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write multisampled 2D storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage2DMST = StorageImage2DMST< FormatT, ast::type::AccessKind::eReadWrite >;
	/**
	*\brief
	*	Read/write multisampled 2D array storage image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using RWImage2DMSArrayT = StorageImage2DMSArrayT< FormatT, ast::type::AccessKind::eReadWrite >;
	/**@}*/
#pragma endregion
#pragma region Samplers
	/**
	*\name
	*	Samplers.
	*/
	/**@{*/
	struct Sampler;
	template< bool ComparisonT >
	struct SamplerT;
	/**@}*/
#pragma endregion
#pragma region Sampled images
	/**
	*\name
	*	Sampled images.
	*/
	/**@{*/
	struct SampledImage;
	template< ast::type::ImageFormat FormatT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT >
	struct SampledImageT;

	/**
	*\brief
	*	Buffer sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImageBufferT = SampledImageT< FormatT
		, ast::type::ImageDim::eBuffer
		, false
		, false >;
	/**
	*\brief
	*	1D sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage1DT = SampledImageT< FormatT
		, ast::type::ImageDim::e1D
		, false
		, false >;
	/**
	*\brief
	*	2D sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage2DT = SampledImageT< FormatT
		, ast::type::ImageDim::e2D
		, false
		, false >;
	/**
	*\brief
	*	3D sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage3DT = SampledImageT< FormatT
		, ast::type::ImageDim::e3D
		, false
		, false >;
	/**
	*\brief
	*	Cube sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImageCubeT = SampledImageT< FormatT
		, ast::type::ImageDim::eCube
		, false
		, false >;
	/**
	*\brief
	*	1D array sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage1DArrayT = SampledImageT< FormatT
		, ast::type::ImageDim::e1D
		, true
		, false >;
	/**
	*\brief
	*	2D array sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage2DArrayT = SampledImageT< FormatT
		, ast::type::ImageDim::e2D
		, true
		, false >;
	/**
	*\brief
	*	Cube array sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImageCubeArrayT = SampledImageT< FormatT
		, ast::type::ImageDim::eCube
		, true
		, false >;
	/**
	*\brief
	*	Multisampled 2D sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage2DMST = SampledImageT< FormatT
		, ast::type::ImageDim::e2D
		, false
		, true >;
	/**
	*\brief
	*	Multisampled 2D array sampled image type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using SampledImage2DMSArrayT = SampledImageT< FormatT
		, ast::type::ImageDim::e2D
		, true
		, true >;
	/**@}*/
#pragma endregion
#pragma region Combined Sampler and Images
	/**
	*\name
	*	Combined Sampler and Images.
	*/
	/**@{*/
	struct CombinedImage;
	template< ast::type::ImageFormat FormatT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT
		, bool DepthT = false >
	struct CombinedImageT;

	/**
	*\brief
	*	Buffer combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImageBufferT = CombinedImageT< FormatT
		, ast::type::ImageDim::eBuffer
		, false
		, false
		, false >;
	/**
	*\brief
	*	1D combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage1DT = CombinedImageT< FormatT
		, ast::type::ImageDim::e1D
		, false
		, false
		, false >;
	/**
	*\brief
	*	2D combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DT = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, false
		, false
		, false >;
	/**
	*\brief
	*	3D combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage3DT = CombinedImageT< FormatT
		, ast::type::ImageDim::e3D
		, false
		, false
		, false >;
	/**
	*\brief
	*	Cube combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImageCubeT = CombinedImageT< FormatT
		, ast::type::ImageDim::eCube
		, false
		, false
		, false >;
	/**
	*\brief
	*	1D array combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage1DArrayT = CombinedImageT< FormatT
		, ast::type::ImageDim::e1D
		, true
		, false
		, false >;
	/**
	*\brief
	*	2D array combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DArrayT = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, true
		, false
		, false >;
	/**
	*\brief
	*	Cube array combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImageCubeArrayT = CombinedImageT< FormatT
		, ast::type::ImageDim::eCube
		, true
		, false
		, false >;
	/**
	*\brief
	*	1D shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage1DShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::e1D
		, false
		, false
		, true >;
	/**
	*\brief
	*	2D shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, false
		, false
		, true >;
	/**
	*\brief
	*	Cube shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImageCubeShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::eCube
		, false
		, false
		, true >;
	/**
	*\brief
	*	1D array shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage1DArrayShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::e1D
		, true
		, false
		, true >;
	/**
	*\brief
	*	2D array shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DArrayShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, true
		, false
		, true >;
	/**
	*\brief
	*	Cube array shadow (depth) combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImageCubeArrayShadowT = CombinedImageT< FormatT
		, ast::type::ImageDim::eCube
		, true
		, false
		, true >;
	/**
	*\brief
	*	Multisampled 2D combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DMST = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, false
		, true
		, false >;
	/**
	*\brief
	*	Multisampled 2D array combined image/sampler type.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	using CombinedImage2DMSArrayT = CombinedImageT< FormatT
		, ast::type::ImageDim::e2D
		, true
		, true
		, false >;
	/**@}*/
#pragma endregion
#pragma region Function related
	/**
	*\name
	*	Function related.
	*/
	/**@{*/
	template< typename RetT, typename ... ParamsT >
	struct Function;
	template< typename TypeT >
	struct Param;
	template< typename TypeT >
	struct InParam;
	template< typename TypeT >
	struct OutParam;
	template< typename TypeT >
	struct InOutParam;
	template< typename TypeT >
	struct ReturnWrapperT;

	Writer_Parameter( Double );
	Writer_Parameter( Float );
	Writer_Parameter( Int8 );
	Writer_Parameter( Int16 );
	Writer_Parameter( Int32 );
	Writer_Parameter( Int64 );
	Writer_Parameter( UInt8 );
	Writer_Parameter( UInt16 );
	Writer_Parameter( UInt32 );
	Writer_Parameter( UInt64 );
	Writer_Parameter( Boolean );
	Writer_Parameter( Vec2 );
	Writer_Parameter( Vec3 );
	Writer_Parameter( Vec4 );
	Writer_Parameter( DVec2 );
	Writer_Parameter( DVec3 );
	Writer_Parameter( DVec4 );
	Writer_Parameter( HVec2 );
	Writer_Parameter( HVec4 );
	Writer_Parameter( I8Vec2 );
	Writer_Parameter( I8Vec3 );
	Writer_Parameter( I8Vec4 );
	Writer_Parameter( I16Vec2 );
	Writer_Parameter( I16Vec3 );
	Writer_Parameter( I16Vec4 );
	Writer_Parameter( I32Vec2 );
	Writer_Parameter( I32Vec3 );
	Writer_Parameter( I32Vec4 );
	Writer_Parameter( I64Vec2 );
	Writer_Parameter( I64Vec3 );
	Writer_Parameter( I64Vec4 );
	Writer_Parameter( U8Vec2 );
	Writer_Parameter( U8Vec3 );
	Writer_Parameter( U8Vec4 );
	Writer_Parameter( U16Vec2 );
	Writer_Parameter( U16Vec3 );
	Writer_Parameter( U16Vec4 );
	Writer_Parameter( U32Vec2 );
	Writer_Parameter( U32Vec3 );
	Writer_Parameter( U32Vec4 );
	Writer_Parameter( U64Vec2 );
	Writer_Parameter( U64Vec3 );
	Writer_Parameter( U64Vec4 );
	Writer_Parameter( BVec2 );
	Writer_Parameter( BVec3 );
	Writer_Parameter( BVec4 );
	Writer_Parameter( Mat2 );
	Writer_Parameter( Mat2x3 );
	Writer_Parameter( Mat2x4 );
	Writer_Parameter( Mat3 );
	Writer_Parameter( Mat3x2 );
	Writer_Parameter( Mat3x4 );
	Writer_Parameter( Mat4 );
	Writer_Parameter( Mat4x2 );
	Writer_Parameter( Mat4x3 );
	Writer_Parameter( DMat2 );
	Writer_Parameter( DMat2x3 );
	Writer_Parameter( DMat2x4 );
	Writer_Parameter( DMat3 );
	Writer_Parameter( DMat3x2 );
	Writer_Parameter( DMat3x4 );
	Writer_Parameter( DMat4 );
	Writer_Parameter( DMat4x2 );
	Writer_Parameter( DMat4x3 );

	Writer_Parameter( DoubleArray );
	Writer_Parameter( FloatArray );
	Writer_Parameter( Int8Array );
	Writer_Parameter( Int16Array );
	Writer_Parameter( Int32Array );
	Writer_Parameter( Int64Array );
	Writer_Parameter( UInt8Array );
	Writer_Parameter( UInt16Array );
	Writer_Parameter( UInt32Array );
	Writer_Parameter( UInt64Array );
	Writer_Parameter( BooleanArray );
	Writer_Parameter( Vec2Array );
	Writer_Parameter( Vec3Array );
	Writer_Parameter( Vec4Array );
	Writer_Parameter( DVec2Array );
	Writer_Parameter( DVec3Array );
	Writer_Parameter( DVec4Array );
	Writer_Parameter( I8Vec2Array );
	Writer_Parameter( I8Vec3Array );
	Writer_Parameter( I8Vec4Array );
	Writer_Parameter( I16Vec2Array );
	Writer_Parameter( I16Vec3Array );
	Writer_Parameter( I16Vec4Array );
	Writer_Parameter( I32Vec2Array );
	Writer_Parameter( I32Vec3Array );
	Writer_Parameter( I32Vec4Array );
	Writer_Parameter( I64Vec2Array );
	Writer_Parameter( I64Vec3Array );
	Writer_Parameter( I64Vec4Array );
	Writer_Parameter( U8Vec2Array );
	Writer_Parameter( U8Vec3Array );
	Writer_Parameter( U8Vec4Array );
	Writer_Parameter( U16Vec2Array );
	Writer_Parameter( U16Vec3Array );
	Writer_Parameter( U16Vec4Array );
	Writer_Parameter( U32Vec2Array );
	Writer_Parameter( U32Vec3Array );
	Writer_Parameter( U32Vec4Array );
	Writer_Parameter( U64Vec2Array );
	Writer_Parameter( U64Vec3Array );
	Writer_Parameter( U64Vec4Array );
	Writer_Parameter( BVec2Array );
	Writer_Parameter( BVec3Array );
	Writer_Parameter( BVec4Array );
	Writer_Parameter( Mat2Array );
	Writer_Parameter( Mat2x3Array );
	Writer_Parameter( Mat2x4Array );
	Writer_Parameter( Mat3Array );
	Writer_Parameter( Mat3x2Array );
	Writer_Parameter( Mat3x4Array );
	Writer_Parameter( Mat4Array );
	Writer_Parameter( Mat4x2Array );
	Writer_Parameter( Mat4x3Array );
	Writer_Parameter( DMat2Array );
	Writer_Parameter( DMat2x3Array );
	Writer_Parameter( DMat2x4Array );
	Writer_Parameter( DMat3Array );
	Writer_Parameter( DMat3x2Array );
	Writer_Parameter( DMat3x4Array );
	Writer_Parameter( DMat4Array );
	Writer_Parameter( DMat4x2Array );
	Writer_Parameter( DMat4x3Array );

	Writer_Parameter( Int );
	Writer_Parameter( UInt );
	Writer_Parameter( IVec2 );
	Writer_Parameter( IVec3 );
	Writer_Parameter( IVec4 );
	Writer_Parameter( UVec2 );
	Writer_Parameter( UVec3 );
	Writer_Parameter( UVec4 );

	Writer_Parameter( IntArray );
	Writer_Parameter( UIntArray );
	Writer_Parameter( IVec2Array );
	Writer_Parameter( IVec3Array );
	Writer_Parameter( IVec4Array );
	Writer_Parameter( UVec2Array );
	Writer_Parameter( UVec3Array );
	Writer_Parameter( UVec4Array );
	/**@}*/
#pragma endregion
#pragma region Function and images related
	/**
	*\name
	*	Function and images related.
	*/
	/**@{*/
/**
*\brief
*	Declares the aliases for a storage image type and a format.
*\remarks
*	Declares the PrefixTypeNameFormatNameT template alias (on the access kind), and the R, W and RW aliases,
*	along with their function parameter aliases (see Writer_Parameter and Writer_ArrayParameter).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] FormatName
*	The format name used in the aliases.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_StorageImageEx( Prefix, TypeName, Format, FormatName, Suffix )\
		template< ast::type::AccessKind AccessT >\
		using Prefix##TypeName##FormatName##T = Storage##TypeName##T< ast::type::ImageFormat::e##Format##Suffix, AccessT >;\
		using R##Prefix##TypeName##FormatName = R##TypeName##T< ast::type::ImageFormat::e##Format##Suffix >;\
		Writer_Parameter( R##Prefix##TypeName##FormatName );\
		Writer_ArrayParameter( R##Prefix##TypeName##FormatName );\
		using W##Prefix##TypeName##FormatName = W##TypeName##T< ast::type::ImageFormat::e##Format##Suffix >;\
		Writer_Parameter( W##Prefix##TypeName##FormatName );\
		Writer_ArrayParameter( W##Prefix##TypeName##FormatName );\
		using RW##Prefix##TypeName##FormatName = RW##TypeName##T< ast::type::ImageFormat::e##Format##Suffix >;\
		Writer_Parameter( RW##Prefix##TypeName##FormatName );\
		Writer_ArrayParameter( RW##Prefix##TypeName##FormatName )

/**
*\brief
*	Declares the alias for a sampled or combined image type and a format,
*	along with its function parameter aliases (see Writer_Parameter and Writer_ArrayParameter).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] Type
*	The image kind (Combined or Sampled).
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] FormatName
*	The format name used in the aliases.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_UniformImageEx( Prefix, Type, TypeName, Format, FormatName, Suffix )\
		using Prefix##Type##TypeName##FormatName = Type##TypeName##T< ast::type::ImageFormat::e##Format##Suffix >;\
		Writer_Parameter( Prefix##Type##TypeName##FormatName );\
		Writer_ArrayParameter( Prefix##Type##TypeName##FormatName )

/**
*\brief
*	Declares the aliases for a combined image/sampler type and a format (see Writer_UniformImageEx).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] FormatName
*	The format name used in the aliases.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_CombinedImageEx( Prefix, TypeName, Format, FormatName, Suffix )\
		Writer_UniformImageEx( Prefix, Combined, TypeName, Format, FormatName, Suffix )

/**
*\brief
*	Declares the aliases for a sampled image type and a format (see Writer_UniformImageEx).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] FormatName
*	The format name used in the aliases.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_SampledImageEx( Prefix, TypeName, Format, FormatName, Suffix )\
		Writer_UniformImageEx( Prefix, Sampled, TypeName, Format, FormatName, Suffix )

/**
*\brief
*	Declares the aliases for a storage image type and a format, the format name being the format itself (see Writer_StorageImageEx).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_StorageImage( Prefix, TypeName, Format, Suffix )\
		Writer_StorageImageEx( Prefix, TypeName, Format, Format, Suffix )\

/**
*\brief
*	Declares the aliases for a combined image/sampler type and a format, the format name being the format itself (see Writer_CombinedImageEx).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_CombinedImage( Prefix, TypeName, Format, Suffix )\
		Writer_CombinedImageEx( Prefix, TypeName, Format, Format, Suffix )

/**
*\brief
*	Declares the aliases for a sampled image type and a format, the format name being the format itself (see Writer_SampledImageEx).
*\param[in] Prefix
*	The aliases prefix.
*\param[in] TypeName
*	The image type name (Image1D, Image2DArray, ...).
*\param[in] Format
*	The ast::type::ImageFormat value name, without its e prefix and its suffix.
*\param[in] Suffix
*	The ast::type::ImageFormat value suffix.
*/
#	define Writer_SampledImage( Prefix, TypeName, Format, Suffix )\
		Writer_SampledImageEx( Prefix, TypeName, Format, Format, Suffix )

	Writer_StorageImageEx( , ImageBuffer, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image1D, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image2D, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image3D, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , ImageCube, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image1DArray, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image2DArray, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , ImageCubeArray, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image2DMS, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , Image2DMSArray, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , ImageBuffer, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image1D, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image2D, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image3D, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , ImageCube, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image1DArray, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image2DArray, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , ImageCubeArray, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image2DMS, RgbaTypeless, Rgba, );
	Writer_CombinedImageEx( , Image2DMSArray, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , ImageBuffer, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image1D, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image2D, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image3D, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , ImageCube, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image1DArray, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image2DArray, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , ImageCubeArray, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image2DMS, RgbaTypeless, Rgba, );
	Writer_SampledImageEx( , Image2DMSArray, RgbaTypeless, Rgba, );
	Writer_StorageImageEx( , ImageBuffer, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image1D, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image2D, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image3D, RgTypeless, Rg, );
	Writer_StorageImageEx( , ImageCube, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image1DArray, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image2DArray, RgTypeless, Rg, );
	Writer_StorageImageEx( , ImageCubeArray, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image2DMS, RgTypeless, Rg, );
	Writer_StorageImageEx( , Image2DMSArray, RgTypeless, Rg, );
	Writer_CombinedImageEx( , ImageBuffer, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image1D, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image2D, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image3D, RgTypeless, Rg, );
	Writer_CombinedImageEx( , ImageCube, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image1DArray, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image2DArray, RgTypeless, Rg, );
	Writer_CombinedImageEx( , ImageCubeArray, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image2DMS, RgTypeless, Rg, );
	Writer_CombinedImageEx( , Image2DMSArray, RgTypeless, Rg, );
	Writer_SampledImageEx( , ImageBuffer, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image1D, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image2D, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image3D, RgTypeless, Rg, );
	Writer_SampledImageEx( , ImageCube, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image1DArray, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image2DArray, RgTypeless, Rg, );
	Writer_SampledImageEx( , ImageCubeArray, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image2DMS, RgTypeless, Rg, );
	Writer_SampledImageEx( , Image2DMSArray, RgTypeless, Rg, );
	Writer_StorageImageEx( , ImageBuffer, RTypeless, R, );
	Writer_StorageImageEx( , Image1D, RTypeless, R, );
	Writer_StorageImageEx( , Image2D, RTypeless, R, );
	Writer_StorageImageEx( , Image3D, RTypeless, R, );
	Writer_StorageImageEx( , ImageCube, RTypeless, R, );
	Writer_StorageImageEx( , Image1DArray, RTypeless, R, );
	Writer_StorageImageEx( , Image2DArray, RTypeless, R, );
	Writer_StorageImageEx( , ImageCubeArray, RTypeless, R, );
	Writer_StorageImageEx( , Image2DMS, RTypeless, R, );
	Writer_StorageImageEx( , Image2DMSArray, RTypeless, R, );
	Writer_CombinedImageEx( , ImageBuffer, RTypeless, R, );
	Writer_CombinedImageEx( , Image1D, RTypeless, R, );
	Writer_CombinedImageEx( , Image2D, RTypeless, R, );
	Writer_CombinedImageEx( , Image3D, RTypeless, R, );
	Writer_CombinedImageEx( , ImageCube, RTypeless, R, );
	Writer_CombinedImageEx( , Image1DArray, RTypeless, R, );
	Writer_CombinedImageEx( , Image2DArray, RTypeless, R, );
	Writer_CombinedImageEx( , ImageCubeArray, RTypeless, R, );
	Writer_CombinedImageEx( , Image2DMS, RTypeless, R, );
	Writer_CombinedImageEx( , Image2DMSArray, RTypeless, R, );
	Writer_SampledImageEx( , ImageBuffer, RTypeless, R, );
	Writer_SampledImageEx( , Image1D, RTypeless, R, );
	Writer_SampledImageEx( , Image2D, RTypeless, R, );
	Writer_SampledImageEx( , Image3D, RTypeless, R, );
	Writer_SampledImageEx( , ImageCube, RTypeless, R, );
	Writer_SampledImageEx( , Image1DArray, RTypeless, R, );
	Writer_SampledImageEx( , Image2DArray, RTypeless, R, );
	Writer_SampledImageEx( , ImageCubeArray, RTypeless, R, );
	Writer_SampledImageEx( , Image2DMS, RTypeless, R, );
	Writer_SampledImageEx( , Image2DMSArray, RTypeless, R, );
	Writer_StorageImage( , ImageBuffer, Rgba32, f );
	Writer_StorageImage( , Image1D, Rgba32, f );
	Writer_StorageImage( , Image2D, Rgba32, f );
	Writer_StorageImage( , Image3D, Rgba32, f );
	Writer_StorageImage( , ImageCube, Rgba32, f );
	Writer_StorageImage( , Image1DArray, Rgba32, f );
	Writer_StorageImage( , Image2DArray, Rgba32, f );
	Writer_StorageImage( , ImageCubeArray, Rgba32, f );
	Writer_StorageImage( , Image2DMS, Rgba32, f );
	Writer_StorageImage( , Image2DMSArray, Rgba32, f );
	Writer_CombinedImage( , ImageBuffer, Rgba32, f );
	Writer_CombinedImage( , Image1D, Rgba32, f );
	Writer_CombinedImage( , Image2D, Rgba32, f );
	Writer_CombinedImage( , Image3D, Rgba32, f );
	Writer_CombinedImage( , ImageCube, Rgba32, f );
	Writer_CombinedImage( , Image1DArray, Rgba32, f );
	Writer_CombinedImage( , Image2DArray, Rgba32, f );
	Writer_CombinedImage( , ImageCubeArray, Rgba32, f );
	Writer_CombinedImage( , Image2DMS, Rgba32, f );
	Writer_CombinedImage( , Image2DMSArray, Rgba32, f );
	Writer_SampledImage( , ImageBuffer, Rgba32, f );
	Writer_SampledImage( , Image1D, Rgba32, f );
	Writer_SampledImage( , Image2D, Rgba32, f );
	Writer_SampledImage( , Image3D, Rgba32, f );
	Writer_SampledImage( , ImageCube, Rgba32, f );
	Writer_SampledImage( , Image1DArray, Rgba32, f );
	Writer_SampledImage( , Image2DArray, Rgba32, f );
	Writer_SampledImage( , ImageCubeArray, Rgba32, f );
	Writer_SampledImage( , Image2DMS, Rgba32, f );
	Writer_SampledImage( , Image2DMSArray, Rgba32, f );
	Writer_StorageImage( , ImageBuffer, Rgba16, f );
	Writer_StorageImage( , Image1D, Rgba16, f );
	Writer_StorageImage( , Image2D, Rgba16, f );
	Writer_StorageImage( , Image3D, Rgba16, f );
	Writer_StorageImage( , ImageCube, Rgba16, f );
	Writer_StorageImage( , Image1DArray, Rgba16, f );
	Writer_StorageImage( , Image2DArray, Rgba16, f );
	Writer_StorageImage( , ImageCubeArray, Rgba16, f );
	Writer_StorageImage( , Image2DMS, Rgba16, f );
	Writer_StorageImage( , Image2DMSArray, Rgba16, f );
	Writer_CombinedImage( , ImageBuffer, Rgba16, f );
	Writer_CombinedImage( , Image1D, Rgba16, f );
	Writer_CombinedImage( , Image2D, Rgba16, f );
	Writer_CombinedImage( , Image3D, Rgba16, f );
	Writer_CombinedImage( , ImageCube, Rgba16, f );
	Writer_CombinedImage( , Image1DArray, Rgba16, f );
	Writer_CombinedImage( , Image2DArray, Rgba16, f );
	Writer_CombinedImage( , ImageCubeArray, Rgba16, f );
	Writer_CombinedImage( , Image2DMS, Rgba16, f );
	Writer_CombinedImage( , Image2DMSArray, Rgba16, f );
	Writer_SampledImage( , ImageBuffer, Rgba16, f );
	Writer_SampledImage( , Image1D, Rgba16, f );
	Writer_SampledImage( , Image2D, Rgba16, f );
	Writer_SampledImage( , Image3D, Rgba16, f );
	Writer_SampledImage( , ImageCube, Rgba16, f );
	Writer_SampledImage( , Image1DArray, Rgba16, f );
	Writer_SampledImage( , Image2DArray, Rgba16, f );
	Writer_SampledImage( , ImageCubeArray, Rgba16, f );
	Writer_SampledImage( , Image2DMS, Rgba16, f );
	Writer_SampledImage( , Image2DMSArray, Rgba16, f );
	Writer_StorageImage( , ImageBuffer, R11fG11fB10f, );
	Writer_StorageImage( , Image1D, R11fG11fB10f, );
	Writer_StorageImage( , Image2D, R11fG11fB10f, );
	Writer_StorageImage( , Image3D, R11fG11fB10f, );
	Writer_StorageImage( , ImageCube, R11fG11fB10f, );
	Writer_StorageImage( , Image1DArray, R11fG11fB10f, );
	Writer_StorageImage( , Image2DArray, R11fG11fB10f, );
	Writer_StorageImage( , ImageCubeArray, R11fG11fB10f, );
	Writer_StorageImage( , Image2DMS, R11fG11fB10f, );
	Writer_StorageImage( , Image2DMSArray, R11fG11fB10f, );
	Writer_CombinedImage( , ImageBuffer, R11fG11fB10f, );
	Writer_CombinedImage( , Image1D, R11fG11fB10f, );
	Writer_CombinedImage( , Image2D, R11fG11fB10f, );
	Writer_CombinedImage( , Image3D, R11fG11fB10f, );
	Writer_CombinedImage( , ImageCube, R11fG11fB10f, );
	Writer_CombinedImage( , Image1DArray, R11fG11fB10f, );
	Writer_CombinedImage( , Image2DArray, R11fG11fB10f, );
	Writer_CombinedImage( , ImageCubeArray, R11fG11fB10f, );
	Writer_CombinedImage( , Image2DMS, R11fG11fB10f, );
	Writer_CombinedImage( , Image2DMSArray, R11fG11fB10f, );
	Writer_SampledImage( , ImageBuffer, R11fG11fB10f, );
	Writer_SampledImage( , Image1D, R11fG11fB10f, );
	Writer_SampledImage( , Image2D, R11fG11fB10f, );
	Writer_SampledImage( , Image3D, R11fG11fB10f, );
	Writer_SampledImage( , ImageCube, R11fG11fB10f, );
	Writer_SampledImage( , Image1DArray, R11fG11fB10f, );
	Writer_SampledImage( , Image2DArray, R11fG11fB10f, );
	Writer_SampledImage( , ImageCubeArray, R11fG11fB10f, );
	Writer_SampledImage( , Image2DMS, R11fG11fB10f, );
	Writer_SampledImage( , Image2DMSArray, R11fG11fB10f, );
	Writer_StorageImage( , ImageBuffer, Rgba16Snorm, );
	Writer_StorageImage( , Image1D, Rgba16Snorm, );
	Writer_StorageImage( , Image2D, Rgba16Snorm, );
	Writer_StorageImage( , Image3D, Rgba16Snorm, );
	Writer_StorageImage( , ImageCube, Rgba16Snorm, );
	Writer_StorageImage( , Image1DArray, Rgba16Snorm, );
	Writer_StorageImage( , Image2DArray, Rgba16Snorm, );
	Writer_StorageImage( , ImageCubeArray, Rgba16Snorm, );
	Writer_StorageImage( , Image2DMS, Rgba16Snorm, );
	Writer_StorageImage( , Image2DMSArray, Rgba16Snorm, );
	Writer_CombinedImage( , ImageBuffer, Rgba16Snorm, );
	Writer_CombinedImage( , Image1D, Rgba16Snorm, );
	Writer_CombinedImage( , Image2D, Rgba16Snorm, );
	Writer_CombinedImage( , Image3D, Rgba16Snorm, );
	Writer_CombinedImage( , ImageCube, Rgba16Snorm, );
	Writer_CombinedImage( , Image1DArray, Rgba16Snorm, );
	Writer_CombinedImage( , Image2DArray, Rgba16Snorm, );
	Writer_CombinedImage( , ImageCubeArray, Rgba16Snorm, );
	Writer_CombinedImage( , Image2DMS, Rgba16Snorm, );
	Writer_CombinedImage( , Image2DMSArray, Rgba16Snorm, );
	Writer_SampledImage( , ImageBuffer, Rgba16Snorm, );
	Writer_SampledImage( , Image1D, Rgba16Snorm, );
	Writer_SampledImage( , Image2D, Rgba16Snorm, );
	Writer_SampledImage( , Image3D, Rgba16Snorm, );
	Writer_SampledImage( , ImageCube, Rgba16Snorm, );
	Writer_SampledImage( , Image1DArray, Rgba16Snorm, );
	Writer_SampledImage( , Image2DArray, Rgba16Snorm, );
	Writer_SampledImage( , ImageCubeArray, Rgba16Snorm, );
	Writer_SampledImage( , Image2DMS, Rgba16Snorm, );
	Writer_SampledImage( , Image2DMSArray, Rgba16Snorm, );
	Writer_StorageImage( , ImageBuffer, Rgba16Unorm, );
	Writer_StorageImage( , Image1D, Rgba16Unorm, );
	Writer_StorageImage( , Image2D, Rgba16Unorm, );
	Writer_StorageImage( , Image3D, Rgba16Unorm, );
	Writer_StorageImage( , ImageCube, Rgba16Unorm, );
	Writer_StorageImage( , Image1DArray, Rgba16Unorm, );
	Writer_StorageImage( , Image2DArray, Rgba16Unorm, );
	Writer_StorageImage( , ImageCubeArray, Rgba16Unorm, );
	Writer_StorageImage( , Image2DMS, Rgba16Unorm, );
	Writer_StorageImage( , Image2DMSArray, Rgba16Unorm, );
	Writer_CombinedImage( , ImageBuffer, Rgba16Unorm, );
	Writer_CombinedImage( , Image1D, Rgba16Unorm, );
	Writer_CombinedImage( , Image2D, Rgba16Unorm, );
	Writer_CombinedImage( , Image3D, Rgba16Unorm, );
	Writer_CombinedImage( , ImageCube, Rgba16Unorm, );
	Writer_CombinedImage( , Image1DArray, Rgba16Unorm, );
	Writer_CombinedImage( , Image2DArray, Rgba16Unorm, );
	Writer_CombinedImage( , ImageCubeArray, Rgba16Unorm, );
	Writer_CombinedImage( , Image2DMS, Rgba16Unorm, );
	Writer_CombinedImage( , Image2DMSArray, Rgba16Unorm, );
	Writer_SampledImage( , ImageBuffer, Rgba16Unorm, );
	Writer_SampledImage( , Image1D, Rgba16Unorm, );
	Writer_SampledImage( , Image2D, Rgba16Unorm, );
	Writer_SampledImage( , Image3D, Rgba16Unorm, );
	Writer_SampledImage( , ImageCube, Rgba16Unorm, );
	Writer_SampledImage( , Image1DArray, Rgba16Unorm, );
	Writer_SampledImage( , Image2DArray, Rgba16Unorm, );
	Writer_SampledImage( , ImageCubeArray, Rgba16Unorm, );
	Writer_SampledImage( , Image2DMS, Rgba16Unorm, );
	Writer_SampledImage( , Image2DMSArray, Rgba16Unorm, );
	Writer_StorageImage( , ImageBuffer, Rgba8Snorm, );
	Writer_StorageImage( , Image1D, Rgba8Snorm, );
	Writer_StorageImage( , Image2D, Rgba8Snorm, );
	Writer_StorageImage( , Image3D, Rgba8Snorm, );
	Writer_StorageImage( , ImageCube, Rgba8Snorm, );
	Writer_StorageImage( , Image1DArray, Rgba8Snorm, );
	Writer_StorageImage( , Image2DArray, Rgba8Snorm, );
	Writer_StorageImage( , ImageCubeArray, Rgba8Snorm, );
	Writer_StorageImage( , Image2DMS, Rgba8Snorm, );
	Writer_StorageImage( , Image2DMSArray, Rgba8Snorm, );
	Writer_CombinedImage( , ImageBuffer, Rgba8Snorm, );
	Writer_CombinedImage( , Image1D, Rgba8Snorm, );
	Writer_CombinedImage( , Image2D, Rgba8Snorm, );
	Writer_CombinedImage( , Image3D, Rgba8Snorm, );
	Writer_CombinedImage( , ImageCube, Rgba8Snorm, );
	Writer_CombinedImage( , Image1DArray, Rgba8Snorm, );
	Writer_CombinedImage( , Image2DArray, Rgba8Snorm, );
	Writer_CombinedImage( , ImageCubeArray, Rgba8Snorm, );
	Writer_CombinedImage( , Image2DMS, Rgba8Snorm, );
	Writer_CombinedImage( , Image2DMSArray, Rgba8Snorm, );
	Writer_SampledImage( , ImageBuffer, Rgba8Snorm, );
	Writer_SampledImage( , Image1D, Rgba8Snorm, );
	Writer_SampledImage( , Image2D, Rgba8Snorm, );
	Writer_SampledImage( , Image3D, Rgba8Snorm, );
	Writer_SampledImage( , ImageCube, Rgba8Snorm, );
	Writer_SampledImage( , Image1DArray, Rgba8Snorm, );
	Writer_SampledImage( , Image2DArray, Rgba8Snorm, );
	Writer_SampledImage( , ImageCubeArray, Rgba8Snorm, );
	Writer_SampledImage( , Image2DMS, Rgba8Snorm, );
	Writer_SampledImage( , Image2DMSArray, Rgba8Snorm, );
	Writer_StorageImage( , ImageBuffer, Rgba8Unorm, );
	Writer_StorageImage( , Image1D, Rgba8Unorm, );
	Writer_StorageImage( , Image2D, Rgba8Unorm, );
	Writer_StorageImage( , Image3D, Rgba8Unorm, );
	Writer_StorageImage( , ImageCube, Rgba8Unorm, );
	Writer_StorageImage( , Image1DArray, Rgba8Unorm, );
	Writer_StorageImage( , Image2DArray, Rgba8Unorm, );
	Writer_StorageImage( , ImageCubeArray, Rgba8Unorm, );
	Writer_StorageImage( , Image2DMS, Rgba8Unorm, );
	Writer_StorageImage( , Image2DMSArray, Rgba8Unorm, );
	Writer_CombinedImage( , ImageBuffer, Rgba8Unorm, );
	Writer_CombinedImage( , Image1D, Rgba8Unorm, );
	Writer_CombinedImage( , Image2D, Rgba8Unorm, );
	Writer_CombinedImage( , Image3D, Rgba8Unorm, );
	Writer_CombinedImage( , ImageCube, Rgba8Unorm, );
	Writer_CombinedImage( , Image1DArray, Rgba8Unorm, );
	Writer_CombinedImage( , Image2DArray, Rgba8Unorm, );
	Writer_CombinedImage( , ImageCubeArray, Rgba8Unorm, );
	Writer_CombinedImage( , Image2DMS, Rgba8Unorm, );
	Writer_CombinedImage( , Image2DMSArray, Rgba8Unorm, );
	Writer_SampledImage( , ImageBuffer, Rgba8Unorm, );
	Writer_SampledImage( , Image1D, Rgba8Unorm, );
	Writer_SampledImage( , Image2D, Rgba8Unorm, );
	Writer_SampledImage( , Image3D, Rgba8Unorm, );
	Writer_SampledImage( , ImageCube, Rgba8Unorm, );
	Writer_SampledImage( , Image1DArray, Rgba8Unorm, );
	Writer_SampledImage( , Image2DArray, Rgba8Unorm, );
	Writer_SampledImage( , ImageCubeArray, Rgba8Unorm, );
	Writer_SampledImage( , Image2DMS, Rgba8Unorm, );
	Writer_SampledImage( , Image2DMSArray, Rgba8Unorm, );
	Writer_StorageImage( , ImageBuffer, Rgb10A2, Unorm );
	Writer_StorageImage( , Image1D, Rgb10A2, Unorm );
	Writer_StorageImage( , Image2D, Rgb10A2, Unorm );
	Writer_StorageImage( , Image3D, Rgb10A2, Unorm );
	Writer_StorageImage( , ImageCube, Rgb10A2, Unorm );
	Writer_StorageImage( , Image1DArray, Rgb10A2, Unorm );
	Writer_StorageImage( , Image2DArray, Rgb10A2, Unorm );
	Writer_StorageImage( , ImageCubeArray, Rgb10A2, Unorm );
	Writer_StorageImage( , Image2DMS, Rgb10A2, Unorm );
	Writer_StorageImage( , Image2DMSArray, Rgb10A2, Unorm );
	Writer_CombinedImage( , ImageBuffer, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image1D, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image2D, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image3D, Rgb10A2, Unorm );
	Writer_CombinedImage( , ImageCube, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image1DArray, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image2DArray, Rgb10A2, Unorm );
	Writer_CombinedImage( , ImageCubeArray, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image2DMS, Rgb10A2, Unorm );
	Writer_CombinedImage( , Image2DMSArray, Rgb10A2, Unorm );
	Writer_SampledImage( , ImageBuffer, Rgb10A2, Unorm );
	Writer_SampledImage( , Image1D, Rgb10A2, Unorm );
	Writer_SampledImage( , Image2D, Rgb10A2, Unorm );
	Writer_SampledImage( , Image3D, Rgb10A2, Unorm );
	Writer_SampledImage( , ImageCube, Rgb10A2, Unorm );
	Writer_SampledImage( , Image1DArray, Rgb10A2, Unorm );
	Writer_SampledImage( , Image2DArray, Rgb10A2, Unorm );
	Writer_SampledImage( , ImageCubeArray, Rgb10A2, Unorm );
	Writer_SampledImage( , Image2DMS, Rgb10A2, Unorm );
	Writer_SampledImage( , Image2DMSArray, Rgb10A2, Unorm );
	Writer_StorageImage( , ImageBuffer, Rg32, f );
	Writer_StorageImage( , Image1D, Rg32, f );
	Writer_StorageImage( , Image2D, Rg32, f );
	Writer_StorageImage( , Image3D, Rg32, f );
	Writer_StorageImage( , ImageCube, Rg32, f );
	Writer_StorageImage( , Image1DArray, Rg32, f );
	Writer_StorageImage( , Image2DArray, Rg32, f );
	Writer_StorageImage( , ImageCubeArray, Rg32, f );
	Writer_StorageImage( , Image2DMS, Rg32, f );
	Writer_StorageImage( , Image2DMSArray, Rg32, f );
	Writer_CombinedImage( , ImageBuffer, Rg32, f );
	Writer_CombinedImage( , Image1D, Rg32, f );
	Writer_CombinedImage( , Image2D, Rg32, f );
	Writer_CombinedImage( , Image3D, Rg32, f );
	Writer_CombinedImage( , ImageCube, Rg32, f );
	Writer_CombinedImage( , Image1DArray, Rg32, f );
	Writer_CombinedImage( , Image2DArray, Rg32, f );
	Writer_CombinedImage( , ImageCubeArray, Rg32, f );
	Writer_CombinedImage( , Image2DMS, Rg32, f );
	Writer_CombinedImage( , Image2DMSArray, Rg32, f );
	Writer_SampledImage( , ImageBuffer, Rg32, f );
	Writer_SampledImage( , Image1D, Rg32, f );
	Writer_SampledImage( , Image2D, Rg32, f );
	Writer_SampledImage( , Image3D, Rg32, f );
	Writer_SampledImage( , ImageCube, Rg32, f );
	Writer_SampledImage( , Image1DArray, Rg32, f );
	Writer_SampledImage( , Image2DArray, Rg32, f );
	Writer_SampledImage( , ImageCubeArray, Rg32, f );
	Writer_SampledImage( , Image2DMS, Rg32, f );
	Writer_SampledImage( , Image2DMSArray, Rg32, f );
	Writer_StorageImage( , ImageBuffer, Rg16, f );
	Writer_StorageImage( , Image1D, Rg16, f );
	Writer_StorageImage( , Image2D, Rg16, f );
	Writer_StorageImage( , Image3D, Rg16, f );
	Writer_StorageImage( , ImageCube, Rg16, f );
	Writer_StorageImage( , Image1DArray, Rg16, f );
	Writer_StorageImage( , Image2DArray, Rg16, f );
	Writer_StorageImage( , ImageCubeArray, Rg16, f );
	Writer_StorageImage( , Image2DMS, Rg16, f );
	Writer_StorageImage( , Image2DMSArray, Rg16, f );
	Writer_CombinedImage( , ImageBuffer, Rg16, f );
	Writer_CombinedImage( , Image1D, Rg16, f );
	Writer_CombinedImage( , Image2D, Rg16, f );
	Writer_CombinedImage( , Image3D, Rg16, f );
	Writer_CombinedImage( , ImageCube, Rg16, f );
	Writer_CombinedImage( , Image1DArray, Rg16, f );
	Writer_CombinedImage( , Image2DArray, Rg16, f );
	Writer_CombinedImage( , ImageCubeArray, Rg16, f );
	Writer_CombinedImage( , Image2DMS, Rg16, f );
	Writer_CombinedImage( , Image2DMSArray, Rg16, f );
	Writer_SampledImage( , ImageBuffer, Rg16, f );
	Writer_SampledImage( , Image1D, Rg16, f );
	Writer_SampledImage( , Image2D, Rg16, f );
	Writer_SampledImage( , Image3D, Rg16, f );
	Writer_SampledImage( , ImageCube, Rg16, f );
	Writer_SampledImage( , Image1DArray, Rg16, f );
	Writer_SampledImage( , Image2DArray, Rg16, f );
	Writer_SampledImage( , ImageCubeArray, Rg16, f );
	Writer_SampledImage( , Image2DMS, Rg16, f );
	Writer_SampledImage( , Image2DMSArray, Rg16, f );
	Writer_StorageImage( , ImageBuffer, Rg16Snorm, );
	Writer_StorageImage( , Image1D, Rg16Snorm, );
	Writer_StorageImage( , Image2D, Rg16Snorm, );
	Writer_StorageImage( , Image3D, Rg16Snorm, );
	Writer_StorageImage( , ImageCube, Rg16Snorm, );
	Writer_StorageImage( , Image1DArray, Rg16Snorm, );
	Writer_StorageImage( , Image2DArray, Rg16Snorm, );
	Writer_StorageImage( , ImageCubeArray, Rg16Snorm, );
	Writer_StorageImage( , Image2DMS, Rg16Snorm, );
	Writer_StorageImage( , Image2DMSArray, Rg16Snorm, );
	Writer_CombinedImage( , ImageBuffer, Rg16Snorm, );
	Writer_CombinedImage( , Image1D, Rg16Snorm, );
	Writer_CombinedImage( , Image2D, Rg16Snorm, );
	Writer_CombinedImage( , Image3D, Rg16Snorm, );
	Writer_CombinedImage( , ImageCube, Rg16Snorm, );
	Writer_CombinedImage( , Image1DArray, Rg16Snorm, );
	Writer_CombinedImage( , Image2DArray, Rg16Snorm, );
	Writer_CombinedImage( , ImageCubeArray, Rg16Snorm, );
	Writer_CombinedImage( , Image2DMS, Rg16Snorm, );
	Writer_CombinedImage( , Image2DMSArray, Rg16Snorm, );
	Writer_SampledImage( , ImageBuffer, Rg16Snorm, );
	Writer_SampledImage( , Image1D, Rg16Snorm, );
	Writer_SampledImage( , Image2D, Rg16Snorm, );
	Writer_SampledImage( , Image3D, Rg16Snorm, );
	Writer_SampledImage( , ImageCube, Rg16Snorm, );
	Writer_SampledImage( , Image1DArray, Rg16Snorm, );
	Writer_SampledImage( , Image2DArray, Rg16Snorm, );
	Writer_SampledImage( , ImageCubeArray, Rg16Snorm, );
	Writer_SampledImage( , Image2DMS, Rg16Snorm, );
	Writer_SampledImage( , Image2DMSArray, Rg16Snorm, );
	Writer_StorageImage( , ImageBuffer, Rg16Unorm, );
	Writer_StorageImage( , Image1D, Rg16Unorm, );
	Writer_StorageImage( , Image2D, Rg16Unorm, );
	Writer_StorageImage( , Image3D, Rg16Unorm, );
	Writer_StorageImage( , ImageCube, Rg16Unorm, );
	Writer_StorageImage( , Image1DArray, Rg16Unorm, );
	Writer_StorageImage( , Image2DArray, Rg16Unorm, );
	Writer_StorageImage( , ImageCubeArray, Rg16Unorm, );
	Writer_StorageImage( , Image2DMS, Rg16Unorm, );
	Writer_StorageImage( , Image2DMSArray, Rg16Unorm, );
	Writer_CombinedImage( , ImageBuffer, Rg16Unorm, );
	Writer_CombinedImage( , Image1D, Rg16Unorm, );
	Writer_CombinedImage( , Image2D, Rg16Unorm, );
	Writer_CombinedImage( , Image3D, Rg16Unorm, );
	Writer_CombinedImage( , ImageCube, Rg16Unorm, );
	Writer_CombinedImage( , Image1DArray, Rg16Unorm, );
	Writer_CombinedImage( , Image2DArray, Rg16Unorm, );
	Writer_CombinedImage( , ImageCubeArray, Rg16Unorm, );
	Writer_CombinedImage( , Image2DMS, Rg16Unorm, );
	Writer_CombinedImage( , Image2DMSArray, Rg16Unorm, );
	Writer_SampledImage( , ImageBuffer, Rg16Unorm, );
	Writer_SampledImage( , Image1D, Rg16Unorm, );
	Writer_SampledImage( , Image2D, Rg16Unorm, );
	Writer_SampledImage( , Image3D, Rg16Unorm, );
	Writer_SampledImage( , ImageCube, Rg16Unorm, );
	Writer_SampledImage( , Image1DArray, Rg16Unorm, );
	Writer_SampledImage( , Image2DArray, Rg16Unorm, );
	Writer_SampledImage( , ImageCubeArray, Rg16Unorm, );
	Writer_SampledImage( , Image2DMS, Rg16Unorm, );
	Writer_SampledImage( , Image2DMSArray, Rg16Unorm, );
	Writer_StorageImage( , ImageBuffer, Rg8Snorm, );
	Writer_StorageImage( , Image1D, Rg8Snorm, );
	Writer_StorageImage( , Image2D, Rg8Snorm, );
	Writer_StorageImage( , Image3D, Rg8Snorm, );
	Writer_StorageImage( , ImageCube, Rg8Snorm, );
	Writer_StorageImage( , Image1DArray, Rg8Snorm, );
	Writer_StorageImage( , Image2DArray, Rg8Snorm, );
	Writer_StorageImage( , ImageCubeArray, Rg8Snorm, );
	Writer_StorageImage( , Image2DMS, Rg8Snorm, );
	Writer_StorageImage( , Image2DMSArray, Rg8Snorm, );
	Writer_CombinedImage( , ImageBuffer, Rg8Snorm, );
	Writer_CombinedImage( , Image1D, Rg8Snorm, );
	Writer_CombinedImage( , Image2D, Rg8Snorm, );
	Writer_CombinedImage( , Image3D, Rg8Snorm, );
	Writer_CombinedImage( , ImageCube, Rg8Snorm, );
	Writer_CombinedImage( , Image1DArray, Rg8Snorm, );
	Writer_CombinedImage( , Image2DArray, Rg8Snorm, );
	Writer_CombinedImage( , ImageCubeArray, Rg8Snorm, );
	Writer_CombinedImage( , Image2DMS, Rg8Snorm, );
	Writer_CombinedImage( , Image2DMSArray, Rg8Snorm, );
	Writer_SampledImage( , ImageBuffer, Rg8Snorm, );
	Writer_SampledImage( , Image1D, Rg8Snorm, );
	Writer_SampledImage( , Image2D, Rg8Snorm, );
	Writer_SampledImage( , Image3D, Rg8Snorm, );
	Writer_SampledImage( , ImageCube, Rg8Snorm, );
	Writer_SampledImage( , Image1DArray, Rg8Snorm, );
	Writer_SampledImage( , Image2DArray, Rg8Snorm, );
	Writer_SampledImage( , ImageCubeArray, Rg8Snorm, );
	Writer_SampledImage( , Image2DMS, Rg8Snorm, );
	Writer_SampledImage( , Image2DMSArray, Rg8Snorm, );
	Writer_StorageImage( , ImageBuffer, Rg8Unorm, );
	Writer_StorageImage( , Image1D, Rg8Unorm, );
	Writer_StorageImage( , Image2D, Rg8Unorm, );
	Writer_StorageImage( , Image3D, Rg8Unorm, );
	Writer_StorageImage( , ImageCube, Rg8Unorm, );
	Writer_StorageImage( , Image1DArray, Rg8Unorm, );
	Writer_StorageImage( , Image2DArray, Rg8Unorm, );
	Writer_StorageImage( , ImageCubeArray, Rg8Unorm, );
	Writer_StorageImage( , Image2DMS, Rg8Unorm, );
	Writer_StorageImage( , Image2DMSArray, Rg8Unorm, );
	Writer_CombinedImage( , ImageBuffer, Rg8Unorm, );
	Writer_CombinedImage( , Image1D, Rg8Unorm, );
	Writer_CombinedImage( , Image2D, Rg8Unorm, );
	Writer_CombinedImage( , Image3D, Rg8Unorm, );
	Writer_CombinedImage( , ImageCube, Rg8Unorm, );
	Writer_CombinedImage( , Image1DArray, Rg8Unorm, );
	Writer_CombinedImage( , Image2DArray, Rg8Unorm, );
	Writer_CombinedImage( , ImageCubeArray, Rg8Unorm, );
	Writer_CombinedImage( , Image2DMS, Rg8Unorm, );
	Writer_CombinedImage( , Image2DMSArray, Rg8Unorm, );
	Writer_SampledImage( , ImageBuffer, Rg8Unorm, );
	Writer_SampledImage( , Image1D, Rg8Unorm, );
	Writer_SampledImage( , Image2D, Rg8Unorm, );
	Writer_SampledImage( , Image3D, Rg8Unorm, );
	Writer_SampledImage( , ImageCube, Rg8Unorm, );
	Writer_SampledImage( , Image1DArray, Rg8Unorm, );
	Writer_SampledImage( , Image2DArray, Rg8Unorm, );
	Writer_SampledImage( , ImageCubeArray, Rg8Unorm, );
	Writer_SampledImage( , Image2DMS, Rg8Unorm, );
	Writer_SampledImage( , Image2DMSArray, Rg8Unorm, );
	Writer_StorageImage( , ImageBuffer, R32, f );
	Writer_StorageImage( , Image1D, R32, f );
	Writer_StorageImage( , Image2D, R32, f );
	Writer_StorageImage( , Image3D, R32, f );
	Writer_StorageImage( , ImageCube, R32, f );
	Writer_StorageImage( , Image1DArray, R32, f );
	Writer_StorageImage( , Image2DArray, R32, f );
	Writer_StorageImage( , ImageCubeArray, R32, f );
	Writer_StorageImage( , Image2DMS, R32, f );
	Writer_StorageImage( , Image2DMSArray, R32, f );
	Writer_CombinedImage( , ImageBuffer, R32, f );
	Writer_CombinedImage( , Image1D, R32, f );
	Writer_CombinedImage( , Image2D, R32, f );
	Writer_CombinedImage( , Image3D, R32, f );
	Writer_CombinedImage( , ImageCube, R32, f );
	Writer_CombinedImage( , Image1DArray, R32, f );
	Writer_CombinedImage( , Image2DArray, R32, f );
	Writer_CombinedImage( , ImageCubeArray, R32, f );
	Writer_CombinedImage( , Image2DMS, R32, f );
	Writer_CombinedImage( , Image2DMSArray, R32, f );
	Writer_SampledImage( , ImageBuffer, R32, f );
	Writer_SampledImage( , Image1D, R32, f );
	Writer_SampledImage( , Image2D, R32, f );
	Writer_SampledImage( , Image3D, R32, f );
	Writer_SampledImage( , ImageCube, R32, f );
	Writer_SampledImage( , Image1DArray, R32, f );
	Writer_SampledImage( , Image2DArray, R32, f );
	Writer_SampledImage( , ImageCubeArray, R32, f );
	Writer_SampledImage( , Image2DMS, R32, f );
	Writer_SampledImage( , Image2DMSArray, R32, f );
	Writer_StorageImage( , ImageBuffer, R16, f );
	Writer_StorageImage( , Image1D, R16, f );
	Writer_StorageImage( , Image2D, R16, f );
	Writer_StorageImage( , Image3D, R16, f );
	Writer_StorageImage( , ImageCube, R16, f );
	Writer_StorageImage( , Image1DArray, R16, f );
	Writer_StorageImage( , Image2DArray, R16, f );
	Writer_StorageImage( , ImageCubeArray, R16, f );
	Writer_StorageImage( , Image2DMS, R16, f );
	Writer_StorageImage( , Image2DMSArray, R16, f );
	Writer_CombinedImage( , ImageBuffer, R16, f );
	Writer_CombinedImage( , Image1D, R16, f );
	Writer_CombinedImage( , Image2D, R16, f );
	Writer_CombinedImage( , Image3D, R16, f );
	Writer_CombinedImage( , ImageCube, R16, f );
	Writer_CombinedImage( , Image1DArray, R16, f );
	Writer_CombinedImage( , Image2DArray, R16, f );
	Writer_CombinedImage( , ImageCubeArray, R16, f );
	Writer_CombinedImage( , Image2DMS, R16, f );
	Writer_CombinedImage( , Image2DMSArray, R16, f );
	Writer_CombinedImage( , Image1DShadow, R32, f );
	Writer_CombinedImage( , Image2DShadow, R32, f );
	Writer_CombinedImage( , ImageCubeShadow, R32, f );
	Writer_CombinedImage( , Image1DArrayShadow, R32, f );
	Writer_CombinedImage( , Image2DArrayShadow, R32, f );
	Writer_CombinedImage( , ImageCubeArrayShadow, R32, f );
	Writer_CombinedImage( , Image1DShadow, R16, f );
	Writer_CombinedImage( , Image2DShadow, R16, f );
	Writer_CombinedImage( , ImageCubeShadow, R16, f );
	Writer_CombinedImage( , Image1DArrayShadow, R16, f );
	Writer_CombinedImage( , Image2DArrayShadow, R16, f );
	Writer_CombinedImage( , ImageCubeArrayShadow, R16, f );
	Writer_SampledImage( , ImageBuffer, R16, f );
	Writer_SampledImage( , Image1D, R16, f );
	Writer_SampledImage( , Image2D, R16, f );
	Writer_SampledImage( , Image3D, R16, f );
	Writer_SampledImage( , ImageCube, R16, f );
	Writer_SampledImage( , Image1DArray, R16, f );
	Writer_SampledImage( , Image2DArray, R16, f );
	Writer_SampledImage( , ImageCubeArray, R16, f );
	Writer_SampledImage( , Image2DMS, R16, f );
	Writer_SampledImage( , Image2DMSArray, R16, f );
	Writer_StorageImage( , ImageBuffer, R16Snorm, );
	Writer_StorageImage( , Image1D, R16Snorm, );
	Writer_StorageImage( , Image2D, R16Snorm, );
	Writer_StorageImage( , Image3D, R16Snorm, );
	Writer_StorageImage( , ImageCube, R16Snorm, );
	Writer_StorageImage( , Image1DArray, R16Snorm, );
	Writer_StorageImage( , Image2DArray, R16Snorm, );
	Writer_StorageImage( , ImageCubeArray, R16Snorm, );
	Writer_StorageImage( , Image2DMS, R16Snorm, );
	Writer_StorageImage( , Image2DMSArray, R16Snorm, );
	Writer_CombinedImage( , ImageBuffer, R16Snorm, );
	Writer_CombinedImage( , Image1D, R16Snorm, );
	Writer_CombinedImage( , Image2D, R16Snorm, );
	Writer_CombinedImage( , Image3D, R16Snorm, );
	Writer_CombinedImage( , ImageCube, R16Snorm, );
	Writer_CombinedImage( , Image1DArray, R16Snorm, );
	Writer_CombinedImage( , Image2DArray, R16Snorm, );
	Writer_CombinedImage( , ImageCubeArray, R16Snorm, );
	Writer_CombinedImage( , Image2DMS, R16Snorm, );
	Writer_CombinedImage( , Image2DMSArray, R16Snorm, );
	Writer_SampledImage( , ImageBuffer, R16Snorm, );
	Writer_SampledImage( , Image1D, R16Snorm, );
	Writer_SampledImage( , Image2D, R16Snorm, );
	Writer_SampledImage( , Image3D, R16Snorm, );
	Writer_SampledImage( , ImageCube, R16Snorm, );
	Writer_SampledImage( , Image1DArray, R16Snorm, );
	Writer_SampledImage( , Image2DArray, R16Snorm, );
	Writer_SampledImage( , ImageCubeArray, R16Snorm, );
	Writer_SampledImage( , Image2DMS, R16Snorm, );
	Writer_SampledImage( , Image2DMSArray, R16Snorm, );
	Writer_StorageImage( , ImageBuffer, R16Unorm, );
	Writer_StorageImage( , Image1D, R16Unorm, );
	Writer_StorageImage( , Image2D, R16Unorm, );
	Writer_StorageImage( , Image3D, R16Unorm, );
	Writer_StorageImage( , ImageCube, R16Unorm, );
	Writer_StorageImage( , Image1DArray, R16Unorm, );
	Writer_StorageImage( , Image2DArray, R16Unorm, );
	Writer_StorageImage( , ImageCubeArray, R16Unorm, );
	Writer_StorageImage( , Image2DMS, R16Unorm, );
	Writer_StorageImage( , Image2DMSArray, R16Unorm, );
	Writer_CombinedImage( , ImageBuffer, R16Unorm, );
	Writer_CombinedImage( , Image1D, R16Unorm, );
	Writer_CombinedImage( , Image2D, R16Unorm, );
	Writer_CombinedImage( , Image3D, R16Unorm, );
	Writer_CombinedImage( , ImageCube, R16Unorm, );
	Writer_CombinedImage( , Image1DArray, R16Unorm, );
	Writer_CombinedImage( , Image2DArray, R16Unorm, );
	Writer_CombinedImage( , ImageCubeArray, R16Unorm, );
	Writer_CombinedImage( , Image2DMS, R16Unorm, );
	Writer_CombinedImage( , Image2DMSArray, R16Unorm, );
	Writer_SampledImage( , ImageBuffer, R16Unorm, );
	Writer_SampledImage( , Image1D, R16Unorm, );
	Writer_SampledImage( , Image2D, R16Unorm, );
	Writer_SampledImage( , Image3D, R16Unorm, );
	Writer_SampledImage( , ImageCube, R16Unorm, );
	Writer_SampledImage( , Image1DArray, R16Unorm, );
	Writer_SampledImage( , Image2DArray, R16Unorm, );
	Writer_SampledImage( , ImageCubeArray, R16Unorm, );
	Writer_SampledImage( , Image2DMS, R16Unorm, );
	Writer_SampledImage( , Image2DMSArray, R16Unorm, );
	Writer_StorageImage( , ImageBuffer, R8Snorm, );
	Writer_StorageImage( , Image1D, R8Snorm, );
	Writer_StorageImage( , Image2D, R8Snorm, );
	Writer_StorageImage( , Image3D, R8Snorm, );
	Writer_StorageImage( , ImageCube, R8Snorm, );
	Writer_StorageImage( , Image1DArray, R8Snorm, );
	Writer_StorageImage( , Image2DArray, R8Snorm, );
	Writer_StorageImage( , ImageCubeArray, R8Snorm, );
	Writer_StorageImage( , Image2DMS, R8Snorm, );
	Writer_StorageImage( , Image2DMSArray, R8Snorm, );
	Writer_CombinedImage( , ImageBuffer, R8Snorm, );
	Writer_CombinedImage( , Image1D, R8Snorm, );
	Writer_CombinedImage( , Image2D, R8Snorm, );
	Writer_CombinedImage( , Image3D, R8Snorm, );
	Writer_CombinedImage( , ImageCube, R8Snorm, );
	Writer_CombinedImage( , Image1DArray, R8Snorm, );
	Writer_CombinedImage( , Image2DArray, R8Snorm, );
	Writer_CombinedImage( , ImageCubeArray, R8Snorm, );
	Writer_CombinedImage( , Image2DMS, R8Snorm, );
	Writer_CombinedImage( , Image2DMSArray, R8Snorm, );
	Writer_SampledImage( , ImageBuffer, R8Snorm, );
	Writer_SampledImage( , Image1D, R8Snorm, );
	Writer_SampledImage( , Image2D, R8Snorm, );
	Writer_SampledImage( , Image3D, R8Snorm, );
	Writer_SampledImage( , ImageCube, R8Snorm, );
	Writer_SampledImage( , Image1DArray, R8Snorm, );
	Writer_SampledImage( , Image2DArray, R8Snorm, );
	Writer_SampledImage( , ImageCubeArray, R8Snorm, );
	Writer_SampledImage( , Image2DMS, R8Snorm, );
	Writer_SampledImage( , Image2DMSArray, R8Snorm, );
	Writer_StorageImage( , ImageBuffer, R8Unorm, );
	Writer_StorageImage( , Image1D, R8Unorm, );
	Writer_StorageImage( , Image2D, R8Unorm, );
	Writer_StorageImage( , Image3D, R8Unorm, );
	Writer_StorageImage( , ImageCube, R8Unorm, );
	Writer_StorageImage( , Image1DArray, R8Unorm, );
	Writer_StorageImage( , Image2DArray, R8Unorm, );
	Writer_StorageImage( , ImageCubeArray, R8Unorm, );
	Writer_StorageImage( , Image2DMS, R8Unorm, );
	Writer_StorageImage( , Image2DMSArray, R8Unorm, );
	Writer_CombinedImage( , ImageBuffer, R8Unorm, );
	Writer_CombinedImage( , Image1D, R8Unorm, );
	Writer_CombinedImage( , Image2D, R8Unorm, );
	Writer_CombinedImage( , Image3D, R8Unorm, );
	Writer_CombinedImage( , ImageCube, R8Unorm, );
	Writer_CombinedImage( , Image1DArray, R8Unorm, );
	Writer_CombinedImage( , Image2DArray, R8Unorm, );
	Writer_CombinedImage( , ImageCubeArray, R8Unorm, );
	Writer_CombinedImage( , Image2DMS, R8Unorm, );
	Writer_CombinedImage( , Image2DMSArray, R8Unorm, );
	Writer_SampledImage( , ImageBuffer, R8Unorm, );
	Writer_SampledImage( , Image1D, R8Unorm, );
	Writer_SampledImage( , Image2D, R8Unorm, );
	Writer_SampledImage( , Image3D, R8Unorm, );
	Writer_SampledImage( , ImageCube, R8Unorm, );
	Writer_SampledImage( , Image1DArray, R8Unorm, );
	Writer_SampledImage( , Image2DArray, R8Unorm, );
	Writer_SampledImage( , ImageCubeArray, R8Unorm, );
	Writer_SampledImage( , Image2DMS, R8Unorm, );
	Writer_SampledImage( , Image2DMSArray, R8Unorm, );
	Writer_StorageImage( I, ImageBuffer, Rgba32, i );
	Writer_StorageImage( I, Image1D, Rgba32, i );
	Writer_StorageImage( I, Image2D, Rgba32, i );
	Writer_StorageImage( I, Image3D, Rgba32, i );
	Writer_StorageImage( I, ImageCube, Rgba32, i );
	Writer_StorageImage( I, Image1DArray, Rgba32, i );
	Writer_StorageImage( I, Image2DArray, Rgba32, i );
	Writer_StorageImage( I, ImageCubeArray, Rgba32, i );
	Writer_StorageImage( I, Image2DMS, Rgba32, i );
	Writer_StorageImage( I, Image2DMSArray, Rgba32, i );
	Writer_CombinedImage( I, ImageBuffer, Rgba32, i );
	Writer_CombinedImage( I, Image1D, Rgba32, i );
	Writer_CombinedImage( I, Image2D, Rgba32, i );
	Writer_CombinedImage( I, Image3D, Rgba32, i );
	Writer_CombinedImage( I, ImageCube, Rgba32, i );
	Writer_CombinedImage( I, Image1DArray, Rgba32, i );
	Writer_CombinedImage( I, Image2DArray, Rgba32, i );
	Writer_CombinedImage( I, ImageCubeArray, Rgba32, i );
	Writer_CombinedImage( I, Image2DMS, Rgba32, i );
	Writer_CombinedImage( I, Image2DMSArray, Rgba32, i );
	Writer_SampledImage( I, ImageBuffer, Rgba32, i );
	Writer_SampledImage( I, Image1D, Rgba32, i );
	Writer_SampledImage( I, Image2D, Rgba32, i );
	Writer_SampledImage( I, Image3D, Rgba32, i );
	Writer_SampledImage( I, ImageCube, Rgba32, i );
	Writer_SampledImage( I, Image1DArray, Rgba32, i );
	Writer_SampledImage( I, Image2DArray, Rgba32, i );
	Writer_SampledImage( I, ImageCubeArray, Rgba32, i );
	Writer_SampledImage( I, Image2DMS, Rgba32, i );
	Writer_SampledImage( I, Image2DMSArray, Rgba32, i );
	Writer_StorageImage( I, ImageBuffer, Rgba16, i );
	Writer_StorageImage( I, Image1D, Rgba16, i );
	Writer_StorageImage( I, Image2D, Rgba16, i );
	Writer_StorageImage( I, Image3D, Rgba16, i );
	Writer_StorageImage( I, ImageCube, Rgba16, i );
	Writer_StorageImage( I, Image1DArray, Rgba16, i );
	Writer_StorageImage( I, Image2DArray, Rgba16, i );
	Writer_StorageImage( I, ImageCubeArray, Rgba16, i );
	Writer_StorageImage( I, Image2DMS, Rgba16, i );
	Writer_StorageImage( I, Image2DMSArray, Rgba16, i );
	Writer_CombinedImage( I, ImageBuffer, Rgba16, i );
	Writer_CombinedImage( I, Image1D, Rgba16, i );
	Writer_CombinedImage( I, Image2D, Rgba16, i );
	Writer_CombinedImage( I, Image3D, Rgba16, i );
	Writer_CombinedImage( I, ImageCube, Rgba16, i );
	Writer_CombinedImage( I, Image1DArray, Rgba16, i );
	Writer_CombinedImage( I, Image2DArray, Rgba16, i );
	Writer_CombinedImage( I, ImageCubeArray, Rgba16, i );
	Writer_CombinedImage( I, Image2DMS, Rgba16, i );
	Writer_CombinedImage( I, Image2DMSArray, Rgba16, i );
	Writer_SampledImage( I, ImageBuffer, Rgba16, i );
	Writer_SampledImage( I, Image1D, Rgba16, i );
	Writer_SampledImage( I, Image2D, Rgba16, i );
	Writer_SampledImage( I, Image3D, Rgba16, i );
	Writer_SampledImage( I, ImageCube, Rgba16, i );
	Writer_SampledImage( I, Image1DArray, Rgba16, i );
	Writer_SampledImage( I, Image2DArray, Rgba16, i );
	Writer_SampledImage( I, ImageCubeArray, Rgba16, i );
	Writer_SampledImage( I, Image2DMS, Rgba16, i );
	Writer_SampledImage( I, Image2DMSArray, Rgba16, i );
	Writer_StorageImage( I, ImageBuffer, Rgba8, i );
	Writer_StorageImage( I, Image1D, Rgba8, i );
	Writer_StorageImage( I, Image2D, Rgba8, i );
	Writer_StorageImage( I, Image3D, Rgba8, i );
	Writer_StorageImage( I, ImageCube, Rgba8, i );
	Writer_StorageImage( I, Image1DArray, Rgba8, i );
	Writer_StorageImage( I, Image2DArray, Rgba8, i );
	Writer_StorageImage( I, ImageCubeArray, Rgba8, i );
	Writer_StorageImage( I, Image2DMS, Rgba8, i );
	Writer_StorageImage( I, Image2DMSArray, Rgba8, i );
	Writer_CombinedImage( I, ImageBuffer, Rgba8, i );
	Writer_CombinedImage( I, Image1D, Rgba8, i );
	Writer_CombinedImage( I, Image2D, Rgba8, i );
	Writer_CombinedImage( I, Image3D, Rgba8, i );
	Writer_CombinedImage( I, ImageCube, Rgba8, i );
	Writer_CombinedImage( I, Image1DArray, Rgba8, i );
	Writer_CombinedImage( I, Image2DArray, Rgba8, i );
	Writer_CombinedImage( I, ImageCubeArray, Rgba8, i );
	Writer_CombinedImage( I, Image2DMS, Rgba8, i );
	Writer_CombinedImage( I, Image2DMSArray, Rgba8, i );
	Writer_SampledImage( I, ImageBuffer, Rgba8, i );
	Writer_SampledImage( I, Image1D, Rgba8, i );
	Writer_SampledImage( I, Image2D, Rgba8, i );
	Writer_SampledImage( I, Image3D, Rgba8, i );
	Writer_SampledImage( I, ImageCube, Rgba8, i );
	Writer_SampledImage( I, Image1DArray, Rgba8, i );
	Writer_SampledImage( I, Image2DArray, Rgba8, i );
	Writer_SampledImage( I, ImageCubeArray, Rgba8, i );
	Writer_SampledImage( I, Image2DMS, Rgba8, i );
	Writer_SampledImage( I, Image2DMSArray, Rgba8, i );
	Writer_StorageImage( I, ImageBuffer, Rg32, i );
	Writer_StorageImage( I, Image1D, Rg32, i );
	Writer_StorageImage( I, Image2D, Rg32, i );
	Writer_StorageImage( I, Image3D, Rg32, i );
	Writer_StorageImage( I, ImageCube, Rg32, i );
	Writer_StorageImage( I, Image1DArray, Rg32, i );
	Writer_StorageImage( I, Image2DArray, Rg32, i );
	Writer_StorageImage( I, ImageCubeArray, Rg32, i );
	Writer_StorageImage( I, Image2DMS, Rg32, i );
	Writer_StorageImage( I, Image2DMSArray, Rg32, i );
	Writer_CombinedImage( I, ImageBuffer, Rg32, i );
	Writer_CombinedImage( I, Image1D, Rg32, i );
	Writer_CombinedImage( I, Image2D, Rg32, i );
	Writer_CombinedImage( I, Image3D, Rg32, i );
	Writer_CombinedImage( I, ImageCube, Rg32, i );
	Writer_CombinedImage( I, Image1DArray, Rg32, i );
	Writer_CombinedImage( I, Image2DArray, Rg32, i );
	Writer_CombinedImage( I, ImageCubeArray, Rg32, i );
	Writer_CombinedImage( I, Image2DMS, Rg32, i );
	Writer_CombinedImage( I, Image2DMSArray, Rg32, i );
	Writer_SampledImage( I, ImageBuffer, Rg32, i );
	Writer_SampledImage( I, Image1D, Rg32, i );
	Writer_SampledImage( I, Image2D, Rg32, i );
	Writer_SampledImage( I, Image3D, Rg32, i );
	Writer_SampledImage( I, ImageCube, Rg32, i );
	Writer_SampledImage( I, Image1DArray, Rg32, i );
	Writer_SampledImage( I, Image2DArray, Rg32, i );
	Writer_SampledImage( I, ImageCubeArray, Rg32, i );
	Writer_SampledImage( I, Image2DMS, Rg32, i );
	Writer_SampledImage( I, Image2DMSArray, Rg32, i );
	Writer_StorageImage( I, ImageBuffer, Rg16, i );
	Writer_StorageImage( I, Image1D, Rg16, i );
	Writer_StorageImage( I, Image2D, Rg16, i );
	Writer_StorageImage( I, Image3D, Rg16, i );
	Writer_StorageImage( I, ImageCube, Rg16, i );
	Writer_StorageImage( I, Image1DArray, Rg16, i );
	Writer_StorageImage( I, Image2DArray, Rg16, i );
	Writer_StorageImage( I, ImageCubeArray, Rg16, i );
	Writer_StorageImage( I, Image2DMS, Rg16, i );
	Writer_StorageImage( I, Image2DMSArray, Rg16, i );
	Writer_CombinedImage( I, ImageBuffer, Rg16, i );
	Writer_CombinedImage( I, Image1D, Rg16, i );
	Writer_CombinedImage( I, Image2D, Rg16, i );
	Writer_CombinedImage( I, Image3D, Rg16, i );
	Writer_CombinedImage( I, ImageCube, Rg16, i );
	Writer_CombinedImage( I, Image1DArray, Rg16, i );
	Writer_CombinedImage( I, Image2DArray, Rg16, i );
	Writer_CombinedImage( I, ImageCubeArray, Rg16, i );
	Writer_CombinedImage( I, Image2DMS, Rg16, i );
	Writer_CombinedImage( I, Image2DMSArray, Rg16, i );
	Writer_SampledImage( I, ImageBuffer, Rg16, i );
	Writer_SampledImage( I, Image1D, Rg16, i );
	Writer_SampledImage( I, Image2D, Rg16, i );
	Writer_SampledImage( I, Image3D, Rg16, i );
	Writer_SampledImage( I, ImageCube, Rg16, i );
	Writer_SampledImage( I, Image1DArray, Rg16, i );
	Writer_SampledImage( I, Image2DArray, Rg16, i );
	Writer_SampledImage( I, ImageCubeArray, Rg16, i );
	Writer_SampledImage( I, Image2DMS, Rg16, i );
	Writer_SampledImage( I, Image2DMSArray, Rg16, i );
	Writer_StorageImage( I, ImageBuffer, Rg8, i );
	Writer_StorageImage( I, Image1D, Rg8, i );
	Writer_StorageImage( I, Image2D, Rg8, i );
	Writer_StorageImage( I, Image3D, Rg8, i );
	Writer_StorageImage( I, ImageCube, Rg8, i );
	Writer_StorageImage( I, Image1DArray, Rg8, i );
	Writer_StorageImage( I, Image2DArray, Rg8, i );
	Writer_StorageImage( I, ImageCubeArray, Rg8, i );
	Writer_StorageImage( I, Image2DMS, Rg8, i );
	Writer_StorageImage( I, Image2DMSArray, Rg8, i );
	Writer_CombinedImage( I, ImageBuffer, Rg8, i );
	Writer_CombinedImage( I, Image1D, Rg8, i );
	Writer_CombinedImage( I, Image2D, Rg8, i );
	Writer_CombinedImage( I, Image3D, Rg8, i );
	Writer_CombinedImage( I, ImageCube, Rg8, i );
	Writer_CombinedImage( I, Image1DArray, Rg8, i );
	Writer_CombinedImage( I, Image2DArray, Rg8, i );
	Writer_CombinedImage( I, ImageCubeArray, Rg8, i );
	Writer_CombinedImage( I, Image2DMS, Rg8, i );
	Writer_CombinedImage( I, Image2DMSArray, Rg8, i );
	Writer_SampledImage( I, ImageBuffer, Rg8, i );
	Writer_SampledImage( I, Image1D, Rg8, i );
	Writer_SampledImage( I, Image2D, Rg8, i );
	Writer_SampledImage( I, Image3D, Rg8, i );
	Writer_SampledImage( I, ImageCube, Rg8, i );
	Writer_SampledImage( I, Image1DArray, Rg8, i );
	Writer_SampledImage( I, Image2DArray, Rg8, i );
	Writer_SampledImage( I, ImageCubeArray, Rg8, i );
	Writer_SampledImage( I, Image2DMS, Rg8, i );
	Writer_SampledImage( I, Image2DMSArray, Rg8, i );
	Writer_StorageImage( I, ImageBuffer, R32, i );
	Writer_StorageImage( I, Image1D, R32, i );
	Writer_StorageImage( I, Image2D, R32, i );
	Writer_StorageImage( I, Image3D, R32, i );
	Writer_StorageImage( I, ImageCube, R32, i );
	Writer_StorageImage( I, Image1DArray, R32, i );
	Writer_StorageImage( I, Image2DArray, R32, i );
	Writer_StorageImage( I, ImageCubeArray, R32, i );
	Writer_StorageImage( I, Image2DMS, R32, i );
	Writer_StorageImage( I, Image2DMSArray, R32, i );
	Writer_CombinedImage( I, ImageBuffer, R32, i );
	Writer_CombinedImage( I, Image1D, R32, i );
	Writer_CombinedImage( I, Image2D, R32, i );
	Writer_CombinedImage( I, Image3D, R32, i );
	Writer_CombinedImage( I, ImageCube, R32, i );
	Writer_CombinedImage( I, Image1DArray, R32, i );
	Writer_CombinedImage( I, Image2DArray, R32, i );
	Writer_CombinedImage( I, ImageCubeArray, R32, i );
	Writer_CombinedImage( I, Image2DMS, R32, i );
	Writer_CombinedImage( I, Image2DMSArray, R32, i );
	Writer_SampledImage( I, ImageBuffer, R32, i );
	Writer_SampledImage( I, Image1D, R32, i );
	Writer_SampledImage( I, Image2D, R32, i );
	Writer_SampledImage( I, Image3D, R32, i );
	Writer_SampledImage( I, ImageCube, R32, i );
	Writer_SampledImage( I, Image1DArray, R32, i );
	Writer_SampledImage( I, Image2DArray, R32, i );
	Writer_SampledImage( I, ImageCubeArray, R32, i );
	Writer_SampledImage( I, Image2DMS, R32, i );
	Writer_SampledImage( I, Image2DMSArray, R32, i );
	Writer_StorageImage( I, ImageBuffer, R16, i );
	Writer_StorageImage( I, Image1D, R16, i );
	Writer_StorageImage( I, Image2D, R16, i );
	Writer_StorageImage( I, Image3D, R16, i );
	Writer_StorageImage( I, ImageCube, R16, i );
	Writer_StorageImage( I, Image1DArray, R16, i );
	Writer_StorageImage( I, Image2DArray, R16, i );
	Writer_StorageImage( I, ImageCubeArray, R16, i );
	Writer_StorageImage( I, Image2DMS, R16, i );
	Writer_StorageImage( I, Image2DMSArray, R16, i );
	Writer_CombinedImage( I, ImageBuffer, R16, i );
	Writer_CombinedImage( I, Image1D, R16, i );
	Writer_CombinedImage( I, Image2D, R16, i );
	Writer_CombinedImage( I, Image3D, R16, i );
	Writer_CombinedImage( I, ImageCube, R16, i );
	Writer_CombinedImage( I, Image1DArray, R16, i );
	Writer_CombinedImage( I, Image2DArray, R16, i );
	Writer_CombinedImage( I, ImageCubeArray, R16, i );
	Writer_CombinedImage( I, Image2DMS, R16, i );
	Writer_CombinedImage( I, Image2DMSArray, R16, i );
	Writer_SampledImage( I, ImageBuffer, R16, i );
	Writer_SampledImage( I, Image1D, R16, i );
	Writer_SampledImage( I, Image2D, R16, i );
	Writer_SampledImage( I, Image3D, R16, i );
	Writer_SampledImage( I, ImageCube, R16, i );
	Writer_SampledImage( I, Image1DArray, R16, i );
	Writer_SampledImage( I, Image2DArray, R16, i );
	Writer_SampledImage( I, ImageCubeArray, R16, i );
	Writer_SampledImage( I, Image2DMS, R16, i );
	Writer_SampledImage( I, Image2DMSArray, R16, i );
	Writer_StorageImage( I, ImageBuffer, R8, i );
	Writer_StorageImage( I, Image1D, R8, i );
	Writer_StorageImage( I, Image2D, R8, i );
	Writer_StorageImage( I, Image3D, R8, i );
	Writer_StorageImage( I, ImageCube, R8, i );
	Writer_StorageImage( I, Image1DArray, R8, i );
	Writer_StorageImage( I, Image2DArray, R8, i );
	Writer_StorageImage( I, ImageCubeArray, R8, i );
	Writer_StorageImage( I, Image2DMS, R8, i );
	Writer_StorageImage( I, Image2DMSArray, R8, i );
	Writer_CombinedImage( I, ImageBuffer, R8, i );
	Writer_CombinedImage( I, Image1D, R8, i );
	Writer_CombinedImage( I, Image2D, R8, i );
	Writer_CombinedImage( I, Image3D, R8, i );
	Writer_CombinedImage( I, ImageCube, R8, i );
	Writer_CombinedImage( I, Image1DArray, R8, i );
	Writer_CombinedImage( I, Image2DArray, R8, i );
	Writer_CombinedImage( I, ImageCubeArray, R8, i );
	Writer_CombinedImage( I, Image2DMS, R8, i );
	Writer_CombinedImage( I, Image2DMSArray, R8, i );
	Writer_SampledImage( I, ImageBuffer, R8, i );
	Writer_SampledImage( I, Image1D, R8, i );
	Writer_SampledImage( I, Image2D, R8, i );
	Writer_SampledImage( I, Image3D, R8, i );
	Writer_SampledImage( I, ImageCube, R8, i );
	Writer_SampledImage( I, Image1DArray, R8, i );
	Writer_SampledImage( I, Image2DArray, R8, i );
	Writer_SampledImage( I, ImageCubeArray, R8, i );
	Writer_SampledImage( I, Image2DMS, R8, i );
	Writer_SampledImage( I, Image2DMSArray, R8, i );
	Writer_StorageImage( U, ImageBuffer, Rgba32, u );
	Writer_StorageImage( U, Image1D, Rgba32, u );
	Writer_StorageImage( U, Image2D, Rgba32, u );
	Writer_StorageImage( U, Image3D, Rgba32, u );
	Writer_StorageImage( U, ImageCube, Rgba32, u );
	Writer_StorageImage( U, Image1DArray, Rgba32, u );
	Writer_StorageImage( U, Image2DArray, Rgba32, u );
	Writer_StorageImage( U, ImageCubeArray, Rgba32, u );
	Writer_StorageImage( U, Image2DMS, Rgba32, u );
	Writer_StorageImage( U, Image2DMSArray, Rgba32, u );
	Writer_CombinedImage( U, ImageBuffer, Rgba32, u );
	Writer_CombinedImage( U, Image1D, Rgba32, u );
	Writer_CombinedImage( U, Image2D, Rgba32, u );
	Writer_CombinedImage( U, Image3D, Rgba32, u );
	Writer_CombinedImage( U, ImageCube, Rgba32, u );
	Writer_CombinedImage( U, Image1DArray, Rgba32, u );
	Writer_CombinedImage( U, Image2DArray, Rgba32, u );
	Writer_CombinedImage( U, ImageCubeArray, Rgba32, u );
	Writer_CombinedImage( U, Image2DMS, Rgba32, u );
	Writer_CombinedImage( U, Image2DMSArray, Rgba32, u );
	Writer_SampledImage( U, ImageBuffer, Rgba32, u );
	Writer_SampledImage( U, Image1D, Rgba32, u );
	Writer_SampledImage( U, Image2D, Rgba32, u );
	Writer_SampledImage( U, Image3D, Rgba32, u );
	Writer_SampledImage( U, ImageCube, Rgba32, u );
	Writer_SampledImage( U, Image1DArray, Rgba32, u );
	Writer_SampledImage( U, Image2DArray, Rgba32, u );
	Writer_SampledImage( U, ImageCubeArray, Rgba32, u );
	Writer_SampledImage( U, Image2DMS, Rgba32, u );
	Writer_SampledImage( U, Image2DMSArray, Rgba32, u );
	Writer_StorageImage( U, ImageBuffer, Rgba16, u );
	Writer_StorageImage( U, Image1D, Rgba16, u );
	Writer_StorageImage( U, Image2D, Rgba16, u );
	Writer_StorageImage( U, Image3D, Rgba16, u );
	Writer_StorageImage( U, ImageCube, Rgba16, u );
	Writer_StorageImage( U, Image1DArray, Rgba16, u );
	Writer_StorageImage( U, Image2DArray, Rgba16, u );
	Writer_StorageImage( U, ImageCubeArray, Rgba16, u );
	Writer_StorageImage( U, Image2DMS, Rgba16, u );
	Writer_StorageImage( U, Image2DMSArray, Rgba16, u );
	Writer_CombinedImage( U, ImageBuffer, Rgba16, u );
	Writer_CombinedImage( U, Image1D, Rgba16, u );
	Writer_CombinedImage( U, Image2D, Rgba16, u );
	Writer_CombinedImage( U, Image3D, Rgba16, u );
	Writer_CombinedImage( U, ImageCube, Rgba16, u );
	Writer_CombinedImage( U, Image1DArray, Rgba16, u );
	Writer_CombinedImage( U, Image2DArray, Rgba16, u );
	Writer_CombinedImage( U, ImageCubeArray, Rgba16, u );
	Writer_CombinedImage( U, Image2DMS, Rgba16, u );
	Writer_CombinedImage( U, Image2DMSArray, Rgba16, u );
	Writer_SampledImage( U, ImageBuffer, Rgba16, u );
	Writer_SampledImage( U, Image1D, Rgba16, u );
	Writer_SampledImage( U, Image2D, Rgba16, u );
	Writer_SampledImage( U, Image3D, Rgba16, u );
	Writer_SampledImage( U, ImageCube, Rgba16, u );
	Writer_SampledImage( U, Image1DArray, Rgba16, u );
	Writer_SampledImage( U, Image2DArray, Rgba16, u );
	Writer_SampledImage( U, ImageCubeArray, Rgba16, u );
	Writer_SampledImage( U, Image2DMS, Rgba16, u );
	Writer_SampledImage( U, Image2DMSArray, Rgba16, u );
	Writer_StorageImage( U, ImageBuffer, Rgba8, u );
	Writer_StorageImage( U, Image1D, Rgba8, u );
	Writer_StorageImage( U, Image2D, Rgba8, u );
	Writer_StorageImage( U, Image3D, Rgba8, u );
	Writer_StorageImage( U, ImageCube, Rgba8, u );
	Writer_StorageImage( U, Image1DArray, Rgba8, u );
	Writer_StorageImage( U, Image2DArray, Rgba8, u );
	Writer_StorageImage( U, ImageCubeArray, Rgba8, u );
	Writer_StorageImage( U, Image2DMS, Rgba8, u );
	Writer_StorageImage( U, Image2DMSArray, Rgba8, u );
	Writer_CombinedImage( U, ImageBuffer, Rgba8, u );
	Writer_CombinedImage( U, Image1D, Rgba8, u );
	Writer_CombinedImage( U, Image2D, Rgba8, u );
	Writer_CombinedImage( U, Image3D, Rgba8, u );
	Writer_CombinedImage( U, ImageCube, Rgba8, u );
	Writer_CombinedImage( U, Image1DArray, Rgba8, u );
	Writer_CombinedImage( U, Image2DArray, Rgba8, u );
	Writer_CombinedImage( U, ImageCubeArray, Rgba8, u );
	Writer_CombinedImage( U, Image2DMS, Rgba8, u );
	Writer_CombinedImage( U, Image2DMSArray, Rgba8, u );
	Writer_SampledImage( U, ImageBuffer, Rgba8, u );
	Writer_SampledImage( U, Image1D, Rgba8, u );
	Writer_SampledImage( U, Image2D, Rgba8, u );
	Writer_SampledImage( U, Image3D, Rgba8, u );
	Writer_SampledImage( U, ImageCube, Rgba8, u );
	Writer_SampledImage( U, Image1DArray, Rgba8, u );
	Writer_SampledImage( U, Image2DArray, Rgba8, u );
	Writer_SampledImage( U, ImageCubeArray, Rgba8, u );
	Writer_SampledImage( U, Image2DMS, Rgba8, u );
	Writer_SampledImage( U, Image2DMSArray, Rgba8, u );
	Writer_StorageImage( U, ImageBuffer, Rgb10A2, u );
	Writer_StorageImage( U, Image1D, Rgb10A2, u );
	Writer_StorageImage( U, Image2D, Rgb10A2, u );
	Writer_StorageImage( U, Image3D, Rgb10A2, u );
	Writer_StorageImage( U, ImageCube, Rgb10A2, u );
	Writer_StorageImage( U, Image1DArray, Rgb10A2, u );
	Writer_StorageImage( U, Image2DArray, Rgb10A2, u );
	Writer_StorageImage( U, ImageCubeArray, Rgb10A2, u );
	Writer_StorageImage( U, Image2DMS, Rgb10A2, u );
	Writer_StorageImage( U, Image2DMSArray, Rgb10A2, u );
	Writer_CombinedImage( U, ImageBuffer, Rgb10A2, u );
	Writer_CombinedImage( U, Image1D, Rgb10A2, u );
	Writer_CombinedImage( U, Image2D, Rgb10A2, u );
	Writer_CombinedImage( U, Image3D, Rgb10A2, u );
	Writer_CombinedImage( U, ImageCube, Rgb10A2, u );
	Writer_CombinedImage( U, Image1DArray, Rgb10A2, u );
	Writer_CombinedImage( U, Image2DArray, Rgb10A2, u );
	Writer_CombinedImage( U, ImageCubeArray, Rgb10A2, u );
	Writer_CombinedImage( U, Image2DMS, Rgb10A2, u );
	Writer_CombinedImage( U, Image2DMSArray, Rgb10A2, u );
	Writer_SampledImage( U, ImageBuffer, Rgb10A2, u );
	Writer_SampledImage( U, Image1D, Rgb10A2, u );
	Writer_SampledImage( U, Image2D, Rgb10A2, u );
	Writer_SampledImage( U, Image3D, Rgb10A2, u );
	Writer_SampledImage( U, ImageCube, Rgb10A2, u );
	Writer_SampledImage( U, Image1DArray, Rgb10A2, u );
	Writer_SampledImage( U, Image2DArray, Rgb10A2, u );
	Writer_SampledImage( U, ImageCubeArray, Rgb10A2, u );
	Writer_SampledImage( U, Image2DMS, Rgb10A2, u );
	Writer_SampledImage( U, Image2DMSArray, Rgb10A2, u );
	Writer_StorageImage( U, ImageBuffer, Rg32, u );
	Writer_StorageImage( U, Image1D, Rg32, u );
	Writer_StorageImage( U, Image2D, Rg32, u );
	Writer_StorageImage( U, Image3D, Rg32, u );
	Writer_StorageImage( U, ImageCube, Rg32, u );
	Writer_StorageImage( U, Image1DArray, Rg32, u );
	Writer_StorageImage( U, Image2DArray, Rg32, u );
	Writer_StorageImage( U, ImageCubeArray, Rg32, u );
	Writer_StorageImage( U, Image2DMS, Rg32, u );
	Writer_StorageImage( U, Image2DMSArray, Rg32, u );
	Writer_CombinedImage( U, ImageBuffer, Rg32, u );
	Writer_CombinedImage( U, Image1D, Rg32, u );
	Writer_CombinedImage( U, Image2D, Rg32, u );
	Writer_CombinedImage( U, Image3D, Rg32, u );
	Writer_CombinedImage( U, ImageCube, Rg32, u );
	Writer_CombinedImage( U, Image1DArray, Rg32, u );
	Writer_CombinedImage( U, Image2DArray, Rg32, u );
	Writer_CombinedImage( U, ImageCubeArray, Rg32, u );
	Writer_CombinedImage( U, Image2DMS, Rg32, u );
	Writer_CombinedImage( U, Image2DMSArray, Rg32, u );
	Writer_SampledImage( U, ImageBuffer, Rg32, u );
	Writer_SampledImage( U, Image1D, Rg32, u );
	Writer_SampledImage( U, Image2D, Rg32, u );
	Writer_SampledImage( U, Image3D, Rg32, u );
	Writer_SampledImage( U, ImageCube, Rg32, u );
	Writer_SampledImage( U, Image1DArray, Rg32, u );
	Writer_SampledImage( U, Image2DArray, Rg32, u );
	Writer_SampledImage( U, ImageCubeArray, Rg32, u );
	Writer_SampledImage( U, Image2DMS, Rg32, u );
	Writer_SampledImage( U, Image2DMSArray, Rg32, u );
	Writer_StorageImage( U, ImageBuffer, Rg16, u );
	Writer_StorageImage( U, Image1D, Rg16, u );
	Writer_StorageImage( U, Image2D, Rg16, u );
	Writer_StorageImage( U, Image3D, Rg16, u );
	Writer_StorageImage( U, ImageCube, Rg16, u );
	Writer_StorageImage( U, Image1DArray, Rg16, u );
	Writer_StorageImage( U, Image2DArray, Rg16, u );
	Writer_StorageImage( U, ImageCubeArray, Rg16, u );
	Writer_StorageImage( U, Image2DMS, Rg16, u );
	Writer_StorageImage( U, Image2DMSArray, Rg16, u );
	Writer_CombinedImage( U, ImageBuffer, Rg16, u );
	Writer_CombinedImage( U, Image1D, Rg16, u );
	Writer_CombinedImage( U, Image2D, Rg16, u );
	Writer_CombinedImage( U, Image3D, Rg16, u );
	Writer_CombinedImage( U, ImageCube, Rg16, u );
	Writer_CombinedImage( U, Image1DArray, Rg16, u );
	Writer_CombinedImage( U, Image2DArray, Rg16, u );
	Writer_CombinedImage( U, ImageCubeArray, Rg16, u );
	Writer_CombinedImage( U, Image2DMS, Rg16, u );
	Writer_CombinedImage( U, Image2DMSArray, Rg16, u );
	Writer_SampledImage( U, ImageBuffer, Rg16, u );
	Writer_SampledImage( U, Image1D, Rg16, u );
	Writer_SampledImage( U, Image2D, Rg16, u );
	Writer_SampledImage( U, Image3D, Rg16, u );
	Writer_SampledImage( U, ImageCube, Rg16, u );
	Writer_SampledImage( U, Image1DArray, Rg16, u );
	Writer_SampledImage( U, Image2DArray, Rg16, u );
	Writer_SampledImage( U, ImageCubeArray, Rg16, u );
	Writer_SampledImage( U, Image2DMS, Rg16, u );
	Writer_SampledImage( U, Image2DMSArray, Rg16, u );
	Writer_StorageImage( U, ImageBuffer, Rg8, u );
	Writer_StorageImage( U, Image1D, Rg8, u );
	Writer_StorageImage( U, Image2D, Rg8, u );
	Writer_StorageImage( U, Image3D, Rg8, u );
	Writer_StorageImage( U, ImageCube, Rg8, u );
	Writer_StorageImage( U, Image1DArray, Rg8, u );
	Writer_StorageImage( U, Image2DArray, Rg8, u );
	Writer_StorageImage( U, ImageCubeArray, Rg8, u );
	Writer_StorageImage( U, Image2DMS, Rg8, u );
	Writer_StorageImage( U, Image2DMSArray, Rg8, u );
	Writer_CombinedImage( U, ImageBuffer, Rg8, u );
	Writer_CombinedImage( U, Image1D, Rg8, u );
	Writer_CombinedImage( U, Image2D, Rg8, u );
	Writer_CombinedImage( U, Image3D, Rg8, u );
	Writer_CombinedImage( U, ImageCube, Rg8, u );
	Writer_CombinedImage( U, Image1DArray, Rg8, u );
	Writer_CombinedImage( U, Image2DArray, Rg8, u );
	Writer_CombinedImage( U, ImageCubeArray, Rg8, u );
	Writer_CombinedImage( U, Image2DMS, Rg8, u );
	Writer_CombinedImage( U, Image2DMSArray, Rg8, u );
	Writer_SampledImage( U, ImageBuffer, Rg8, u );
	Writer_SampledImage( U, Image1D, Rg8, u );
	Writer_SampledImage( U, Image2D, Rg8, u );
	Writer_SampledImage( U, Image3D, Rg8, u );
	Writer_SampledImage( U, ImageCube, Rg8, u );
	Writer_SampledImage( U, Image1DArray, Rg8, u );
	Writer_SampledImage( U, Image2DArray, Rg8, u );
	Writer_SampledImage( U, ImageCubeArray, Rg8, u );
	Writer_SampledImage( U, Image2DMS, Rg8, u );
	Writer_SampledImage( U, Image2DMSArray, Rg8, u );
	Writer_StorageImage( U, ImageBuffer, R32, u );
	Writer_StorageImage( U, Image1D, R32, u );
	Writer_StorageImage( U, Image2D, R32, u );
	Writer_StorageImage( U, Image3D, R32, u );
	Writer_StorageImage( U, ImageCube, R32, u );
	Writer_StorageImage( U, Image1DArray, R32, u );
	Writer_StorageImage( U, Image2DArray, R32, u );
	Writer_StorageImage( U, ImageCubeArray, R32, u );
	Writer_StorageImage( U, Image2DMS, R32, u );
	Writer_StorageImage( U, Image2DMSArray, R32, u );
	Writer_CombinedImage( U, ImageBuffer, R32, u );
	Writer_CombinedImage( U, Image1D, R32, u );
	Writer_CombinedImage( U, Image2D, R32, u );
	Writer_CombinedImage( U, Image3D, R32, u );
	Writer_CombinedImage( U, ImageCube, R32, u );
	Writer_CombinedImage( U, Image1DArray, R32, u );
	Writer_CombinedImage( U, Image2DArray, R32, u );
	Writer_CombinedImage( U, ImageCubeArray, R32, u );
	Writer_CombinedImage( U, Image2DMS, R32, u );
	Writer_CombinedImage( U, Image2DMSArray, R32, u );
	Writer_SampledImage( U, ImageBuffer, R32, u );
	Writer_SampledImage( U, Image1D, R32, u );
	Writer_SampledImage( U, Image2D, R32, u );
	Writer_SampledImage( U, Image3D, R32, u );
	Writer_SampledImage( U, ImageCube, R32, u );
	Writer_SampledImage( U, Image1DArray, R32, u );
	Writer_SampledImage( U, Image2DArray, R32, u );
	Writer_SampledImage( U, ImageCubeArray, R32, u );
	Writer_SampledImage( U, Image2DMS, R32, u );
	Writer_SampledImage( U, Image2DMSArray, R32, u );
	Writer_StorageImage( U, ImageBuffer, R16, u );
	Writer_StorageImage( U, Image1D, R16, u );
	Writer_StorageImage( U, Image2D, R16, u );
	Writer_StorageImage( U, Image3D, R16, u );
	Writer_StorageImage( U, ImageCube, R16, u );
	Writer_StorageImage( U, Image1DArray, R16, u );
	Writer_StorageImage( U, Image2DArray, R16, u );
	Writer_StorageImage( U, ImageCubeArray, R16, u );
	Writer_StorageImage( U, Image2DMS, R16, u );
	Writer_StorageImage( U, Image2DMSArray, R16, u );
	Writer_CombinedImage( U, ImageBuffer, R16, u );
	Writer_CombinedImage( U, Image1D, R16, u );
	Writer_CombinedImage( U, Image2D, R16, u );
	Writer_CombinedImage( U, Image3D, R16, u );
	Writer_CombinedImage( U, ImageCube, R16, u );
	Writer_CombinedImage( U, Image1DArray, R16, u );
	Writer_CombinedImage( U, Image2DArray, R16, u );
	Writer_CombinedImage( U, ImageCubeArray, R16, u );
	Writer_CombinedImage( U, Image2DMS, R16, u );
	Writer_CombinedImage( U, Image2DMSArray, R16, u );
	Writer_SampledImage( U, ImageBuffer, R16, u );
	Writer_SampledImage( U, Image1D, R16, u );
	Writer_SampledImage( U, Image2D, R16, u );
	Writer_SampledImage( U, Image3D, R16, u );
	Writer_SampledImage( U, ImageCube, R16, u );
	Writer_SampledImage( U, Image1DArray, R16, u );
	Writer_SampledImage( U, Image2DArray, R16, u );
	Writer_SampledImage( U, ImageCubeArray, R16, u );
	Writer_SampledImage( U, Image2DMS, R16, u );
	Writer_SampledImage( U, Image2DMSArray, R16, u );
	Writer_StorageImage( U, ImageBuffer, R8, u );
	Writer_StorageImage( U, Image1D, R8, u );
	Writer_StorageImage( U, Image2D, R8, u );
	Writer_StorageImage( U, Image3D, R8, u );
	Writer_StorageImage( U, ImageCube, R8, u );
	Writer_StorageImage( U, Image1DArray, R8, u );
	Writer_StorageImage( U, Image2DArray, R8, u );
	Writer_StorageImage( U, ImageCubeArray, R8, u );
	Writer_StorageImage( U, Image2DMS, R8, u );
	Writer_StorageImage( U, Image2DMSArray, R8, u );
	Writer_CombinedImage( U, ImageBuffer, R8, u );
	Writer_CombinedImage( U, Image1D, R8, u );
	Writer_CombinedImage( U, Image2D, R8, u );
	Writer_CombinedImage( U, Image3D, R8, u );
	Writer_CombinedImage( U, ImageCube, R8, u );
	Writer_CombinedImage( U, Image1DArray, R8, u );
	Writer_CombinedImage( U, Image2DArray, R8, u );
	Writer_CombinedImage( U, ImageCubeArray, R8, u );
	Writer_CombinedImage( U, Image2DMS, R8, u );
	Writer_CombinedImage( U, Image2DMSArray, R8, u );
	Writer_SampledImage( U, ImageBuffer, R8, u );
	Writer_SampledImage( U, Image1D, R8, u );
	Writer_SampledImage( U, Image2D, R8, u );
	Writer_SampledImage( U, Image3D, R8, u );
	Writer_SampledImage( U, ImageCube, R8, u );
	Writer_SampledImage( U, Image1DArray, R8, u );
	Writer_SampledImage( U, Image2DArray, R8, u );
	Writer_SampledImage( U, ImageCubeArray, R8, u );
	Writer_SampledImage( U, Image2DMS, R8, u );
	Writer_SampledImage( U, Image2DMSArray, R8, u );

#	undef Writer_SampledImage
#	undef Writer_CombinedImage
#	undef Writer_StorageImage
#	undef Writer_SampledImageEx
#	undef Writer_CombinedImageEx
#	undef Writer_UniformImageEx
#	undef Writer_StorageImageEx
	/**@}*/
#pragma endregion
#pragma region Traits
	/**
	*\name
	*	Traits.
	*/
	/**@{*/
	/**
	*\brief
	*	Traits of a C++ or ShaderWriter type.
	*\remarks
	*	Specialisations define TypeEnum, HasArithmeticOperators, Size, ComponentCount, CppType, OperandType, LargestType and ComponentType.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	struct TypeTraits;

	/**
	*\brief
	*	The C++ type matching TypeT.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	using CppTypeT = typename TypeTraits< TypeT >::CppType;

	/**
	*\brief
	*	The ShaderWriter type used as operand, for TypeT.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	using OperandTypeT = typename TypeTraits< TypeT >::OperandType;

	/**
	*\brief
	*	The largest ShaderWriter type of TypeT's family (e.g. Int64 for signed integers).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	using LargestT = typename TypeTraits< TypeT >::LargestType;

	/**
	*\brief
	*	The ast::type::Kind matching TypeT.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	static ast::type::Kind constexpr typeEnumV = TypeTraits< TypeT >::TypeEnum;

	/**
	*\brief
	*	The component type of TypeT (e.g. Float for Vec3).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	using ComponentTypeT = typename TypeTraits< TypeT >::ComponentType;

	/**
	*\brief
	*	Retrieves the actual value type, removing InParam, OutParam, InOutParam and ReturnWrapperT wrappers.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	struct RealTypeGetter;

	/**
	*\brief
	*	The actual value type of TypeT (see RealTypeGetter).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	using RealTypeT = typename RealTypeGetter< TypeT >::Type;

	/**
	*\brief
	*	Tells if LhsT and RhsT are the same type.
	*\tparam LhsT
	*	The first type.
	*\tparam RhsT
	*	The second type.
	*/
	template< typename LhsT, typename RhsT >
	static bool constexpr isSameV = std::is_same_v< LhsT, RhsT >;

	/**
	*\brief
	*	Tells if LhsT is a base of RhsT.
	*\tparam LhsT
	*	The base type.
	*\tparam RhsT
	*	The derived type.
	*/
	template< typename LhsT, typename RhsT >
	static bool constexpr isBaseOfV = std::is_base_of_v< LhsT, RhsT >;

	/**
	*\brief
	*	Tells if LhsT and RhsT have the same size (see TypeTraits).
	*\tparam LhsT
	*	The first type.
	*\tparam RhsT
	*	The second type.
	*/
	template< typename LhsT, typename RhsT >
	static bool constexpr isSameSizeV = ( TypeTraits< LhsT >::Size == TypeTraits< RhsT >::Size );

	/**
	*\brief
	*	Tells if LhsT and RhsT have the same components count.
	*\tparam LhsT
	*	The first type.
	*\tparam RhsT
	*	The second type.
	*/
	template< typename LhsT, typename RhsT >
	static bool constexpr isSameComponentCountV = ( TypeTraits< LhsT >::ComponentCount == TypeTraits< RhsT >::ComponentCount );

	/**
	*\brief
	*	Tells if TypeT supports arithmetic operators.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	static bool constexpr hasArithmeticOperators = TypeTraits< TypeT >::HasArithmeticOperators;

	/**
	*\brief
	*	Traits retrieving the ShaderWriter type matching an ast::type::Kind.
	*\tparam KindT
	*	The type kind.
	*/
	template< ast::type::Kind KindT >
	struct TypeKindTraits;

	/**
	*\brief
	*	The ShaderWriter type matching KindT.
	*\tparam KindT
	*	The type kind.
	*/
	template< ast::type::Kind KindT >
	using TypeKindT = typename TypeKindTraits< KindT >::Type;

	/**
	*\brief
	*	Tells if LhsT and RhsT can be used together in an operation.
	*\remarks
	*	False by default; specialisations accept a type with itself, with its ReturnWrapperT and with its C++ type.
	*\tparam LhsT
	*	The first type.
	*\tparam RhsT
	*	The second type.
	*/
	template< typename LhsT, typename RhsT >
	struct AreCompatibleT
		: std::false_type
	{
	};

	/**
	*\brief
	*	Tells if LhsT and RhsT can be used together in an operation (see AreCompatibleT).
	*\tparam LhsT
	*	The first type.
	*\tparam RhsT
	*	The second type.
	*/
	template< typename LhsT, typename RhsT >
	static bool constexpr areCompatible = AreCompatibleT< LhsT, RhsT >::value;

	/**@}*/
#pragma endregion
#pragma region Concepts
	/**
	*\name
	*	Concepts.
	*/
	/**@{*/
	/**
	*\brief
	*	Tells if TypeT is Value or derives from it.
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	static constexpr bool isValueV = isSameV< Value, TypeT >
		|| isBaseOfV< Value, TypeT >;

	/**
	*\brief
	*	Tells if KindT is an arithmetic type kind.
	*\remarks
	*	Accepted kinds: signed and unsigned 8, 16, 32 and 64 bits integers, Half, Float and Double.
	*\tparam KindT
	*	The type kind.
	*/
	template< ast::type::Kind KindT >
	static bool constexpr isArithmeticV = ( KindT == ast::type::Kind::eInt8
		|| KindT == ast::type::Kind::eInt16
		|| KindT == ast::type::Kind::eInt32
		|| KindT == ast::type::Kind::eInt64
		|| KindT == ast::type::Kind::eUInt8
		|| KindT == ast::type::Kind::eUInt16
		|| KindT == ast::type::Kind::eUInt32
		|| KindT == ast::type::Kind::eUInt64
		|| KindT == ast::type::Kind::eHalf
		|| KindT == ast::type::Kind::eFloat
		|| KindT == ast::type::Kind::eDouble );

	/**
	*\brief
	*	Tells if KindT is an integer type kind.
	*\remarks
	*	Accepted kinds: signed and unsigned 8, 16, 32 and 64 bits integers.
	*\tparam KindT
	*	The type kind.
	*/
	template< ast::type::Kind KindT >
	static bool constexpr isIntegerV = ( KindT == ast::type::Kind::eInt8
		|| KindT == ast::type::Kind::eInt16
		|| KindT == ast::type::Kind::eInt32
		|| KindT == ast::type::Kind::eInt64
		|| KindT == ast::type::Kind::eUInt8
		|| KindT == ast::type::Kind::eUInt16
		|| KindT == ast::type::Kind::eUInt32
		|| KindT == ast::type::Kind::eUInt64 );

	/**
	*\brief
	*	Concept for scalar arithmetic types (ArithmeticValue instantiations).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	concept ArithmeticT = ( isArithmeticV< typeEnumV< OperandTypeT< TypeT > > >
		&& isSameV< ArithmeticValue< typeEnumV< OperandTypeT< TypeT > > >, OperandTypeT< TypeT > > );

	/**
	*\brief
	*	Concept for scalar integer types (IntegerValue instantiations).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	concept IntegerT = ( isIntegerV< typeEnumV< OperandTypeT< TypeT > > >
		&& isSameV< IntegerValue< typeEnumV< OperandTypeT< TypeT > > >, OperandTypeT< TypeT > > );

	/**
	*\brief
	*	Concept checking that ValueT is TypeT's operand type.
	*\tparam TypeT
	*	The type.
	*\tparam ValueT
	*	The value type.
	*/
	template< typename TypeT, typename ValueT >
	concept VecCompatibleT = ( isSameV< ValueT, OperandTypeT< TypeT > > );

	/**
	*\brief
	*	Concept for Value types (Value or derived from it).
	*\tparam TypeT
	*	The type.
	*/
	template< typename TypeT >
	concept ValueT = ( isValueV< TypeT > );
	/**@}*/
#pragma endregion

	/**
	*\brief
	*	Retrieves the outer tessellation levels count for a patch domain.
	*\param[in] domain
	*	The patch domain.
	*\return
	*	2 for isolines, 3 for triangles, 4 for quads, 1 otherwise.
	*/
	SDW_API uint32_t getOuterArraySize( ast::type::PatchDomain domain );
	/**
	*\brief
	*	Retrieves the inner tessellation levels count for a patch domain.
	*\param[in] domain
	*	The patch domain.
	*\return
	*	0 for isolines, 1 for triangles, 2 for quads, 0 otherwise.
	*/
	SDW_API uint32_t getInnerArraySize( ast::type::PatchDomain domain );
	/**
	*\brief
	*	Tells if a patch domain has inner tessellation levels.
	*\param[in] domain
	*	The patch domain.
	*\return
	*	false for isolines, true otherwise.
	*/
	SDW_API bool hasInnerLevel( ast::type::PatchDomain domain );
}

#include "ShaderWriterPrerequisites.inl"
#include "Helpers.hpp"

#endif
