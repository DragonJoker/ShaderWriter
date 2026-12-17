/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeCache_H___
#define ___AST_TypeCache_H___
#pragma once

#include "Type.hpp"
#include "TypeAccelerationStructure.hpp"
#include "TypeArray.hpp"
#include "TypeCallableData.hpp"
#include "TypeCombinedImage.hpp"
#include "TypeComputeIO.hpp"
#include "TypeFragmentIO.hpp"
#include "TypeFunction.hpp"
#include "TypeGeometryIO.hpp"
#include "TypeHitAttribute.hpp"
#include "TypeImage.hpp"
#include "TypeMeshIO.hpp"
#include "TypePointer.hpp"
#include "TypeRayPayload.hpp"
#include "TypeRayQuery.hpp"
#include "TypeSampledImage.hpp"
#include "TypeSampler.hpp"
#include "TypeStorageBuffer.hpp"
#include "TypeStruct.hpp"
#include "TypeTaskIO.hpp"
#include "TypeTessellationControlIO.hpp"
#include "TypeTessellationEvaluationIO.hpp"
#include "TypeUniformBuffer.hpp"

#include <array>
#include <functional>
#include <map>

namespace ast::type
{
	/**
	*\brief
	*	Cache of types of a given class, indexed by the hash of their construction parameters.
	*\tparam TypeT
	*	The cached type class.
	*\tparam BaseParamsT
	*	The parameters used to compute the hash (and to create the type, through the creator).
	*/
	template< typename TypeT
		, typename ... BaseParamsT >
	class TypeCache
	{
	private:
		using TypeTPtr = std::unique_ptr< TypeT >;
		using TypeRPtr = TypeT *;
		using CreatorT = std::function< TypeTPtr( BaseParamsT ... ) >;
		using HasherT = std::function< size_t( BaseParamsT ... ) >;

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] creator
		*	The function used to create a type from the parameters.
		*\param[in] hasher
		*	The function used to compute the hash of the parameters.
		*/
		inline TypeCache( CreatorT creator
			, HasherT hasher )
			: m_creator{ std::move( creator ) }
			, m_hasher{ std::move( hasher ) }
		{
		}

		/**
		*\brief
		*	Retrieves the type matching the parameters, creating it with the creator if it doesn't exist yet.
		*\param[in] params
		*	The type parameters.
		*\return
		*	The type and its hash.
		*/
		inline std::pair< TypeRPtr, size_t > getType( BaseParamsT ... params )
		{
			auto key = m_hasher( params... );
			auto [it, inserted] = m_cache.try_emplace( key, nullptr );
			if ( inserted )
				it->second = m_creator( params... );
			return { it->second.get(), key };
		}

		/**
		*\brief
		*	Retrieves the type matching the parameters, creating it from \p ctorParams if it doesn't exist yet.
		*\param[in] params
		*	The type parameters, used to compute the hash.
		*\param[in] ctorParams
		*	The parameters given to the TypeT constructor.
		*\return
		*	The type and its hash.
		*/
		template< typename ... ParamsT >
		inline std::pair< TypeRPtr, size_t > registerType( BaseParamsT ... params
			, ParamsT && ... ctorParams )
		{
			auto key = m_hasher( params... );
			auto [it, inserted] = m_cache.try_emplace( key, nullptr );
			if ( inserted )
				it->second = std::make_unique< TypeT >( ctorParams... );
			return { it->second.get(), key };
		}

		/**
		*\brief
		*	Retrieves the type matching the parameters, creating it as a TypeU from \p ctorParams if it doesn't exist yet.
		*\tparam TypeU
		*	The class of the created type, derived from TypeT.
		*\param[in] params
		*	The type parameters, used to compute the hash.
		*\param[in] ctorParams
		*	The parameters given to the TypeU constructor.
		*\return
		*	The type and its hash.
		*/
		template< typename TypeU, typename ... ParamsT >
		inline std::pair< TypeRPtr, size_t > registerTypeT( BaseParamsT ... params
			, ParamsT && ... ctorParams )
		{
			auto key = m_hasher( params... );
			auto [it, inserted] = m_cache.try_emplace( key, nullptr );
			if ( inserted )
				it->second = std::make_unique< TypeU >( ctorParams... );
			return { it->second.get(), key };
		}

		/**
		*\brief
		*	Adds the given type, if no type matches the parameters yet.
		*\param[in] params
		*	The type parameters, used to compute the hash.
		*\param[in] type
		*	The type to add, unused if a type already matches \p params.
		*\return
		*	The cached type and its hash.
		*/
		template< typename ... ParamsT >
		inline std::pair< TypeRPtr, size_t > tryAddType( BaseParamsT ... params
			, TypeTPtr && type )
		{
			auto key = m_hasher( params... );
			auto [it, inserted] = m_cache.try_emplace( key, nullptr );
			if ( inserted )
				it->second = std::move( type );
			return { it->second.get(), key };
		}

