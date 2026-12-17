/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Intrinsics_H___
#define ___SDW_Intrinsics_H___
#pragma once

#include "IntrinsicFunctions.hpp"
#include "ShaderWriter/BaseTypes/NonUniform.hpp"

namespace sdw
{
	/**
	*\name
	*	Vector and matrix constructors.
	*\remarks
	*	Each function creates a composite constructor call for its return type, from the given values
	*	(scalars, vectors or matrices). Vector constructors check the components count at compile time.
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates a 2 components float vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Vec2 vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components float vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Vec3 vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components float vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Vec4 vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components double vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DVec2 dvec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components double vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DVec3 dvec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components double vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DVec4 dvec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components half float vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline HVec2 f16vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components half float vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline HVec4 f16vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 8 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I8Vec2 i8vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 8 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I8Vec3 i8vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 8 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I8Vec4 i8vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 16 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I16Vec2 i16vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 16 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I16Vec3 i16vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 16 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I16Vec4 i16vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 32 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec2 i32vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 32 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec3 i32vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 32 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec4 i32vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 64 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I64Vec2 i64vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 64 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I64Vec3 i64vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 64 bits signed integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I64Vec4 i64vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 8 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U8Vec2 u8vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 8 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U8Vec3 u8vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 8 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U8Vec4 u8vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 16 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U16Vec2 u16vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 16 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U16Vec3 u16vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 16 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U16Vec4 u16vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec2 u32vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec3 u32vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec4 u32vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components 64 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U64Vec2 u64vec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components 64 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U64Vec3 u64vec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components 64 bits unsigned integer vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U64Vec4 u64vec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 2 components boolean vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline BVec2 bvec2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 3 components boolean vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline BVec3 bvec3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a 4 components boolean vector from the given values.
	*\remarks
	*	The total components count of the values is checked at compile time.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline BVec4 bvec4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 2 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat2x2 mat2x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 2 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat2x3 mat2x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 2 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat2x4 mat2x4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 3 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat3x2 mat3x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 3 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat3x3 mat3x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 3 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat3x4 mat3x4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 4 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat4x2 mat4x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 4 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat4x3 mat4x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a float matrix with 4 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat4x4 mat4x4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 2 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat2x2 dmat2x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 2 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat2x3 dmat2x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 2 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat2x4 dmat2x4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 3 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat3x2 dmat3x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 3 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat3x3 dmat3x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 3 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat3x4 dmat3x4( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 4 columns and 2 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat4x2 dmat4x2( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 4 columns and 3 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat4x3 dmat4x3( ValuesT && ... values );
	/**
	*\brief
	*	Creates a double matrix with 4 columns and 4 rows from the given values.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat4x4 dmat4x4( ValuesT && ... values );
	/**@}*/
	/**
	*\brief
	*	Marks a value as non uniform (e.g. for non uniform descriptor indexing).
	*\param[in] value
	*	The value.
	*\return
	*	The NonUniformT wrapper around the value's expression.
	*/
	template< ValueT ValT >
	inline NonUniformT< ValT > nonuniform( ValT const & value );
	/**
	*\brief
	*	Combines a sampled image and a sampler into a combined image sampler.
	*\param[in] image
	*	The sampled image.
	*\param[in] sampler
	*	The sampler.
	*\return
	*	The combined image.
	*/
	template< ast::type::ImageFormat FormatT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT
		, bool DepthT >
	inline CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > combine( SampledImageT< FormatT, DimT, ArrayedT, MsT > const & image
		, SamplerT< DepthT > const & sampler );

