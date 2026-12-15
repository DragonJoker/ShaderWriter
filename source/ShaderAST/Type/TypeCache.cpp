/*
See LICENSE file in root folder
*/
#include "ShaderAST/Type/TypeCache.hpp"

#include "ShaderAST/Shader.hpp"
#include "ShaderAST/Type/TypeImage.hpp"
#include "ShaderAST/Type/TypeCombinedImage.hpp"
#include "ShaderAST/Type/TypeSampler.hpp"
#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::type
{
	//*************************************************************************

	TypePtr TypesCache::getUndefined()
	{
		return getBasicType( Kind::eUndefined );
	}

	TypePtr TypesCache::getVoid()
	{
		return getBasicType( Kind::eVoid );
	}

	TypePtr TypesCache::getBool()
	{
		return getBasicType( Kind::eBoolean );
	}

	TypePtr TypesCache::getBoolean()
	{
		return getBasicType( Kind::eBoolean );
	}

	TypePtr TypesCache::getInt8()
	{
		return getBasicType( Kind::eInt8 );
	}

	TypePtr TypesCache::getInt16()
	{
		return getBasicType( Kind::eInt16 );
	}

	TypePtr TypesCache::getInt32()
	{
		return getBasicType( Kind::eInt32 );
	}

	TypePtr TypesCache::getInt64()
	{
		return getBasicType( Kind::eInt64 );
	}

	TypePtr TypesCache::getUInt8()
	{
		return getBasicType( Kind::eUInt8 );
	}

	TypePtr TypesCache::getUInt16()
	{
		return getBasicType( Kind::eUInt16 );
	}

	TypePtr TypesCache::getUInt32()
	{
		return getBasicType( Kind::eUInt32 );
	}

	TypePtr TypesCache::getUInt64()
	{
		return getBasicType( Kind::eUInt64 );
	}

	TypePtr TypesCache::getHalf()
	{
		return getBasicType( Kind::eHalf );
	}

	TypePtr TypesCache::getFloat()
	{
		return getBasicType( Kind::eFloat );
	}

	TypePtr TypesCache::getDouble()
	{
		return getBasicType( Kind::eDouble );
	}

	TypePtr TypesCache::getVec2B()
	{
		return getBasicType( Kind::eVec2B );
	}

	TypePtr TypesCache::getVec3B()
	{
		return getBasicType( Kind::eVec3B );
	}

	TypePtr TypesCache::getVec4B()
	{
		return getBasicType( Kind::eVec4B );
	}

	TypePtr TypesCache::getVec2I8()
	{
		return getBasicType( Kind::eVec2I8 );
	}

	TypePtr TypesCache::getVec3I8()
	{
		return getBasicType( Kind::eVec3I8 );
	}

	TypePtr TypesCache::getVec4I8()
	{
		return getBasicType( Kind::eVec4I8 );
	}

	TypePtr TypesCache::getVec2I16()
	{
		return getBasicType( Kind::eVec2I16 );
	}

	TypePtr TypesCache::getVec3I16()
	{
		return getBasicType( Kind::eVec3I16 );
	}

	TypePtr TypesCache::getVec4I16()
	{
		return getBasicType( Kind::eVec4I16 );
	}

	TypePtr TypesCache::getVec2I32()
	{
		return getBasicType( Kind::eVec2I32 );
	}

	TypePtr TypesCache::getVec3I32()
	{
		return getBasicType( Kind::eVec3I32 );
	}

	TypePtr TypesCache::getVec4I32()
	{
		return getBasicType( Kind::eVec4I32 );
	}

	TypePtr TypesCache::getVec2I64()
	{
		return getBasicType( Kind::eVec2I64 );
	}

	TypePtr TypesCache::getVec3I64()
	{
		return getBasicType( Kind::eVec3I64 );
	}

	TypePtr TypesCache::getVec4I64()
	{
		return getBasicType( Kind::eVec4I64 );
	}

	TypePtr TypesCache::getVec2U8()
	{
		return getBasicType( Kind::eVec2U8 );
	}

	TypePtr TypesCache::getVec3U8()
	{
		return getBasicType( Kind::eVec3U8 );
	}

	TypePtr TypesCache::getVec4U8()
	{
		return getBasicType( Kind::eVec4U8 );
	}

	TypePtr TypesCache::getVec2U16()
	{
		return getBasicType( Kind::eVec2U16 );
	}

	TypePtr TypesCache::getVec3U16()
	{
		return getBasicType( Kind::eVec3U16 );
	}

	TypePtr TypesCache::getVec4U16()
	{
		return getBasicType( Kind::eVec4U16 );
	}

	TypePtr TypesCache::getVec2U32()
	{
		return getBasicType( Kind::eVec2U32 );
	}

	TypePtr TypesCache::getVec3U32()
	{
		return getBasicType( Kind::eVec3U32 );
	}

	TypePtr TypesCache::getVec4U32()
	{
		return getBasicType( Kind::eVec4U32 );
	}

	TypePtr TypesCache::getVec2U64()
	{
		return getBasicType( Kind::eVec2U64 );
	}

	TypePtr TypesCache::getVec3U64()
	{
		return getBasicType( Kind::eVec3U64 );
	}

	TypePtr TypesCache::getVec4U64()
	{
		return getBasicType( Kind::eVec4U64 );
	}

	TypePtr TypesCache::getVec2H()
	{
		return getBasicType( Kind::eVec2H );
	}

	TypePtr TypesCache::getVec4H()
	{
		return getBasicType( Kind::eVec4H );
	}

	TypePtr TypesCache::getVec2F()
	{
		return getBasicType( Kind::eVec2F );
	}

	TypePtr TypesCache::getVec3F()
	{
		return getBasicType( Kind::eVec3F );
	}

	TypePtr TypesCache::getVec4F()
	{
		return getBasicType( Kind::eVec4F );
	}

	TypePtr TypesCache::getVec2D()
	{
		return getBasicType( Kind::eVec2D );
	}

	TypePtr TypesCache::getVec3D()
	{
		return getBasicType( Kind::eVec3D );
	}

	TypePtr TypesCache::getVec4D()
	{
		return getBasicType( Kind::eVec4D );
	}

	TypePtr TypesCache::getMat2x2F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x2F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat2x3F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x3F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat2x4F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x4F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x2F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x2F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x3F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x3F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x4F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x4F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x2F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x2F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x3F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x3F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x4F( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x4F, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat2x2D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x2D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat2x3D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x3D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat2x4D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat2x4D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x2D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x2D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x3D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x3D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat3x4D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat3x4D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x2D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x2D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x3D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x3D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getMat4x4D( bool explicitLayout )
	{
		auto [result, hash] = m_basic.getType( Kind::eMat4x4D, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getBasicType( Kind kind, bool explicitLayout )
	{
		TypePtr result{};

		if ( kind == Kind::eUndefined
			|| isBasicType( kind ) )
		{
			auto [type, hash] = m_basic.getType( kind, explicitLayout );
			m_created.try_emplace( type, hash );
			result = type;
		}

		AST_Assert( result && "Unsupported Kind" );
		return result;
	}

	TypePtr TypesCache::getVec2Type( Kind kind )
	{
		kind = getVec2Kind( kind );
		return kind == Kind::eUndefined
			? nullptr
			: getBasicType( kind );
	}

	TypePtr TypesCache::getVec3Type( Kind kind )
	{
		kind = getVec3Kind( kind );
		return kind == Kind::eUndefined
			? nullptr
			: getBasicType( kind );
	}

	TypePtr TypesCache::getVec4Type( Kind kind )
	{
		kind = getVec4Kind( kind );
		return kind == Kind::eUndefined
			? nullptr
			: getBasicType( kind );
	}

	Kind TypesCache::getVec2Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eBoolean:
			result = Kind::eVec2B;
			break;
		case Kind::eInt8:
			result = Kind::eVec2I8;
			break;
		case Kind::eInt16:
			result = Kind::eVec2I16;
			break;
		case Kind::eInt32:
			result = Kind::eVec2I32;
			break;
		case Kind::eInt64:
			result = Kind::eVec2I64;
			break;
		case Kind::eUInt8:
			result = Kind::eVec2U8;
			break;
		case Kind::eUInt16:
			result = Kind::eVec2U16;
			break;
		case Kind::eUInt32:
			result = Kind::eVec2U32;
			break;
		case Kind::eUInt64:
			result = Kind::eVec2U64;
			break;
		case Kind::eHalf:
			result = Kind::eVec2H;
			break;
		case Kind::eFloat:
			result = Kind::eVec2F;
			break;
		case Kind::eDouble:
			result = Kind::eVec2D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	Kind TypesCache::getVec3Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eBoolean:
			result = Kind::eVec3B;
			break;
		case Kind::eInt8:
			result = Kind::eVec3I8;
			break;
		case Kind::eInt16:
			result = Kind::eVec3I16;
			break;
		case Kind::eInt32:
			result = Kind::eVec3I32;
			break;
		case Kind::eInt64:
			result = Kind::eVec3I64;
			break;
		case Kind::eUInt8:
			result = Kind::eVec3U8;
			break;
		case Kind::eUInt16:
			result = Kind::eVec3U16;
			break;
		case Kind::eUInt32:
			result = Kind::eVec3U32;
			break;
		case Kind::eUInt64:
			result = Kind::eVec3U64;
			break;
		case Kind::eFloat:
			result = Kind::eVec3F;
			break;
		case Kind::eDouble:
			result = Kind::eVec3D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	Kind TypesCache::getVec4Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eBoolean:
			result = Kind::eVec4B;
			break;
		case Kind::eInt8:
			result = Kind::eVec4I8;
			break;
		case Kind::eInt16:
			result = Kind::eVec4I16;
			break;
		case Kind::eInt32:
			result = Kind::eVec4I32;
			break;
		case Kind::eInt64:
			result = Kind::eVec4I64;
			break;
		case Kind::eUInt8:
			result = Kind::eVec4U8;
			break;
		case Kind::eUInt16:
			result = Kind::eVec4U16;
			break;
		case Kind::eUInt32:
			result = Kind::eVec4U32;
			break;
		case Kind::eUInt64:
			result = Kind::eVec4U64;
			break;
		case Kind::eHalf:
			result = Kind::eVec4H;
			break;
		case Kind::eFloat:
			result = Kind::eVec4F;
			break;
		case Kind::eDouble:
			result = Kind::eVec4D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	Kind TypesCache::getMat2Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eVec2F:
			result = Kind::eMat2x2F;
			break;
		case Kind::eVec2D:
			result = Kind::eMat2x2D;
			break;
		case Kind::eVec3F:
			result = Kind::eMat2x3F;
			break;
		case Kind::eVec3D:
			result = Kind::eMat2x3D;
			break;
		case Kind::eVec4F:
			result = Kind::eMat2x4F;
			break;
		case Kind::eVec4D:
			result = Kind::eMat2x4D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	Kind TypesCache::getMat3Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eVec2F:
			result = Kind::eMat3x2F;
			break;
		case Kind::eVec2D:
			result = Kind::eMat3x2D;
			break;
		case Kind::eVec3F:
			result = Kind::eMat3x3F;
			break;
		case Kind::eVec3D:
			result = Kind::eMat3x3D;
			break;
		case Kind::eVec4F:
			result = Kind::eMat3x4F;
			break;
		case Kind::eVec4D:
			result = Kind::eMat3x4D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	Kind TypesCache::getMat4Kind( Kind kind )const
	{
		Kind result{ Kind::eUndefined };

		switch ( kind )
		{
		case Kind::eVec2F:
			result = Kind::eMat4x2F;
			break;
		case Kind::eVec2D:
			result = Kind::eMat4x2D;
			break;
		case Kind::eVec3F:
			result = Kind::eMat4x3F;
			break;
		case Kind::eVec3D:
			result = Kind::eMat4x3D;
			break;
		case Kind::eVec4F:
			result = Kind::eMat4x4F;
			break;
		case Kind::eVec4D:
			result = Kind::eMat4x4D;
			break;
		default:
			break;
		}

		AST_Assert( result != Kind::eUndefined && "Unsupported component type" );
		return result;
	}

	TypePtr TypesCache::getVector( Kind kind, uint32_t count )
	{
		AST_Assert( isScalarType( kind ) );
		TypePtr result{};

		switch ( count )
		{
		case 1:
			result = getBasicType( kind );
			break;
		case 2:
			result = getVec2Type( kind );
			break;
		case 3:
			result = getVec3Type( kind );
			break;
		case 4:
			result = getVec4Type( kind );
			break;
		default:
			break;
		}

		AST_Assert( result && "Unsupported component type" );
		return result;
	}

	ComputeInputPtr TypesCache::getComputeInput( TypePtr type
		, uint32_t localSizeX
		, uint32_t localSizeY
		, uint32_t localSizeZ )
	{
		auto [result, hash] = m_compute.getType( type, localSizeX, localSizeY, localSizeZ );
		m_created.try_emplace( result, hash );
		return result;
	}

	FragmentInputPtr TypesCache::getFragmentInput( TypePtr type
		, FragmentOrigin origin
		, FragmentCenter center
		, InvocationOrdering ordering )
	{
		auto [result, hash] = m_fragment.getType( type, origin, center, ordering );
		m_created.try_emplace( result, hash );
		return result;
	}

	GeometryInputPtr TypesCache::getGeometryInput( TypePtr type
		, InputLayout layout )
	{
		auto [result, hash] = m_geometryInput.getType( type, layout );
		m_created.try_emplace( result, hash );
		return result;
	}

	GeometryOutputPtr TypesCache::getGeometryOutput( TypePtr type
		, OutputLayout layout
		, uint32_t count )
	{
		auto [result, hash] = m_geometryOutput.getType( type, layout, count );
		m_created.try_emplace( result, hash );
		return result;
	}

	TessellationOutputPatchPtr TypesCache::getTessellationOutputPatch( TypePtr type, uint32_t location )
	{
		auto [result, hash] = m_tessellationOutputPatch.getType( type, location );
		m_created.try_emplace( result, hash );
		return result;
	}

	TessellationControlInputPtr TypesCache::getTessellationControlInput( TypePtr type, uint32_t inputVertices )
	{
		auto [result, hash] = m_tessellationControlInput.getType( type, inputVertices );
		m_created.try_emplace( result, hash );
		return result;
	}

	TessellationControlOutputPtr TypesCache::getTessellationControlOutput( TypePtr type
		, PatchDomain domain
		, Partitioning partitioning
		, OutputTopology topology
		, PrimitiveOrdering order
		, uint32_t outputVertices )
	{
		auto [result, hash] = m_tessellationControlOutput.getType( type, domain, partitioning, topology, order, outputVertices );
		m_created.try_emplace( result, hash );
		return result;
	}

	TessellationInputPatchPtr TypesCache::getTessellationInputPatch( TypePtr type, PatchDomain domain, uint32_t location )
	{
		auto [result, hash] = m_tessellationInputPatch.getType( type, domain, location );
		m_created.try_emplace( result, hash );
		return result;
	}

	TessellationEvaluationInputPtr TypesCache::getTessellationEvaluationInput( TypePtr type
		, PatchDomain domain
		, Partitioning partitioning
		, PrimitiveOrdering order
		, uint32_t inputVertices )
	{
		auto [result, hash] = m_tessellationEvaluationInput.getType( type, domain, partitioning, order, inputVertices );
		m_created.try_emplace( result, hash );
		return result;
	}

	MeshPrimitiveOutputPtr TypesCache::getMeshPrimitiveOutput( TypePtr type
		, OutputTopology topology
		, uint32_t maxPrimitives )
	{
		auto [result, hash] = m_meshPrimitiveOutput.getType( type, topology, maxPrimitives );
		m_created.try_emplace( result, hash );
		return result;
	}

	MeshVertexOutputPtr TypesCache::getMeshVertexOutput( TypePtr type
		, uint32_t maxVertices )
	{
		auto [result, hash] = m_meshVertexOutput.getType( type, maxVertices );
		m_created.try_emplace( result, hash );
		return result;
	}

	TaskPayloadInPtr TypesCache::getTaskPayloadIn( TypePtr type )
	{
		auto [result, hash] = m_taskPayloadIn.getType( type );
		m_created.try_emplace( result, hash );
		return result;
	}

	TaskPayloadInNVPtr TypesCache::getTaskPayloadInNV( TypePtr type )
	{
		auto [result, hash] = m_taskPayloadInNV.getType( type );
		m_created.try_emplace( result, hash );
		return result;
	}

	TaskPayloadPtr TypesCache::getTaskPayload( TypePtr type )
	{
		auto [result, hash] = m_taskPayload.getType( type );
		m_created.try_emplace( result, hash );
		return result;
	}

	TaskPayloadNVPtr TypesCache::getTaskPayloadNV( TypePtr type )
	{
		auto [result, hash] = m_taskPayloadNV.getType( type );
		m_created.try_emplace( result, hash );
		return result;
	}

	AccelerationStructurePtr TypesCache::getAccelerationStructure()
	{
		size_t hash = std::hash< size_t >{}( size_t( ast::type::Kind::eAccelerationStructure ) );
		m_created.try_emplace( m_accelerationStructure.get(), hash);
		return m_accelerationStructure.get();
	}

	RayQueryPtr TypesCache::getRayQuery( uint32_t baseFlags )
	{
		auto [result, hash] = m_rayQueries.getType( baseFlags );
		m_created.try_emplace( result, hash );
		return result;
	}

	HitAttributePtr TypesCache::getHitAttribute( TypePtr dataType )
	{
		auto [result, hash] = m_hitAttribute.getType( dataType );
		m_created.try_emplace( result, hash );
		return result;
	}

	RayPayloadPtr TypesCache::getRayPayload( TypePtr dataType, uint32_t location )
	{
		auto [result, hash] = m_rayPayload.getType( dataType, location );
		m_created.try_emplace( result, hash );
		return result;
	}

	CallableDataPtr TypesCache::getCallableData( TypePtr dataType, uint32_t location )
	{
		auto [result, hash] = m_callableData.getType( dataType, location );
		m_created.try_emplace( result, hash );
		return result;
	}

	RayDescPtr TypesCache::getRayDesc()
	{
		size_t hash = std::hash< size_t >{}( size_t( ast::type::Kind::eRayDesc ) );
		m_created.try_emplace( m_rayDesc.get(), hash );
		return m_rayDesc.get();
	}

	ImagePtr TypesCache::getImage( ImageConfiguration const & config )
	{
		auto [result, hash] = m_image.getType( config );
		m_created.try_emplace( result, hash );
		return result;
	}

	SampledImagePtr TypesCache::getSampledImage( ImageConfiguration const & config
		, Trinary comparison )
	{
		auto [result, hash] = m_sampledImage.getType( config, comparison );
		m_created.try_emplace( result, hash );
		return result;
	}

	CombinedImagePtr TypesCache::getCombinedImage( ImageConfiguration const & config
		, bool isComparison )
	{
		auto [result, hash] = m_combinedImage.getType( config, isComparison );
		m_created.try_emplace( result, hash );
		return result;
	}

	SamplerPtr TypesCache::getSampler( bool comparison )
	{
		auto [result, hash] = m_sampler.getType( comparison );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getSampledType( ImageFormat format )
	{
		TypePtr result{};

		switch ( format )
		{
		case ImageFormat::eRgbaTypeless:
			result = getBasicType( sampledTypeT< ImageFormat::eRgbaTypeless > );
			break;
		case ImageFormat::eRgTypeless:
			result = getBasicType( sampledTypeT< ImageFormat::eRgTypeless > );
			break;
		case ImageFormat::eRTypeless:
			result = getBasicType( sampledTypeT< ImageFormat::eRTypeless > );
			break;
		case ImageFormat::eRgba32f:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba32f > );
			break;
		case ImageFormat::eRgba16f:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba16f > );
			break;
		case ImageFormat::eRg32f:
			result = getBasicType( sampledTypeT< ImageFormat::eRg32f > );
			break;
		case ImageFormat::eRg16f:
			result = getBasicType( sampledTypeT< ImageFormat::eRg16f > );
			break;
		case ImageFormat::eR32f:
			result = getBasicType( sampledTypeT< ImageFormat::eR32f > );
			break;
		case ImageFormat::eR16f:
			result = getBasicType( sampledTypeT< ImageFormat::eR16f > );
			break;
		case ImageFormat::eR11fG11fB10f:
			result = getBasicType( sampledTypeT< ImageFormat::eR11fG11fB10f > );
			break;
		case ImageFormat::eRgba32i:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba32i > );
			break;
		case ImageFormat::eRgba16i:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba16i > );
			break;
		case ImageFormat::eRgba8i:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba8i > );
			break;
		case ImageFormat::eRg32i:
			result = getBasicType( sampledTypeT< ImageFormat::eRg32i > );
			break;
		case ImageFormat::eRg16i:
			result = getBasicType( sampledTypeT< ImageFormat::eRg16i > );
			break;
		case ImageFormat::eRg8i:
			result = getBasicType( sampledTypeT< ImageFormat::eRg8i > );
			break;
		case ImageFormat::eR32i:
			result = getBasicType( sampledTypeT< ImageFormat::eR32i > );
			break;
		case ImageFormat::eR16i:
			result = getBasicType( sampledTypeT< ImageFormat::eR16i > );
			break;
		case ImageFormat::eR8i:
			result = getBasicType( sampledTypeT< ImageFormat::eR8i > );
			break;
		case ImageFormat::eRgba32u:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba32u > );
			break;
		case ImageFormat::eRgba16u:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba16u > );
			break;
		case ImageFormat::eRgba8u:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba8u > );
			break;
		case ImageFormat::eRg32u:
			result = getBasicType( sampledTypeT< ImageFormat::eRg32u > );
			break;
		case ImageFormat::eRg16u:
			result = getBasicType( sampledTypeT< ImageFormat::eRg16u > );
			break;
		case ImageFormat::eRg8u:
			result = getBasicType( sampledTypeT< ImageFormat::eRg8u > );
			break;
		case ImageFormat::eR32u:
			result = getBasicType( sampledTypeT< ImageFormat::eR32u > );
			break;
		case ImageFormat::eR16u:
			result = getBasicType( sampledTypeT< ImageFormat::eR16u > );
			break;
		case ImageFormat::eR8u:
			result = getBasicType( sampledTypeT< ImageFormat::eR8u > );
			break;
		case ImageFormat::eRgb10A2u:
			result = getBasicType( sampledTypeT< ImageFormat::eRgb10A2u > );
			break;
		case ImageFormat::eRgba16Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba16Snorm > );
			break;
		case ImageFormat::eRgba8Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba8Snorm > );
			break;
		case ImageFormat::eRg16Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRg16Snorm > );
			break;
		case ImageFormat::eRg8Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRg8Snorm > );
			break;
		case ImageFormat::eR16Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eR16Snorm > );
			break;
		case ImageFormat::eR8Snorm:
			result = getBasicType( sampledTypeT< ImageFormat::eR8Snorm > );
			break;
		case ImageFormat::eRgba16Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba16Unorm > );
			break;
		case ImageFormat::eRgba8Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRgba8Unorm > );
			break;
		case ImageFormat::eRg16Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRg16Unorm > );
			break;
		case ImageFormat::eRg8Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRg8Unorm > );
			break;
		case ImageFormat::eR16Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eR16Unorm > );
			break;
		case ImageFormat::eR8Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eR8Unorm > );
			break;
		case ImageFormat::eRgb10A2Unorm:
			result = getBasicType( sampledTypeT< ImageFormat::eRgb10A2Unorm > );
			break;
		default:
			break;
		}

		AST_Assert( result && "getSampledType: Unsupported ImageFormat" );
		return result;
	}

	TypePtr TypesCache::getTexelType( ImageFormat format )
	{
		TypePtr result{};

		switch ( format )
		{
		case ImageFormat::eRgbaTypeless:
			result = getBasicType( texelTypeT< ImageFormat::eRgbaTypeless > );
			break;
		case ImageFormat::eRgTypeless:
			result = getBasicType( texelTypeT< ImageFormat::eRgTypeless > );
			break;
		case ImageFormat::eRTypeless:
			result = getBasicType( texelTypeT< ImageFormat::eRTypeless > );
			break;
		case ImageFormat::eRgba32f:
			result = getBasicType( texelTypeT< ImageFormat::eRgba32f > );
			break;
		case ImageFormat::eRgba16f:
			result = getBasicType( texelTypeT< ImageFormat::eRgba16f > );
			break;
		case ImageFormat::eRg32f:
			result = getBasicType( texelTypeT< ImageFormat::eRg32f > );
			break;
		case ImageFormat::eRg16f:
			result = getBasicType( texelTypeT< ImageFormat::eRg16f > );
			break;
		case ImageFormat::eR32f:
			result = getBasicType( texelTypeT< ImageFormat::eR32f > );
			break;
		case ImageFormat::eR16f:
			result = getBasicType( texelTypeT< ImageFormat::eR16f > );
			break;
		case ImageFormat::eR11fG11fB10f:
			result = getBasicType( texelTypeT< ImageFormat::eR11fG11fB10f > );
			break;
		case ImageFormat::eRgba32i:
			result = getBasicType( texelTypeT< ImageFormat::eRgba32i > );
			break;
		case ImageFormat::eRgba16i:
			result = getBasicType( texelTypeT< ImageFormat::eRgba16i > );
			break;
		case ImageFormat::eRgba8i:
			result = getBasicType( texelTypeT< ImageFormat::eRgba8i > );
			break;
		case ImageFormat::eRg32i:
			result = getBasicType( texelTypeT< ImageFormat::eRg32i > );
			break;
		case ImageFormat::eRg16i:
			result = getBasicType( texelTypeT< ImageFormat::eRg16i > );
			break;
		case ImageFormat::eRg8i:
			result = getBasicType( texelTypeT< ImageFormat::eRg8i > );
			break;
		case ImageFormat::eR32i:
			result = getBasicType( texelTypeT< ImageFormat::eR32i > );
			break;
		case ImageFormat::eR16i:
			result = getBasicType( texelTypeT< ImageFormat::eR16i > );
			break;
		case ImageFormat::eR8i:
			result = getBasicType( texelTypeT< ImageFormat::eR8i > );
			break;
		case ImageFormat::eRgba32u:
			result = getBasicType( texelTypeT< ImageFormat::eRgba32u > );
			break;
		case ImageFormat::eRgba16u:
			result = getBasicType( texelTypeT< ImageFormat::eRgba16u > );
			break;
		case ImageFormat::eRgba8u:
			result = getBasicType( texelTypeT< ImageFormat::eRgba8u > );
			break;
		case ImageFormat::eRg32u:
			result = getBasicType( texelTypeT< ImageFormat::eRg32u > );
			break;
		case ImageFormat::eRg16u:
			result = getBasicType( texelTypeT< ImageFormat::eRg16u > );
			break;
		case ImageFormat::eRg8u:
			result = getBasicType( texelTypeT< ImageFormat::eRg8u > );
			break;
		case ImageFormat::eR32u:
			result = getBasicType( texelTypeT< ImageFormat::eR32u > );
			break;
		case ImageFormat::eR16u:
			result = getBasicType( texelTypeT< ImageFormat::eR16u > );
			break;
		case ImageFormat::eR8u:
			result = getBasicType( texelTypeT< ImageFormat::eR8u > );
			break;
		case ImageFormat::eRgb10A2u:
			result = getBasicType( texelTypeT< ImageFormat::eRgb10A2u > );
			break;
		case ImageFormat::eRgba16Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eRgba16Snorm > );
			break;
		case ImageFormat::eRgba8Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eRgba8Snorm > );
			break;
		case ImageFormat::eRg16Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eRg16Snorm > );
			break;
		case ImageFormat::eRg8Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eRg8Snorm > );
			break;
		case ImageFormat::eR16Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eR16Snorm > );
			break;
		case ImageFormat::eR8Snorm:
			result = getBasicType( texelTypeT< ImageFormat::eR8Snorm > );
			break;
		case ImageFormat::eRgba16Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eRgba16Unorm > );
			break;
		case ImageFormat::eRgba8Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eRgba8Unorm > );
			break;
		case ImageFormat::eRg16Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eRg16Unorm > );
			break;
		case ImageFormat::eRg8Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eRg8Unorm > );
			break;
		case ImageFormat::eR16Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eR16Unorm > );
			break;
		case ImageFormat::eR8Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eR8Unorm > );
			break;
		case ImageFormat::eRgb10A2Unorm:
			result = getBasicType( texelTypeT< ImageFormat::eRgb10A2Unorm > );
			break;
		default:
			break;
		}

		AST_Assert( result && "getTexelType: Unsupported ImageFormat" );
		return result;
	}

	FunctionPtr TypesCache::getFunction( TypePtr returnType
		, var::VariableList parameters )
	{
		auto [result, hash] = m_function.getType( std::move( returnType )
			, std::move( parameters ) );
		m_created.try_emplace( result, hash );
		return result;
	}

	BaseStructPtr TypesCache::getStruct( MemoryLayout layout
		, std::string const & name
		, bool explicitLayout )
	{
		auto [result, hash] = m_struct.getType( layout, name, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	IOStructPtr TypesCache::getIOStruct( std::string const & name
		, ast::EntryPoint entryPoint
		, var::Flag flag )
	{
		return getIOStruct( name, entryPoint, MemoryLayout::eC, flag );
	}

	IOStructPtr TypesCache::getIOStruct( std::string const & name
		, ast::EntryPoint entryPoint
		, ast::type::MemoryLayout layout
		, var::Flag flag
		, bool explicitLayout )
	{
		if ( !hasFlag( uint64_t( flag ), var::Flag::eShaderInput )
			&& !hasFlag( uint64_t( flag ), var::Flag::eShaderOutput )
			&& !hasFlag( uint64_t( flag ), var::Flag::ePatchOutput )
			&& !hasFlag( uint64_t( flag ), var::Flag::ePatchInput )
			&& !hasFlag( uint64_t( flag ), var::Flag::ePerTask )
			&& !hasFlag( uint64_t( flag ), var::Flag::ePerTaskNV ) )
		{
			throw Exception{ "Non I/O structure." };
		}

		if ( hasFlag( uint64_t( flag ), var::Flag::eShaderInput ) || hasFlag( uint64_t( flag ), var::Flag::ePatchInput ) )
		{
			auto [result, hash] = m_inputStruct.getType( layout, name, entryPoint, flag, explicitLayout );
				m_created.try_emplace( result, hash );
				return result;
		}

		auto [result, hash] = m_outputStruct.getType( layout, name, entryPoint, flag, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	ArrayPtr TypesCache::getArray( TypePtr type
		, uint32_t arraySize
		, bool explicitLayout )
	{
		auto [result, hash] = m_array.getType( type, arraySize, explicitLayout );
		m_created.try_emplace( result, hash );
		return result;
	}

	StorageBufferPtr TypesCache::getStorageBuffer( std::string const & name, MemoryLayout layout, bool isArray )
	{
		auto [result, hash] = m_storageBuffers.getType( name, layout, isArray );
		m_created.try_emplace( result, hash );
		return result;
	}

	UniformBufferPtr TypesCache::getUniformBuffer( std::string const & name, MemoryLayout layout )
	{
		auto [result, hash] = m_uniformBuffers.getType( name, layout );
		m_created.try_emplace( result, hash );
		return result;
	}

	Type const * TypesCache::getNonMemberType( TypePtr type )const
	{
		return type->getNonMemberType();
	}

	TypePtr TypesCache::getMemberType( TypePtr type, Struct & parent, uint32_t memberIndex )
	{
		if ( type->getKind() == Kind::eArray )
			return getMemberType( static_cast< Array * >( type ), parent, memberIndex );
		if ( type->getKind() == Kind::eStruct )
			return getMemberType( static_cast< Struct * >( type ), parent, memberIndex );
		auto [result, hash] = m_member.getType( type, &parent, memberIndex );
		m_created.try_emplace( result, hash );
		return result;
	}

	ArrayPtr TypesCache::getMemberType( ArrayPtr type, Struct & parent, uint32_t memberIndex )
	{
		auto [result, hash] = m_member.registerTypeT< Array >( type, &parent, memberIndex
			, &parent, memberIndex, type->getType(), type );
		m_created.try_emplace( result, hash );
		return static_cast< ArrayPtr >( result );
	}

	StructPtr TypesCache::getMemberType( StructPtr type, Struct & parent, uint32_t memberIndex )
	{
		auto [result, hash] = m_member.tryAddType( type, &parent, memberIndex
			, std::unique_ptr< Struct >{ new Struct{ *this, parent, memberIndex, type } } );
		m_created.try_emplace( result, hash );
		return static_cast< StructPtr >( result );
	}

	TypePtr TypesCache::getExplicitLayoutType( TypePtr type )
	{
		if ( type->getKind() == Kind::eArray )
			return getExplicitLayoutType( static_cast< Array * >( type ) );
		if ( type->getKind() == Kind::eStruct )
		{
			auto structType = static_cast< Struct * >( type );
			return structType->isIOStruct()
				? static_cast< TypePtr >( getExplicitLayoutType( static_cast< IOStructPtr >( type ) ) )
				: static_cast< TypePtr >( getExplicitLayoutType( static_cast< BaseStructPtr >( type ) ) );
		}
		if ( isBasicType( type ) )
			return getBasicType( type->getKind(), true );
		return type;
	}

	ArrayPtr TypesCache::getExplicitLayoutType( ArrayPtr type )
	{
		auto elementType = getExplicitLayoutType( type->getType() );
		return getArray( elementType, type->getArraySize(), true );
	}

	BaseStructPtr TypesCache::getExplicitLayoutType( BaseStructPtr type )
	{
		auto result = getStruct( type->getMemoryLayout(), type->getName(), true );

		if ( result->empty() )
		{
			for ( auto mbr : *type )
			{
				if ( mbr.builtin != Builtin::eNone )
					result->declMember( mbr.builtin, getNonArrayKind( mbr.type ), getArraySize( mbr.type ) );
				else
					result->declMember( mbr.name, getExplicitLayoutType( getNonArrayType( mbr.type ) ), getArraySize( mbr.type ) );
			}
		}

		return result;
	}

	IOStructPtr TypesCache::getExplicitLayoutType( IOStructPtr type )
	{
		auto result = getIOStruct( type->getName(), type->getEntryPoint(), type->getMemoryLayout(), var::Flag( type->getFlag() ), true );

		if ( result->empty() )
		{
			for ( auto mbr : *type )
			{
				if ( mbr.builtin != Builtin::eNone )
					result->declMember( mbr.builtin, getNonArrayKind( mbr.type ), getArraySize( mbr.type ) );
				else
					result->declMember( mbr.name, getExplicitLayoutType( getNonArrayType( mbr.type ) ), getArraySize( mbr.type ), mbr.location );
			}
		}

		return result;
	}

	TypePtr TypesCache::getNonExplicitLayoutType( TypePtr type )
	{
		if ( type->getKind() == Kind::eArray )
			return getNonExplicitLayoutType( static_cast< Array * >( type ) );
		if ( type->getKind() == Kind::eStruct )
		{
			auto structType = static_cast< Struct * >( type );
			return structType->isIOStruct()
				? static_cast< TypePtr >( getNonExplicitLayoutType( static_cast< IOStructPtr >( type ) ) )
				: static_cast< TypePtr >( getNonExplicitLayoutType( static_cast< BaseStructPtr >( type ) ) );
		}
		if (isBasicType( type ))
			return getBasicType( type->getKind(), false );
		return type;
	}

	ArrayPtr TypesCache::getNonExplicitLayoutType( ArrayPtr type )
	{
		auto elementType = getNonExplicitLayoutType( type->getType() );
		return getArray( elementType, type->getArraySize(), false );
	}

	BaseStructPtr TypesCache::getNonExplicitLayoutType( BaseStructPtr type )
	{
		auto result = getStruct( type->getMemoryLayout(), type->getName(), false );

		if ( result->empty() )
		{
			for ( auto mbr : *type )
			{
				if ( mbr.builtin != Builtin::eNone )
					result->declMember( mbr.builtin, mbr.type->getKind(), getArraySize( mbr.type ) );
				else
					result->declMember( mbr.name, getNonExplicitLayoutType( mbr.type ), getArraySize( mbr.type ) );
			}
		}

		return result;
	}

	IOStructPtr TypesCache::getNonExplicitLayoutType( IOStructPtr type )
	{
		auto result = getIOStruct( type->getName(), type->getEntryPoint(), type->getMemoryLayout(), var::Flag( type->getFlag() ) );

		if ( result->empty() )
		{
			for ( auto mbr : *type )
			{
				if ( mbr.builtin != Builtin::eNone )
					result->declMember( mbr.builtin, mbr.type->getKind(), getArraySize( mbr.type ) );
				else
					result->declMember( mbr.name, getNonExplicitLayoutType( mbr.type ), getArraySize( mbr.type ) );
			}
		}

		return result;
	}

	TypePtr TypesCache::getPointerType( TypePtr pointerType, Storage storage )
	{
		auto [result, hash] = m_pointer.getType( pointerType, storage, false );
		m_created.try_emplace( result, hash );
		return result;
	}

	TypePtr TypesCache::getForwardPointerType( TypePtr pointerType, Storage storage )
	{
		auto [result, hash] = m_pointer.getType( pointerType, storage, true );
		m_created.try_emplace( result, hash );
		return result;
	}

	size_t TypesCache::getTypeHash( Type const & type )const
	{
		auto it = m_created.find( &type );
		return it == m_created.end() ? 0u : it->second;
	}

	//*************************************************************************
}