	private:
		CreatorT m_creator;
		HasherT m_hasher;
		std::unordered_map< size_t, TypeTPtr > m_cache;
	};

	/**
	*\brief
	*	Creates and owns all the types used by a shader.
	*\remarks
	*	Types are unique for a given set of parameters, so they can be compared by pointer.
	*/
	class TypesCache final
	{
	public:
		/**
		*\brief
		*	Retrieves the Kind::eUndefined type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getUndefined();
		/**
		*\brief
		*	Retrieves the Kind::eVoid type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVoid();
		/**
		*\brief
		*	Retrieves the Kind::eBoolean type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getBool();
		/**
		*\brief
		*	Retrieves the Kind::eBoolean type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getBoolean();
		/**
		*\brief
		*	Retrieves the Kind::eInt8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getInt8();
		/**
		*\brief
		*	Retrieves the Kind::eInt16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getInt16();
		/**
		*\brief
		*	Retrieves the Kind::eInt32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getInt32();
		/**
		*\brief
		*	Retrieves the Kind::eInt64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getInt64();
		/**
		*\brief
		*	Retrieves the Kind::eUInt8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getUInt8();
		/**
		*\brief
		*	Retrieves the Kind::eUInt16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getUInt16();
		/**
		*\brief
		*	Retrieves the Kind::eUInt32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getUInt32();
		/**
		*\brief
		*	Retrieves the Kind::eUInt64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getUInt64();
		/**
		*\brief
		*	Retrieves the Kind::eHalf type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getHalf();
		/**
		*\brief
		*	Retrieves the Kind::eFloat type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getFloat();
		/**
		*\brief
		*	Retrieves the Kind::eDouble type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getDouble();
		/**
		*\brief
		*	Retrieves the Kind::eVec2B type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2B();
		/**
		*\brief
		*	Retrieves the Kind::eVec3B type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3B();
		/**
		*\brief
		*	Retrieves the Kind::eVec4B type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4B();
		/**
		*\brief
		*	Retrieves the Kind::eVec2I8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2I8();
		/**
		*\brief
		*	Retrieves the Kind::eVec3I8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3I8();
		/**
		*\brief
		*	Retrieves the Kind::eVec4I8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4I8();
		/**
		*\brief
		*	Retrieves the Kind::eVec2I16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2I16();
		/**
		*\brief
		*	Retrieves the Kind::eVec3I16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3I16();
		/**
		*\brief
		*	Retrieves the Kind::eVec4I16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4I16();
		/**
		*\brief
		*	Retrieves the Kind::eVec2I32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2I32();
		/**
		*\brief
		*	Retrieves the Kind::eVec3I32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3I32();
		/**
		*\brief
		*	Retrieves the Kind::eVec4I32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4I32();
		/**
		*\brief
		*	Retrieves the Kind::eVec2I64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2I64();
		/**
		*\brief
		*	Retrieves the Kind::eVec3I64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3I64();
		/**
		*\brief
		*	Retrieves the Kind::eVec4I64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4I64();
		/**
		*\brief
		*	Retrieves the Kind::eVec2U8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2U8();
		/**
		*\brief
		*	Retrieves the Kind::eVec3U8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3U8();
		/**
		*\brief
		*	Retrieves the Kind::eVec4U8 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4U8();
		/**
		*\brief
		*	Retrieves the Kind::eVec2U16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2U16();
		/**
		*\brief
		*	Retrieves the Kind::eVec3U16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3U16();
		/**
		*\brief
		*	Retrieves the Kind::eVec4U16 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4U16();
		/**
		*\brief
		*	Retrieves the Kind::eVec2U32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2U32();
		/**
		*\brief
		*	Retrieves the Kind::eVec3U32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3U32();
		/**
		*\brief
		*	Retrieves the Kind::eVec4U32 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4U32();
		/**
		*\brief
		*	Retrieves the Kind::eVec2U64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2U64();
		/**
		*\brief
		*	Retrieves the Kind::eVec3U64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3U64();
		/**
		*\brief
		*	Retrieves the Kind::eVec4U64 type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4U64();
		/**
		*\brief
		*	Retrieves the Kind::eVec2H type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2H();
		/**
		*\brief
		*	Retrieves the Kind::eVec4H type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4H();
		/**
		*\brief
		*	Retrieves the Kind::eVec2F type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2F();
		/**
		*\brief
		*	Retrieves the Kind::eVec3F type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3F();
		/**
		*\brief
		*	Retrieves the Kind::eVec4F type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4F();
		/**
		*\brief
		*	Retrieves the Kind::eVec2D type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec2D();
		/**
		*\brief
		*	Retrieves the Kind::eVec3D type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec3D();
		/**
		*\brief
		*	Retrieves the Kind::eVec4D type.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVec4D();
		/**
		*\brief
		*	Retrieves the Kind::eMat2x2F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x2F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat2x3F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x3F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat2x4F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x4F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x2F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x2F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x3F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x3F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x4F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x4F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x2F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x2F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x3F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x3F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x4F type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x4F( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat2x2D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x2D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat2x3D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x3D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat2x4D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat2x4D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x2D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x2D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x3D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x3D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat3x4D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat3x4D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x2D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x2D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x3D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x3D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the Kind::eMat4x4D type.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getMat4x4D( bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves a basic type.
		*\param[in] kind
		*	The type kind, must be Kind::eUndefined or a basic kind.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getBasicType( Kind kind, bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves the 2 components vector type of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector type, \p nullptr if not supported.
		*/
		SDAST_API TypePtr getVec2Type( Kind kind );
		/**
		*\brief
		*	Retrieves the 3 components vector type of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector type, \p nullptr if not supported.
		*/
		SDAST_API TypePtr getVec3Type( Kind kind );
		/**
		*\brief
		*	Retrieves the 4 components vector type of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector type, \p nullptr if not supported.
		*/
		SDAST_API TypePtr getVec4Type( Kind kind );
		/**
		*\brief
		*	Retrieves the 2 components vector kind of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getVec2Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves the 3 components vector kind of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getVec3Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves the 4 components vector kind of a scalar kind.
		*\param[in] kind
		*	The scalar kind.
		*\return
		*	The vector kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getVec4Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves the 2 columns matrix kind for a column vector kind.
		*\param[in] kind
		*	The column vector kind (float or double, 2 to 4 components).
		*\return
		*	The matrix kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getMat2Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves the 3 columns matrix kind for a column vector kind.
		*\param[in] kind
		*	The column vector kind (float or double, 2 to 4 components).
		*\return
		*	The matrix kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getMat3Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves the 4 columns matrix kind for a column vector kind.
		*\param[in] kind
		*	The column vector kind (float or double, 2 to 4 components).
		*\return
		*	The matrix kind, Kind::eUndefined if not supported.
		*/
		SDAST_API Kind getMat4Kind( Kind kind )const;
		/**
		*\brief
		*	Retrieves a vector type from a scalar kind and a components count.
		*\param[in] kind
		*	The scalar kind.
		*\param[in] count
		*	The components count (1 to 4, 1 giving the scalar type).
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getVector( Kind kind, uint32_t count );

		/**
		*\brief
		*	Retrieves a compute shader input type.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] localSizeX
		*	The workgroup local size on X.
		*\param[in] localSizeY
		*	The workgroup local size on Y.
		*\param[in] localSizeZ
		*	The workgroup local size on Z.
		*\return
		*	The type.
		*/
		SDAST_API ComputeInputPtr getComputeInput( TypePtr type, uint32_t localSizeX, uint32_t localSizeY, uint32_t localSizeZ );
		/**
		*\brief
		*	Retrieves a fragment shader input type.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment invocations ordering.
		*\return
		*	The type.
		*/
		SDAST_API FragmentInputPtr getFragmentInput( TypePtr type, FragmentOrigin origin, FragmentCenter center, InvocationOrdering ordering );
		/**
		*\brief
		*	Retrieves a geometry shader input type.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] layout
		*	The input primitive layout.
		*\return
		*	The type.
		*/
		SDAST_API GeometryInputPtr getGeometryInput( TypePtr type, InputLayout layout );
		/**
		*\brief
		*	Retrieves a geometry shader output type.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] layout
		*	The output primitive layout.
		*\param[in] count
		*	The maximum number of output vertices.
		*\return
		*	The type.
		*/
		SDAST_API GeometryOutputPtr getGeometryOutput( TypePtr type, OutputLayout layout, uint32_t count );
		/**
		*\brief
		*	Retrieves a tessellation control shader per-patch output type.
		*\param[in] type
		*	The wrapped patch type.
		*\param[in] location
		*	The patch location.
		*\return
		*	The type.
		*/
		SDAST_API TessellationOutputPatchPtr getTessellationOutputPatch( TypePtr type, uint32_t location );
		/**
		*\brief
		*	Retrieves a tessellation control shader input type.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] inputVertices
		*	The number of input vertices per patch.
		*\return
		*	The type.
		*/
		SDAST_API TessellationControlInputPtr getTessellationControlInput( TypePtr type, uint32_t inputVertices );
		/**
		*\brief
		*	Retrieves a tessellation control shader output type.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation spacing mode.
		*\param[in] topology
		*	The output primitives topology.
		*\param[in] order
		*	The generated primitives winding order.
		*\param[in] outputVertices
		*	The number of output vertices per patch.
		*\return
		*	The type.
		*/
		SDAST_API TessellationControlOutputPtr getTessellationControlOutput( TypePtr type, PatchDomain domain, Partitioning partitioning, OutputTopology topology, PrimitiveOrdering order, uint32_t outputVertices );
		/**
		*\brief
		*	Retrieves a tessellation evaluation shader per-patch input type.
		*\param[in] type
		*	The wrapped patch type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] location
		*	The patch location.
		*\return
		*	The type.
		*/
		SDAST_API TessellationInputPatchPtr getTessellationInputPatch( TypePtr type, PatchDomain domain, uint32_t location );
		/**
		*\brief
		*	Retrieves a tessellation evaluation shader input type.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation spacing mode.
		*\param[in] order
		*	The generated primitives winding order.
		*\param[in] inputVertices
		*	The number of input vertices per patch.
		*\return
		*	The type.
		*/
		SDAST_API TessellationEvaluationInputPtr getTessellationEvaluationInput( TypePtr type, PatchDomain domain, Partitioning partitioning, PrimitiveOrdering order, uint32_t inputVertices );
		/**
		*\brief
		*	Retrieves a mesh shader per-primitive output type.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] topology
		*	The output primitives topology.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\return
		*	The type.
		*/
		SDAST_API MeshPrimitiveOutputPtr getMeshPrimitiveOutput( TypePtr type, OutputTopology topology, uint32_t maxPrimitives );
		/**
		*\brief
		*	Retrieves a mesh shader per-vertex output type.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\return
		*	The type.
		*/
		SDAST_API MeshVertexOutputPtr getMeshVertexOutput( TypePtr type, uint32_t maxVertices );
		/**
		*\brief
		*	Retrieves a mesh shader incoming task payload type.
		*\param[in] type
		*	The wrapped payload type.
		*\return
		*	The type.
		*/
		SDAST_API TaskPayloadInPtr getTaskPayloadIn( TypePtr type );
		/**
		*\brief
		*	Retrieves a mesh shader incoming task payload type (NV).
		*\param[in] type
		*	The wrapped payload type.
		*\return
		*	The type.
		*/
		SDAST_API TaskPayloadInNVPtr getTaskPayloadInNV( TypePtr type );
		/**
		*\brief
		*	Retrieves a task shader output payload type.
		*\param[in] type
		*	The wrapped payload type.
		*\return
		*	The type.
		*/
		SDAST_API TaskPayloadPtr getTaskPayload( TypePtr type );
		/**
		*\brief
		*	Retrieves a task shader output payload type (NV).
		*\param[in] type
		*	The wrapped payload type.
		*\return
		*	The type.
		*/
		SDAST_API TaskPayloadNVPtr getTaskPayloadNV( TypePtr type );

		/**
		*\brief
		*	Retrieves the acceleration structure type.
		*\return
		*	The type.
		*/
		SDAST_API AccelerationStructurePtr getAccelerationStructure();
		/**
		*\brief
		*	Retrieves a ray query type.
		*\param[in] baseFlags
		*	The base ray flags (combination of RayFlag).
		*\return
		*	The type.
		*/
		SDAST_API RayQueryPtr getRayQuery( uint32_t baseFlags );
		/**
		*\brief
		*	Retrieves a hit attribute type.
		*\param[in] dataType
		*	The wrapped data type.
		*\return
		*	The type.
		*/
		SDAST_API HitAttributePtr getHitAttribute( TypePtr dataType );
		/**
		*\brief
		*	Retrieves a ray payload type.
		*\param[in] dataType
		*	The wrapped data type.
		*\param[in] location
		*	The ray payload location.
		*\return
		*	The type.
		*/
		SDAST_API RayPayloadPtr getRayPayload( TypePtr dataType, uint32_t location );
		/**
		*\brief
		*	Retrieves a callable data type.
		*\param[in] dataType
		*	The wrapped data type.
		*\param[in] location
		*	The callable data location.
		*\return
		*	The type.
		*/
		SDAST_API CallableDataPtr getCallableData( TypePtr dataType, uint32_t location );
		/**
		*\brief
		*	Retrieves the ray description struct type.
		*\return
		*	The type.
		*/
		SDAST_API RayDescPtr getRayDesc();
		/**
		*\brief
		*	Retrieves an image type.
		*\param[in] func
		*	The image configuration.
		*\return
		*	The type.
		*/
		SDAST_API ImagePtr getImage( ImageConfiguration const & func );
		/**
		*\brief
		*	Retrieves a sampled image type.
		*\param[in] func
		*	The image configuration.
		*\param[in] comparison
		*	The depth comparison status.
		*\return
		*	The type.
		*/
		SDAST_API SampledImagePtr getSampledImage( ImageConfiguration const & func, Trinary comparison = Trinary::eDontCare );
		/**
		*\brief
		*	Retrieves a combined image and sampler type.
		*\param[in] func
		*	The image configuration.
		*\param[in] isComparison
		*	Tells if the sampler is a comparison sampler.
		*\return
		*	The type.
		*/
		SDAST_API CombinedImagePtr getCombinedImage( ImageConfiguration const & func, bool isComparison = false );
		/**
		*\brief
		*	Retrieves a sampler type.
		*\param[in] comparison
		*	Tells if it is a comparison sampler.
		*\return
		*	The type.
		*/
		SDAST_API SamplerPtr getSampler( bool comparison = false );
		/**
		*\brief
		*	Retrieves the type returned when sampling an image of the given format.
		*\param[in] format
		*	The image format.
		*\return
		*	The sampled type.
		*/
		SDAST_API TypePtr getSampledType( ImageFormat format );
		/**
		*\brief
		*	Retrieves the texel type of an image format.
		*\param[in] format
		*	The image format.
		*\return
		*	The texel type.
		*/
		SDAST_API TypePtr getTexelType( ImageFormat format );
		/**
		*\brief
		*	Retrieves a function type.
		*\param[in] returnType
		*	The return type.
		*\param[in] parameters
		*	The parameters.
		*\return
		*	The type.
		*/
		SDAST_API FunctionPtr getFunction( TypePtr returnType, var::VariableList parameters );
		/**
		*\brief
		*	Retrieves a struct type, creating an empty one if it doesn't exist yet.
		*\param[in] layout
		*	The memory layout.
		*\param[in] name
		*	The struct name.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API BaseStructPtr getStruct( MemoryLayout layout, std::string const & name, bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves an IO struct type with MemoryLayout::eC layout.
		*\param[in] name
		*	The base struct name.
		*\param[in] entryPoint
		*	The shader stage.
		*\param[in] flag
		*	The IO flags, must contain an input, output or per task flag (throws otherwise).
		*\return
		*	The type.
		*/
		SDAST_API IOStructPtr getIOStruct( std::string const & name, ast::EntryPoint entryPoint, var::Flag flag );
		/**
		*\brief
		*	Retrieves an IO struct type, creating an empty one if it doesn't exist yet.
		*\param[in] name
		*	The base struct name.
		*\param[in] entryPoint
		*	The shader stage.
		*\param[in] layout
		*	The memory layout.
		*\param[in] flag
		*	The IO flags, must contain an input, output or per task flag (throws otherwise).
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API IOStructPtr getIOStruct( std::string const & name, ast::EntryPoint entryPoint, ast::type::MemoryLayout layout, var::Flag flag, bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves an array type.
		*\param[in] type
		*	The element type.
		*\param[in] arraySize
		*	The array size.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The type.
		*/
		SDAST_API ArrayPtr getArray( TypePtr type, uint32_t arraySize = UnknownArraySize, bool explicitLayout = false );
		/**
		*\brief
		*	Retrieves a storage buffer type.
		*\param[in] name
		*	The data struct name.
		*\param[in] layout
		*	The data struct memory layout.
		*\param[in] isArray
		*	Tells if the buffer is an array of buffers.
		*\return
		*	The type.
		*/
		SDAST_API StorageBufferPtr getStorageBuffer( std::string const & name, MemoryLayout layout = MemoryLayout::eStd430, bool isArray = false );
		/**
		*\brief
		*	Retrieves a uniform buffer type.
		*\param[in] name
		*	The data struct name.
		*\param[in] layout
		*	The data struct memory layout.
		*\return
		*	The type.
		*/
		SDAST_API UniformBufferPtr getUniformBuffer( std::string const & name, MemoryLayout layout = MemoryLayout::eStd140 );

		/**
		*\brief
		*	Retrieves the struct member version of a type. Dispatches to the array or struct overloads when relevant.
		*\param[in] type
		*	The non member type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] memberIndex
		*	The member index in \p parent.
		*\return
		*	The member type.
		*/
		SDAST_API TypePtr getMemberType( TypePtr type, Struct & parent, uint32_t memberIndex );
		/**
		*\brief
		*	Retrieves the struct member version of a type.
		*\param[in] type
		*	The non member type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] memberIndex
		*	The member index in \p parent.
		*\return
		*	The member type.
		*/
		SDAST_API ArrayPtr getMemberType( ArrayPtr type, Struct & parent, uint32_t memberIndex );
		/**
		*\brief
		*	Retrieves the struct member version of a type.
		*\param[in] type
		*	The non member type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] memberIndex
		*	The member index in \p parent.
		*\return
		*	The member type.
		*/
		SDAST_API StructPtr getMemberType( StructPtr type, Struct & parent, uint32_t memberIndex );
		/**
		*\brief
		*	Retrieves the non member version of a type.
		*\param[in] type
		*	The type.
		*\return
		*	The non member type, or \p type if it is not a member type.
		*/
		SDAST_API Type const * getNonMemberType( TypePtr type )const;

		/**
		*\brief
		*	Retrieves the explicit layout version of a type.
		*\remarks
		*	Arrays, structs and basic types are converted, other types are returned as is.
		*\param[in] type
		*	The type.
		*\return
		*	The explicit layout type.
		*/
		SDAST_API TypePtr getExplicitLayoutType( TypePtr type );
		/**
		*\brief
		*	Retrieves the explicit layout version of an array type (with explicit layout element type).
		*\param[in] type
		*	The type.
		*\return
		*	The explicit layout type.
		*/
		SDAST_API ArrayPtr getExplicitLayoutType( ArrayPtr type );
		/**
		*\brief
		*	Retrieves the explicit layout version of a struct type, filling it with explicit layout members if it is empty.
		*\param[in] type
		*	The type.
		*\return
		*	The explicit layout type.
		*/
		SDAST_API BaseStructPtr getExplicitLayoutType( BaseStructPtr type );
		/**
		*\brief
		*	Retrieves the explicit layout version of an IO struct type, filling it with explicit layout members if it is empty.
		*\param[in] type
		*	The type.
		*\return
		*	The explicit layout type.
		*/
		SDAST_API IOStructPtr getExplicitLayoutType( IOStructPtr type );

		/**
		*\brief
		*	Retrieves the non explicit layout version of a type.
		*\remarks
		*	Arrays, structs and basic types are converted, other types are returned as is.
		*\param[in] type
		*	The type.
		*\return
		*	The non explicit layout type.
		*/
		SDAST_API TypePtr getNonExplicitLayoutType( TypePtr type );
		/**
		*\brief
		*	Retrieves the non explicit layout version of an array type (with non explicit layout element type).
		*\param[in] type
		*	The type.
		*\return
		*	The non explicit layout type.
		*/
		SDAST_API ArrayPtr getNonExplicitLayoutType( ArrayPtr type );
		/**
		*\brief
		*	Retrieves the non explicit layout version of a struct type, filling it with non explicit layout members if it is empty.
		*\param[in] type
		*	The type.
		*\return
		*	The non explicit layout type.
		*/
		SDAST_API BaseStructPtr getNonExplicitLayoutType( BaseStructPtr type );
		/**
		*\brief
		*	Retrieves the non explicit layout version of an IO struct type, filling it with non explicit layout members if it is empty.
		*\param[in] type
		*	The type.
		*\return
		*	The non explicit layout type.
		*/
		SDAST_API IOStructPtr getNonExplicitLayoutType( IOStructPtr type );

		/**
		*\brief
		*	Retrieves a pointer type.
		*\param[in] pointerType
		*	The pointed type.
		*\param[in] storage
		*	The storage class.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getPointerType( TypePtr pointerType, Storage storage );
		/**
		*\brief
		*	Retrieves a forward pointer type.
		*\param[in] pointerType
		*	The pointed type.
		*\param[in] storage
		*	The storage class.
		*\return
		*	The type.
		*/
		SDAST_API TypePtr getForwardPointerType( TypePtr pointerType, Storage storage );

		/**
		*\brief
		*	Retrieves the hash of a type created by this cache.
		*\param[in] type
		*	The type.
		*\return
		*	The hash, 0 if the type was not created by this cache.
		*/
		SDAST_API size_t getTypeHash( Type const & type )const;

	private:
		std::map< Type const *, size_t > m_created;
		TypeCache< Type, ast::type::Kind, bool > m_basic{ [this]( ast::type::Kind kind, bool explicitLayout )
			{
				return std::make_unique< Type >( *this, kind, explicitLayout );
			}
			, []( ast::type::Kind kind, bool explicitLayout )noexcept
			{
				return ast::type::getHash( kind, explicitLayout );
			} };
		TypeCache< Type, TypePtr, StructPtr, uint32_t > m_member{ [this]( TypePtr type, StructPtr parent, uint32_t mbrIndex )
			{
				return std::make_unique< Type >( *this, parent, mbrIndex, type );
			}
			, []( TypePtr type, StructPtr parent, uint32_t mbrIndex )noexcept
			{
				return ast::type::getHash( type, parent, mbrIndex );
			} };
		TypeCache< Image, ImageConfiguration const & > m_image{ [this]( ImageConfiguration const & config )
			{
				return std::make_unique< Image >( *this, config );
			}
			, []( ImageConfiguration const & config )noexcept
			{
				return ast::type::getHash( config );
			} };
		TypeCache< CombinedImage, ImageConfiguration const &, bool > m_combinedImage{ [this]( ImageConfiguration const & config, bool isComparison )
			{
				return std::make_unique< CombinedImage >( *this, config, isComparison );
			}
			, []( ImageConfiguration const & config, bool isComparison )noexcept
			{
				return ast::type::getHash( config, isComparison );
			} };
		TypeCache< SampledImage, ImageConfiguration const &, Trinary > m_sampledImage{ [this]( ImageConfiguration const & config, Trinary comparison )
			{
				return std::make_unique< SampledImage >( *this, config, comparison );
			}
			, []( ImageConfiguration const & config, Trinary )noexcept
			{
				return ast::type::getHash( config );
			} };
		TypeCache< Sampler, bool > m_sampler{ [this]( bool comparison )
			{
				return std::make_unique< Sampler >( *this, comparison );
			}
			, []( bool comparison )noexcept
			{
				return comparison ? 1u : 0u;
			} };
		TypeCache< Function, TypePtr, var::VariableList > m_function{ []( TypePtr returnType
				, var::VariableList parameters )
			{
				return std::make_unique< Function >( returnType
					, std::move( parameters ) );
			}
			, []( TypePtr returnType
				, var::VariableList const & parameters )noexcept
			{
				return ast::type::getHash( returnType, parameters );
			} };
		TypeCache< BaseStruct, MemoryLayout, std::string const &, bool > m_struct{ [this]( MemoryLayout layout
				, std::string name
				, bool explicitLayout )
			{
				return std::make_unique< BaseStruct >( *this
					, layout
					, std::move( name )
					, explicitLayout );
			}
			, []( MemoryLayout layout
				, std::string const & name
				, bool explicitLayout )noexcept
			{
				return ast::type::getHash( layout, name, explicitLayout );
			} };
		TypeCache< IOStruct, MemoryLayout, std::string const &, EntryPoint, var::Flag, bool > m_inputStruct{ [this]( MemoryLayout layout
				, std::string name
				, EntryPoint entryPoint
				, var::Flag flag
				, bool explicitLayout )
			{
				return std::make_unique< IOStruct >( *this
					, layout
					, std::move( name )
					, entryPoint
					, flag
					, explicitLayout );
			}
			, []( MemoryLayout layout
				, std::string const & name
				, EntryPoint entryPoint
				, var::Flag flag
				, bool explicitLayout )noexcept
			{
				return ast::type::getHash( layout, name, entryPoint, flag, explicitLayout );
			} };
		TypeCache< IOStruct, MemoryLayout, std::string const &, EntryPoint, var::Flag, bool > m_outputStruct{ [this]( MemoryLayout layout
				, std::string name
				, EntryPoint entryPoint
				, var::Flag flag
				, bool explicitLayout )
			{
				return std::make_unique< IOStruct >( *this
					, layout
					, std::move( name )
					, entryPoint
					, flag
					, explicitLayout );
			}
			, []( MemoryLayout layout
				, std::string const & name
				, EntryPoint entryPoint
				, var::Flag flag
				, bool explicitLayout )noexcept
			{
				return ast::type::getHash( layout, name, entryPoint, flag, explicitLayout );
			} };
		TypeCache< Array, TypePtr, uint32_t, bool > m_array{ []( TypePtr type
				, uint32_t arraySize
				, bool explicitLayout )
			{
				return std::make_unique< Array >( std::move( type )
					, arraySize
					, explicitLayout );
			}
			, []( TypePtr type
				, uint32_t arraySize
				, bool explicitLayout )noexcept
			{
				return ast::type::getHash( type, arraySize, explicitLayout );
			} };
		TypeCache< Pointer, TypePtr, Storage, bool > m_pointer{ []( TypePtr pointerType
				, Storage storage
				, bool isForward )
			{
				return std::make_unique< Pointer >( std::move( pointerType )
					, storage
					, isForward );
			}
			, []( TypePtr pointerType
				, Storage storage
				, bool isForward )noexcept
			{
				return ast::type::getHash( pointerType, storage, isForward );
			} };
		TypeCache< RayPayload, TypePtr, uint32_t > m_rayPayload{ []( TypePtr type
				, uint32_t location )
			{
				return std::make_unique< RayPayload >( std::move( type )
					, location );
			}
			, []( TypePtr type
				, uint32_t location )noexcept
			{
				return ast::type::getHash( type, location, false );
			} };
		TypeCache< CallableData, TypePtr, uint32_t > m_callableData{ []( TypePtr type
				, uint32_t location )
			{
				return std::make_unique< CallableData >( std::move( type )
					, location );
			}
			, []( TypePtr type
				, uint32_t location )noexcept
			{
				return ast::type::getHash( type, location, false );
			} };
		TypeCache< HitAttribute, TypePtr > m_hitAttribute{ []( TypePtr type )
			{
				return std::make_unique< HitAttribute >( type );
			}
			, []( TypePtr type )noexcept
			{
				return std::hash< TypePtr >{}( type );
			} };
		TypeCache< MeshVertexOutput, TypePtr, uint32_t > m_meshVertexOutput{ []( TypePtr type
				, uint32_t maxVertices )
			{
				return std::make_unique< MeshVertexOutput >( type, maxVertices );
			}
			, []( TypePtr type
				, uint32_t maxVertices )noexcept
			{
				return getHash( type, maxVertices, false );
			} };
		TypeCache< MeshPrimitiveOutput, TypePtr, OutputTopology, uint32_t > m_meshPrimitiveOutput{ []( TypePtr type
				, OutputTopology topology
				, uint32_t maxPrimitives )
			{
				return std::make_unique< MeshPrimitiveOutput >( type, topology, maxPrimitives );
			}
			, []( TypePtr type
				, OutputTopology topology
				, uint32_t maxPrimitives )noexcept
			{
				return getHash( type, topology, maxPrimitives );
			} };
		TypeCache< TaskPayloadNV, TypePtr > m_taskPayloadNV{ []( TypePtr type )
			{
				return std::make_unique< TaskPayloadNV >( type );
			}
			, []( TypePtr type )noexcept
			{
				return std::hash< TypePtr >{}( type );
			} };
		TypeCache< TaskPayloadInNV, TypePtr > m_taskPayloadInNV{ []( TypePtr type )
			{
				return std::make_unique< TaskPayloadInNV >( type );
			}
			, []( TypePtr type )noexcept
			{
				return std::hash< TypePtr >{}( type );
			} };
		TypeCache< TaskPayload, TypePtr > m_taskPayload{ []( TypePtr type )
			{
				return std::make_unique< TaskPayload >( type );
			}
			, []( TypePtr type )noexcept
			{
				return std::hash< TypePtr >{}( type );
			} };
		TypeCache< TaskPayloadIn, TypePtr > m_taskPayloadIn{ []( TypePtr type )
			{
				return std::make_unique< TaskPayloadIn >( type );
			}
			, []( TypePtr type )noexcept
			{
				return std::hash< TypePtr >{}( type );
			} };
		TypeCache< ComputeInput, TypePtr, uint32_t, uint32_t, uint32_t > m_compute{ []( TypePtr type
				, uint32_t localSizeX
				, uint32_t localSizeY
				, uint32_t localSizeZ )
			{
				return std::make_unique< ComputeInput >( type, localSizeX, localSizeY, localSizeZ );
			}
			, []( TypePtr type
				, uint32_t localSizeX
				, uint32_t localSizeY
				, uint32_t localSizeZ )noexcept
			{
				return getHash( type, localSizeX, localSizeY, localSizeZ );
			} };
		TypeCache< FragmentInput, TypePtr, FragmentOrigin, FragmentCenter, InvocationOrdering > m_fragment{ []( TypePtr type
				, FragmentOrigin origin
				, FragmentCenter center
				, InvocationOrdering ordering )
			{
				return std::make_unique< FragmentInput >( type, origin, center, ordering );
			}
			, []( TypePtr type
				, FragmentOrigin origin
				, FragmentCenter center
				, InvocationOrdering ordering )noexcept
			{
				return getHash( type, origin, center, ordering );
			} };
		TypeCache< GeometryInput, TypePtr, InputLayout > m_geometryInput{ []( TypePtr type
				, InputLayout layout )
			{
				return std::make_unique< GeometryInput >( type, layout );
			}
			, []( TypePtr type
					, InputLayout layout )noexcept
			{
				return getHash( type, layout );
			} };
		TypeCache< GeometryOutput, TypePtr, OutputLayout, uint32_t > m_geometryOutput{ []( TypePtr type
				, OutputLayout layout
				, uint32_t count )
			{
				return std::make_unique< GeometryOutput >( type, layout, count );
			}
			, []( TypePtr type
				, OutputLayout layout
				, uint32_t count )noexcept
			{
				return getHash( type, layout, count );
			} };
		TypeCache< TessellationOutputPatch, TypePtr, uint32_t > m_tessellationOutputPatch{ []( TypePtr type
				, uint32_t location )
			{
				return std::make_unique< TessellationOutputPatch >( type, location );
			}
			, []( TypePtr type
				, uint32_t location )noexcept
			{
				return ast::type::getHash( type, location, false );
			} };
		TypeCache< TessellationControlInput, TypePtr, uint32_t > m_tessellationControlInput{ []( TypePtr type
				, uint32_t inputVertices )
			{
				return std::make_unique< TessellationControlInput >( type, inputVertices );
			}
			, []( TypePtr type
				, uint32_t inputVertices )noexcept
			{
				return ast::type::getHash( type, inputVertices, false );
			} };
		TypeCache< TessellationControlOutput, TypePtr, PatchDomain, Partitioning, OutputTopology, PrimitiveOrdering, uint32_t > m_tessellationControlOutput{ []( TypePtr type
				, PatchDomain domain
				, Partitioning partitioning
				, OutputTopology topology
				, PrimitiveOrdering order
				, uint32_t outputVertices )
			{
				return std::make_unique< TessellationControlOutput >( type, domain, partitioning, topology, order, outputVertices );
			}
			, []( TypePtr type
				, PatchDomain domain
				, Partitioning partitioning
				, OutputTopology topology
				, PrimitiveOrdering order
				, uint32_t outputVertices )noexcept
			{
				return getHash( type, domain, partitioning, topology, order, outputVertices );
			} };
		TypeCache< TessellationInputPatch, TypePtr, PatchDomain, uint32_t > m_tessellationInputPatch{ []( TypePtr type
				, PatchDomain domain
				, uint32_t location )
			{
				return std::make_unique< TessellationInputPatch >( type, domain, location );
			}
			, []( TypePtr type
				, PatchDomain domain
				, uint32_t location )noexcept
			{
				return ast::type::getHash( type, domain, location );
			} };
		TypeCache< TessellationEvaluationInput, TypePtr, PatchDomain, Partitioning, PrimitiveOrdering, uint32_t > m_tessellationEvaluationInput{ []( TypePtr type
				, PatchDomain domain
				, Partitioning partitioning
				, PrimitiveOrdering order
				, uint32_t outputVertices )
			{
				return std::make_unique< TessellationEvaluationInput >( type, domain, partitioning, order, outputVertices );
			}
			, []( TypePtr type
				, PatchDomain domain
				, Partitioning partitioning
				, PrimitiveOrdering order
				, uint32_t outputVertices )noexcept
			{
				return getHash( type, domain, partitioning, order, outputVertices );
			} };
		TypeCache< StorageBuffer, std::string const &, MemoryLayout, bool > m_storageBuffers{ [this]( std::string name
				, MemoryLayout layout
				, bool isArray )
			{
				return std::make_unique< StorageBuffer >( *this
					, std::move( name )
					, layout, isArray );
			}
			, []( std::string const & name
				, MemoryLayout layout
				, bool isArray )noexcept
			{
				return ast::type::getHash( layout, name, isArray, true );
			} };
		TypeCache< UniformBuffer, std::string const &, MemoryLayout > m_uniformBuffers{ [this]( std::string name
				, MemoryLayout layout )
			{
				return std::make_unique< UniformBuffer >( *this
					, std::move( name )
					, layout );
			}
			, []( std::string const & name
				, MemoryLayout layout )noexcept
			{
				return ast::type::getHash( layout, name, true );
			} };
		TypeCache< RayQuery, uint32_t > m_rayQueries{ [this]( uint32_t baseFlags )
			{
				return std::make_unique< RayQuery >( *this, baseFlags );
			}
			, []( uint32_t baseFlags )noexcept
			{
				return size_t( baseFlags );
			} };
		std::unique_ptr< AccelerationStructure > m_accelerationStructure{ std::make_unique< AccelerationStructure >( *this ) };
		std::unique_ptr< RayDesc > m_rayDesc{ std::make_unique< RayDesc >( *this ) };
	};

	/**
	*\brief
	*	Recursively traverses a type, calling a functor on each leaf type.
	*\remarks
	*	Arrays, functions (return and parameter types), structs, wrapper, shader stage IO and buffer types are traversed, void and undefined types are skipped.
	*\tparam Func
	*	The functor type, called with ( TypePtr type, uint32_t arrayDim ).
	*\param[in] type
	*	The type to traverse.
	*\param[in] arrayDim
	*	The accumulated array dimension (multiplied by nested array sizes).
	*\param[in] func
	*	The functor.
	*/
	template< typename Func >
	void traverseType( ast::type::TypePtr type
		, uint32_t arrayDim
		, Func func )
	{
		switch ( type->getRawKind() )
		{
		case ast::type::Kind::eArray:
			traverseType( getNonArrayType( type )
				, getArraySize( type ) * ( ( arrayDim == NotArray || arrayDim == UnknownArraySize )
					? 1u
					: arrayDim )
				, func );
			break;
		case ast::type::Kind::eFunction:
			{
				auto & funcType = static_cast< Function const & >( *type );
				traverseType( funcType.getReturnType(), arrayDim, func );

				for ( auto & arg : funcType )
				{
					traverseType( arg->getType(), arrayDim, func );
				}
			}
			break;
		case ast::type::Kind::eStruct:
		case ast::type::Kind::eRayDesc:
			if ( auto structType = getStructType( type ) )
			{
				for ( auto & mbr : *structType )
				{
					traverseType( mbr.type, arrayDim, func );
				}
			}
			break;
		case ast::type::Kind::eRayPayload:
			traverseType( static_cast< ast::type::RayPayload const & >( *type ).getDataType(), arrayDim, func );
			break;
		case ast::type::Kind::eCallableData:
			traverseType( static_cast< ast::type::CallableData const & >( *type ).getDataType(), arrayDim, func );
			break;
		case ast::type::Kind::eHitAttribute:
			traverseType( static_cast< ast::type::HitAttribute const & >( *type ).getDataType(), arrayDim, func );
			break;
		case ast::type::Kind::ePointer:
			traverseType( static_cast< ast::type::Pointer const & >( *type ).getPointerType(), arrayDim, func );
			break;
		case ast::type::Kind::eGeometryInput:
			traverseType( static_cast< ast::type::ComputeInput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eGeometryOutput:
			traverseType( static_cast< ast::type::ComputeInput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTessellationInputPatch:
			traverseType( static_cast< ast::type::TessellationInputPatch const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTessellationOutputPatch:
			traverseType( static_cast< ast::type::TessellationOutputPatch const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTessellationControlInput:
			traverseType( static_cast< ast::type::TessellationControlInput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTessellationControlOutput:
			traverseType( static_cast< ast::type::TessellationControlOutput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTessellationEvaluationInput:
			traverseType( static_cast< ast::type::TessellationControlOutput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eFragmentInput:
			traverseType( static_cast< ast::type::FragmentInput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eComputeInput:
			traverseType( static_cast< ast::type::ComputeInput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eMeshVertexOutput:
			traverseType( static_cast< ast::type::MeshVertexOutput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eMeshPrimitiveOutput:
			traverseType( static_cast< ast::type::MeshPrimitiveOutput const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTaskPayloadNV:
			traverseType( static_cast< ast::type::TaskPayloadNV const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTaskPayload:
			traverseType( static_cast< ast::type::TaskPayload const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTaskPayloadInNV:
			traverseType( static_cast< ast::type::TaskPayloadInNV const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eTaskPayloadIn:
			traverseType( static_cast< ast::type::TaskPayloadIn const & >( *type ).getType(), arrayDim, func );
			break;
		case ast::type::Kind::eUniformBuffer:
			traverseType( static_cast< ast::type::UniformBuffer const & >( *type ).getDataType(), arrayDim, func );
			break;
		case ast::type::Kind::eStorageBuffer:
			traverseType( static_cast< ast::type::StorageBuffer const & >( *type ).getDataType(), arrayDim, func );
			break;
		case ast::type::Kind::eVoid:
		case ast::type::Kind::eUndefined:
			break;
		default:
			func( type, arrayDim );
			break;
		}
	}
}

#endif