	/**
	*\name
	*	Vector and matrix constructors aliases.
	*\remarks
	*	ivecN forward to i32vecN, uvecN to u32vecN, matN to matNxN and dmatN to dmatNxN.
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates a 2 components 32 bits signed integer vector from the given values.
	*\remarks
	*	Forwards to i32vec2.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec2 ivec2( ValuesT && ... values )
	{
		return i32vec2( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a 3 components 32 bits signed integer vector from the given values.
	*\remarks
	*	Forwards to i32vec3.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec3 ivec3( ValuesT && ... values )
	{
		return i32vec3( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a 4 components 32 bits signed integer vector from the given values.
	*\remarks
	*	Forwards to i32vec4.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline I32Vec4 ivec4( ValuesT && ... values )
	{
		return i32vec4( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a 2 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	Forwards to u32vec2.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec2 uvec2( ValuesT && ... values )
	{
		return u32vec2( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a 3 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	Forwards to u32vec3.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec3 uvec3( ValuesT && ... values )
	{
		return u32vec3( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a 4 components 32 bits unsigned integer vector from the given values.
	*\remarks
	*	Forwards to u32vec4.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline U32Vec4 uvec4( ValuesT && ... values )
	{
		return u32vec4( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a float matrix with 2 columns and 2 rows from the given values.
	*\remarks
	*	Forwards to mat2x2.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat2 mat2( ValuesT && ... values )
	{
		return mat2x2( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a float matrix with 3 columns and 3 rows from the given values.
	*\remarks
	*	Forwards to mat3x3.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat3 mat3( ValuesT && ... values )
	{
		return mat3x3( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a float matrix with 4 columns and 4 rows from the given values.
	*\remarks
	*	Forwards to mat4x4.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline Mat4 mat4( ValuesT && ... values )
	{
		return mat4x4( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a double matrix with 2 columns and 2 rows from the given values.
	*\remarks
	*	Forwards to dmat2x2.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat2 dmat2( ValuesT && ... values )
	{
		return dmat2x2( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a double matrix with 3 columns and 3 rows from the given values.
	*\remarks
	*	Forwards to dmat3x3.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat3 dmat3( ValuesT && ... values )
	{
		return dmat3x3( std::forward< ValuesT >( values )... );
	}

	/**
	*\brief
	*	Creates a double matrix with 4 columns and 4 rows from the given values.
	*\remarks
	*	Forwards to dmat4x4.
	*\tparam ValuesT
	*	The values types (scalars, vectors or matrices).
	*\param[in] values
	*	The constructor arguments.
	*\return
	*	The constructed value.
	*/
	template< typename ... ValuesT >
	inline DMat4 dmat4( ValuesT && ... values )
	{
		return dmat4x4( std::forward< ValuesT >( values )... );
	}
	/**@}*/

	// Idiomatic SPIR-V style.
	/**
	*\brief
	*	Writes a control barrier.
	*\param[in] writer
	*	The shader writer.
	*\param[in] executionScope
	*	The execution scope.
	*\param[in] memoryScope
	*	The memory scope.
	*\param[in] semantics
	*	The memory semantics.
	*\return
	*	The barrier expression.
	*/
	SDW_API RetVoid controlBarrier( ShaderWriter & writer
		, type::Scope executionScope
		, type::Scope memoryScope
		, type::MemorySemantics semantics );
	/**
	*\brief
	*	Writes a memory barrier.
	*\param[in] writer
	*	The shader writer.
	*\param[in] memoryScope
	*	The memory scope.
	*\param[in] semantics
	*	The memory semantics.
	*\return
	*	The barrier expression.
	*/
	SDW_API RetVoid memoryBarrier( ShaderWriter & writer
		, type::Scope memoryScope
		, type::MemorySemantics semantics );

	// Old school GLSL style.
	/**
	*\brief
	*	GLSL barrier().
	*\remarks
	*	In compute shaders: control barrier with workgroup execution and memory scopes,
	*	AcquireRelease | WorkgroupMemory semantics.
	*	Otherwise: control barrier with workgroup execution scope, invocation memory scope and no semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid barrier( ShaderWriter & writer )
	{
		if ( getBuilder( writer ).getType() == ast::ShaderStage::eCompute )
		{
			return controlBarrier( writer
				, type::Scope::eWorkgroup
				, type::Scope::eWorkgroup
				, ( type::MemorySemanticsMask::eAcquireRelease
					| type::MemorySemanticsMask::eWorkgroupMemory ) );
		}

		return controlBarrier( writer
			, type::Scope::eWorkgroup
			, type::Scope::eInvocation
			, type::MemorySemantics{ type::MemorySemanticsMask::eNone } );
	}

	/**
	*\brief
	*	GLSL memoryBarrier().
	*\remarks
	*	Memory barrier with device scope, AcquireRelease | UniformMemory | WorkgroupMemory | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid memoryBarrier( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eDevice
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory
				| type::MemorySemanticsMask::eWorkgroupMemory
				| type::MemorySemanticsMask::eImageMemory ) );
	}

	/**
	*\brief
	*	GLSL memoryBarrierBuffer().
	*\remarks
	*	Memory barrier with device scope, AcquireRelease | UniformMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid memoryBarrierBuffer( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eDevice
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory ) );
	}

	/**
	*\brief
	*	GLSL memoryBarrierShared().
	*\remarks
	*	Memory barrier with device scope, AcquireRelease | WorkgroupMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid memoryBarrierShared( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eDevice
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eWorkgroupMemory ) );
	}

	/**
	*\brief
	*	GLSL memoryBarrierImage().
	*\remarks
	*	Memory barrier with device scope, AcquireRelease | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid memoryBarrierImage( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eDevice
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eImageMemory ) );
	}

	/**
	*\brief
	*	GLSL groupMemoryBarrier().
	*\remarks
	*	Memory barrier with workgroup scope, AcquireRelease | UniformMemory | WorkgroupMemory | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid groupMemoryBarrier( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eWorkgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory
				| type::MemorySemanticsMask::eWorkgroupMemory
				| type::MemorySemanticsMask::eImageMemory ) );
	}

	/**
	*\brief
	*	GLSL subgroupBarrier().
	*\remarks
	*	Control barrier with subgroup execution and memory scopes, AcquireRelease | UniformMemory | WorkgroupMemory | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid subgroupBarrier( ShaderWriter & writer )
	{
		return controlBarrier( writer
			, type::Scope::eSubgroup
			, type::Scope::eSubgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory
				| type::MemorySemanticsMask::eWorkgroupMemory
				| type::MemorySemanticsMask::eImageMemory ) );
	}

	/**
	*\brief
	*	GLSL subgroupMemoryBarrier().
	*\remarks
	*	Memory barrier with subgroup scope, AcquireRelease | UniformMemory | WorkgroupMemory | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid subgroupMemoryBarrier( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eSubgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory
				| type::MemorySemanticsMask::eWorkgroupMemory
				| type::MemorySemanticsMask::eImageMemory ) );
	}

	/**
	*\brief
	*	GLSL subgroupMemoryBarrierBuffer().
	*\remarks
	*	Memory barrier with subgroup scope, AcquireRelease | UniformMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid subgroupMemoryBarrierBuffer( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eSubgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eUniformMemory ) );
	}

	/**
	*\brief
	*	GLSL subgroupMemoryBarrierShared().
	*\remarks
	*	Memory barrier with subgroup scope, AcquireRelease | WorkgroupMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid subgroupMemoryBarrierShared( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eSubgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eWorkgroupMemory ) );
	}

	/**
	*\brief
	*	GLSL subgroupMemoryBarrierImage().
	*\remarks
	*	Memory barrier with subgroup scope, AcquireRelease | ImageMemory semantics.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The barrier expression.
	*/
	inline RetVoid subgroupMemoryBarrierImage( ShaderWriter & writer )
	{
		return memoryBarrier( writer
			, type::Scope::eSubgroup
			, ( type::MemorySemanticsMask::eAcquireRelease
				| type::MemorySemanticsMask::eImageMemory ) );
	}
}

#include "Intrinsics.inl"

#endif
