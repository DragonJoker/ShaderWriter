/*
See LICENSE file in root folder
*/
#ifndef ___AST_Type_H___
#define ___AST_Type_H___
#pragma once

#include "ShaderAST/ShaderASTPrerequisites.hpp"
#include "ShaderAST/Visitors/Hash.hpp"

namespace ast::type
{
	static uint32_t constexpr NotMember = ~0u;//!< Member index value for non member types.
	/**
	*\brief
	*	Enumerates the kinds of types handled by the AST.
	*\remarks
	*	Values commented with "extension enabling" are subjected to the enabling of the matching shader extension.
	*/
	enum class Kind
		: uint8_t
	{
		eUndefined,
		eVoid,
		eBoolean,
		eInt8,//!< Submitted to extension enabling.
		eInt16,//!< Submitted to extension enabling.
		eInt32,
		eInt64,//!< Submitted to extension enabling.
		eUInt8,//!< Submitted to extension enabling.
		eUInt16,//!< Submitted to extension enabling.
		eUInt32,
		eUInt64,//!< Submitted to extension enabling.
		eHalf,//!< Submitted to extension enabling.
		eFloat,
		eDouble,
		eVec2B,
		eVec3B,
		eVec4B,
		eVec2I8,//!< Submitted to extension enabling.
		eVec3I8,//!< Submitted to extension enabling.
		eVec4I8,//!< Submitted to extension enabling.
		eVec2I16,//!< Submitted to extension enabling.
		eVec3I16,//!< Submitted to extension enabling.
		eVec4I16,//!< Submitted to extension enabling.
		eVec2I32,
		eVec3I32,
		eVec4I32,
		eVec2I64,//!< Submitted to extension enabling.
		eVec3I64,//!< Submitted to extension enabling.
		eVec4I64,//!< Submitted to extension enabling.
		eVec2U8,//!< Submitted to extension enabling.
		eVec3U8,//!< Submitted to extension enabling.
		eVec4U8,//!< Submitted to extension enabling.
		eVec2U16,//!< Submitted to extension enabling.
		eVec3U16,//!< Submitted to extension enabling.
		eVec4U16,//!< Submitted to extension enabling.
		eVec2U32,
		eVec3U32,
		eVec4U32,
		eVec2U64,//!< Submitted to extension enabling.
		eVec3U64,//!< Submitted to extension enabling.
		eVec4U64,//!< Submitted to extension enabling.
		eVec2H,//!< Submitted to extension enabling.
		eVec4H,//!< Submitted to extension enabling.
		eVec2F,
		eVec3F,
		eVec4F,
		eVec2D,
		eVec3D,
		eVec4D,
		eMat2x2F,
		eMat2x3F,
		eMat2x4F,
		eMat3x2F,
		eMat3x3F,
		eMat3x4F,
		eMat4x2F,
		eMat4x3F,
		eMat4x4F,
		eMat2x2D,
		eMat2x3D,
		eMat2x4D,
		eMat3x2D,
		eMat3x3D,
		eMat3x4D,
		eMat4x2D,
		eMat4x3D,
		eMat4x4D,
		eBasicTypesMax = eMat4x4D,//!< Last basic (scalar, vector, matrix) type kind.
		eArray,
		eFunction,
		eStruct,
		eSampler,
		eImage,
		eCombinedImage,
		eSampledImage,
		eAccelerationStructure,//!< Subjected to extension enabling.
		eRayPayload,//!< Subjected to extension enabling.
		eCallableData,//!< Subjected to extension enabling.
		eHitAttribute,//!< Subjected to extension enabling.
		eRayDesc,//!< Subjected to extension enabling.
		eRayQuery,//!< Subjected to extension enabling.
		ePointer,
		eGeometryInput,
		eGeometryOutput,
		eTessellationInputPatch,
		eTessellationOutputPatch,
		eTessellationControlInput,
		eTessellationControlOutput,
		eTessellationEvaluationInput,
		eFragmentInput,
		eComputeInput,
		eMeshVertexOutput,
		eMeshPrimitiveOutput,
		eTaskPayloadNV,
		eTaskPayload,
		eTaskPayloadInNV,
		eTaskPayloadIn,
		eStorageBuffer,
		eUniformBuffer,
		eCount,//!< Number of distinct kinds.
		eInt = eInt32,
		eUInt = eUInt32,
		eVec2I = eVec2I32,
		eVec3I = eVec3I32,
		eVec4I = eVec4I32,
		eVec2U = eVec2U32,
		eVec3U = eVec3U32,
		eVec4U = eVec4U32,
		eMin = eUndefined,
		eMax = eArray,
	};

	/**
	*\brief
	*	Storage classes, matching SPIR-V StorageClass values.
	*/
	enum class Storage
	{
		eUniformConstant = 0,
		eInput = 1,
		eUniform = 2,
		eOutput = 3,
		eWorkgroup = 4,
		eCrossWorkgroup = 5,
		ePrivate = 6,
		eFunction = 7,
		eGeneric = 8,
		ePushConstant = 9,
		eAtomicCounter = 10,
		eImage = 11,
		eStorageBuffer = 12,
		eCallableData = 5328,
		eIncomingCallableData = 5329,
		eRayPayload = 5338,
		eHitAttribute = 5339,
		eIncomingRayPayload = 5342,
		eShaderRecordBuffer = 5343,
		ePhysicalStorageBuffer = 5349,
		eTaskPayloadWorkgroup = 5402,
		eCodeSection = 5605,
		eMax = 0x7fffffff,
	};

	/**
	*\brief
	*	Memory semantics flags, matching SPIR-V MemorySemantics values.
	*/
	enum class MemorySemanticsMask : uint32_t
	{
		eNone = 0,
		eAcquire = 0x00000002,
		eRelease = 0x00000004,
		eAcquireRelease = 0x00000008,
		eSequentiallyConsistent = 0x00000010,
		eUniformMemory = 0x00000040,
		eSubgroupMemory = 0x00000080,
		eWorkgroupMemory = 0x00000100,
		eCrossWorkgroupMemory = 0x00000200,
		eAtomicCounterMemory = 0x00000400,
		eImageMemory = 0x00000800,
		eOutputMemory = 0x00001000,
		eMakeAvailable = 0x00002000,
		eMakeVisible = 0x00004000,
		eVolatile = 0x00008000,
	};

	/**
	*\brief
	*	Execution and memory scopes, matching SPIR-V Scope values.
	*/
	enum class Scope : uint32_t
	{
		eCrossDevice = 0,
		eDevice = 1,
		eWorkgroup = 2,
		eSubgroup = 3,
		eInvocation = 4,
		eQueueFamily = 5,
		eShaderCall = 6,
	};

	/**
	*\brief
	*	Combination of MemorySemanticsMask flags.
	*/
	struct MemorySemantics
	{
		/**
		*\brief
		*	Default constructor, no flag set.
		*/
		constexpr MemorySemantics()noexcept = default;

		/**
		*\brief
		*	Constructor from a single flag.
		*\param[in] v
		*	The flag.
		*/
		explicit constexpr MemorySemantics( MemorySemanticsMask v )noexcept
			: value{ uint32_t( v ) }
		{
		}

		/**
		*\brief
		*	Constructor from a raw value.
		*\param[in] v
		*	The flags combination.
		*/
		explicit constexpr MemorySemantics( unsigned int v )noexcept
			: value{ uint32_t( v ) }
		{
		}

		/**
		*\brief
		*	Constructor from a raw value.
		*\param[in] v
		*	The flags combination.
		*/
		explicit constexpr MemorySemantics( unsigned long v )noexcept
			: value{ uint32_t( v ) }
		{
		}

		/**
		*\brief
		*	Conversion to the raw value.
		*\return
		*	The flags combination.
		*/
		explicit constexpr operator uint32_t()const noexcept
		{
			return value;
		}

		uint32_t value{};//!< The flags combination.
	};

	/**
	*\brief
	*	Combines memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The union of the flags.
	*/
	constexpr MemorySemantics operator|( MemorySemanticsMask lhs, MemorySemanticsMask rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) | uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Combines memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The union of the flags.
	*/
	constexpr MemorySemantics operator|( MemorySemanticsMask lhs, MemorySemantics rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) | uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Combines memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The union of the flags.
	*/
	constexpr MemorySemantics operator|( MemorySemantics lhs, MemorySemanticsMask rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) | uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Combines memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The union of the flags.
	*/
	constexpr MemorySemantics operator|( MemorySemantics lhs, MemorySemantics rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) | uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Masks memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The intersection of the flags.
	*/
	constexpr MemorySemantics operator&( MemorySemanticsMask lhs, MemorySemanticsMask rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) & uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Masks memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The intersection of the flags.
	*/
	constexpr MemorySemantics operator&( MemorySemanticsMask lhs, MemorySemantics rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) & uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Masks memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The intersection of the flags.
	*/
	constexpr MemorySemantics operator&( MemorySemantics lhs, MemorySemanticsMask rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) & uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Masks memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	The intersection of the flags.
	*/
	constexpr MemorySemantics operator&( MemorySemantics lhs, MemorySemantics rhs )noexcept
	{
		return MemorySemantics{ uint32_t( lhs ) & uint32_t( rhs ) };
	}

	/**
	*\brief
	*	Compares memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	\p true if the raw values are equal.
	*/
	constexpr bool operator==( MemorySemanticsMask lhs, MemorySemanticsMask rhs )noexcept
	{
		return uint32_t( lhs ) == uint32_t( rhs );
	}

	/**
	*\brief
	*	Compares memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	\p true if the raw values are equal.
	*/
	constexpr bool operator==( MemorySemanticsMask lhs, MemorySemantics rhs )noexcept
	{
		return uint32_t( lhs ) == uint32_t( rhs );
	}

	/**
	*\brief
	*	Compares memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	\p true if the raw values are equal.
	*/
	constexpr bool operator==( MemorySemantics lhs, MemorySemanticsMask rhs )noexcept
	{
		return uint32_t( lhs ) == uint32_t( rhs );
	}

	/**
	*\brief
	*	Compares memory semantics flags.
	*\param[in] lhs,rhs
	*	The operands.
	*\return
	*	\p true if the raw values are equal.
	*/
	constexpr bool operator==( MemorySemantics lhs, MemorySemantics rhs )noexcept
	{
		return uint32_t( lhs ) == uint32_t( rhs );
	}

	/**
	*\brief
	*	Base class for all AST types.
	*\remarks
	*	Types are created and owned by a TypesCache. A type can also be a struct member, in which case it holds its parent struct, its member index and the equivalent non member type.
	*/
	class Type
	{
	private:
		template< typename TypeT
			, typename ... BaseParamsT >
		friend class TypeCache;
		friend class Struct;

		Type( Type const & ) = delete;
		Type & operator=( Type const & ) = delete;

	public:
		/**
		*\brief
		*	Constructor for a non member type.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] kind
		*	The type kind.
		*\param[in] explicitLayout
		*	Tells if the type requires an explicit memory layout.
		*/
		SDAST_API Type( TypesCache & typesCache
			, Kind kind
			, bool explicitLayout );
		/**
		*\brief
		*	Constructor for a struct member type, the kind is taken from \p nonMbr and the explicit layout status from \p parent.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] index
		*	The member index in the parent struct.
		*\param[in] nonMbr
		*	The equivalent non member type.
		*/
		SDAST_API Type( TypesCache & typesCache
			, Struct * parent
			, uint32_t index
			, TypePtr nonMbr );
		/**
		*\brief
		*	Constructor for a struct member type, the kind is taken from \p nonMbr and the explicit layout status from \p parent.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] parent
		*	The parent struct.
		*\param[in] index
		*	The member index in the parent struct.
		*\param[in] nonMbr
		*	The equivalent non member type.
		*/
		SDAST_API Type( TypesCache & typesCache
			, Struct & parent
			, uint32_t index
			, TypePtr nonMbr );
		/**
		*\brief
		*	Retrieves the non member equivalent of this type.
		*\return
		*	The non member type if this type is a struct member, this type otherwise.
		*/
		SDAST_API TypePtr getNonMemberType();

		/**
		*\brief
		*	Destructor.
		*/
		SDAST_API virtual ~Type()noexcept;

		/**
		*\brief
		*	Retrieves the kind given at construction, without unwrapping.
		*\return
		*	The raw kind.
		*/
		Kind getRawKind()const noexcept
		{
			return m_kind;
		}

		/**
		*\brief
		*	Retrieves the type kind.
		*\return
		*	The kind, wrapper types (ray payload, callable data, hit attribute) return their wrapped type kind.
		*/
		virtual Kind getKind()const noexcept
		{
			return m_kind;
		}

		/**
		*\brief
		*	Tells if the type requires an explicit memory layout.
		*\return
		*	The explicit layout status.
		*/
		bool hasExplicitLayout()const noexcept
		{
			return m_explicitLayout;
		}

		/**
		*\brief
		*	Tells if the type is a struct member type.
		*\return
		*	\p true if the type has a member index.
		*/
		bool isMember()const noexcept
		{
			return m_index != NotMember;
		}

		/**
		*\brief
		*	Retrieves the member index in the parent struct.
		*\return
		*	The index, NotMember if not a member type.
		*/
		uint32_t getIndex()const noexcept
		{
			return m_index;
		}

		/**
		*\brief
		*	Retrieves the parent struct.
		*\return
		*	The parent struct, \p nullptr if not a member type.
		*/
		Struct * getParent()const noexcept
		{
			return m_parent;
		}

		/**
		*\brief
		*	Retrieves the types cache owning this type.
		*\return
		*	The types cache.
		*/
		TypesCache & getTypesCache()const noexcept
		{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnull-dereference"
			assert( m_typesCache );
			return *m_typesCache;
#pragma GCC diagnostic pop
		}

	private:
		TypesCache * m_typesCache;
		Kind m_kind;
		bool m_explicitLayout;
		Struct * m_parent;
		uint32_t m_index;
		TypePtr m_nonMbr;
	};

	/**
	*\brief
	*	Compares two types.
	*\param[in] lhs,rhs
	*	The types to compare.
	*\return
	*	\p true if the kinds, array sizes and std430 sizes are equal.
	*/
	SDAST_API bool operator==( Type const & lhs, Type const & rhs );

	/**
	*\brief
	*	Tells if a kind is a boolean scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a boolean scalar or vector type.
	*/
	SDAST_API bool isBoolType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an 8 bits unsigned integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an 8 bits unsigned integer scalar or vector type.
	*/
	SDAST_API bool isUnsignedInt8Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an 8 bits signed integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an 8 bits signed integer scalar or vector type.
	*/
	SDAST_API bool isSignedInt8Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 16 bits unsigned integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 16 bits unsigned integer scalar or vector type.
	*/
	SDAST_API bool isUnsignedInt16Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 16 bits signed integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 16 bits signed integer scalar or vector type.
	*/
	SDAST_API bool isSignedInt16Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 32 bits unsigned integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 32 bits unsigned integer scalar or vector type.
	*/
	SDAST_API bool isUnsignedInt32Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 32 bits signed integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 32 bits signed integer scalar or vector type.
	*/
	SDAST_API bool isSignedInt32Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 64 bits unsigned integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 64 bits unsigned integer scalar or vector type.
	*/
	SDAST_API bool isUnsignedInt64Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a 64 bits signed integer scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a 64 bits signed integer scalar or vector type.
	*/
	SDAST_API bool isSignedInt64Type( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an unsigned integer scalar or vector type, of any size.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an unsigned integer scalar or vector type, of any size.
	*/
	SDAST_API bool isUnsignedIntType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a signed integer scalar or vector type, of any size.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a signed integer scalar or vector type, of any size.
	*/
	SDAST_API bool isSignedIntType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a half float scalar or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a half float scalar or vector type.
	*/
	SDAST_API bool isHalfType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a float scalar, vector or matrix type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a float scalar, vector or matrix type.
	*/
	SDAST_API bool isFloatType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a double scalar, vector or matrix type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a double scalar, vector or matrix type.
	*/
	SDAST_API bool isDoubleType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a scalar type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a scalar type.
	*/
	SDAST_API bool isScalarType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a vector type.
	*/
	SDAST_API bool isVectorType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a matrix type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a matrix type.
	*/
	SDAST_API bool isMatrixType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*/
	SDAST_API bool isBasicType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an array type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an array type.
	*/
	SDAST_API bool isArrayType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a struct type (Kind::eStruct).
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a struct type (Kind::eStruct).
	*/
	SDAST_API bool isStructType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a pointer type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a pointer type.
	*/
	SDAST_API bool isPointerType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a sampler type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a sampler type.
	*/
	SDAST_API bool isSamplerType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a sampled image type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a sampled image type.
	*/
	SDAST_API bool isSampledImageType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an image type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an image type.
	*/
	SDAST_API bool isImageType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a combined image (texture) type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a combined image (texture) type.
	*/
	SDAST_API bool isTextureType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an acceleration structure type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an acceleration structure type.
	*/
	SDAST_API bool isAccelerationStructureType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a ray query type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a ray query type.
	*/
	SDAST_API bool isRayQueryType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a hit attribute type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a hit attribute type.
	*/
	SDAST_API bool isHitAttributeType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a ray payload type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a ray payload type.
	*/
	SDAST_API bool isRayPayloadType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is a callable data type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is a callable data type.
	*/
	SDAST_API bool isCallableDataType( Kind kind );
	/**
	*\brief
	*	Tells if a kind is an opaque type (image, combined image, sampler or acceleration structure).
	*\param[in] kind
	*	The type kind.
	*\return
	*	\p true if it is an opaque type (image, combined image, sampler or acceleration structure).
	*/
	SDAST_API bool isOpaqueType( Kind kind );
	/**
	*\brief
	*	Tells if a type is a scalar type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a scalar type.
	*/
	SDAST_API bool isScalarType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a vector type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a vector type.
	*/
	SDAST_API bool isVectorType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a matrix type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a matrix type.
	*/
	SDAST_API bool isMatrixType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*/
	SDAST_API bool isBasicType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is an array type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an array type.
	*/
	SDAST_API bool isArrayType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a struct or ray description type, after unwrapping pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a struct or ray description type, after unwrapping pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*/
	SDAST_API bool isStructType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a pointer type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a pointer type.
	*/
	SDAST_API bool isPointerType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a sampler type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a sampler type.
	*/
	SDAST_API bool isSamplerType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a sampled image type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a sampled image type.
	*/
	SDAST_API bool isSampledImageType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a combined image (texture) type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a combined image (texture) type.
	*/
	SDAST_API bool isTextureType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is an image type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an image type.
	*/
	SDAST_API bool isImageType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is an acceleration structure type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an acceleration structure type.
	*/
	SDAST_API bool isAccelerationStructureType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a ray query type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a ray query type.
	*/
	SDAST_API bool isRayQueryType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a hit attribute type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a hit attribute type.
	*/
	SDAST_API bool isHitAttributeType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a ray payload type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a ray payload type.
	*/
	SDAST_API bool isRayPayloadType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a callable data type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a callable data type.
	*/
	SDAST_API bool isCallableDataType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is an opaque type (image, combined image, sampler or acceleration structure), looking through arrays and pointers.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an opaque type (image, combined image, sampler or acceleration structure), looking through arrays and pointers.
	*/
	SDAST_API bool isOpaqueType( TypePtr type );
	/**
	*\brief
	*	Tells if a type is a scalar type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a scalar type.
	*/
	SDAST_API bool isScalarType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a vector type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a vector type.
	*/
	SDAST_API bool isVectorType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a matrix type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a matrix type.
	*/
	SDAST_API bool isMatrixType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a basic type (between Kind::eUndefined excluded and Kind::eBasicTypesMax).
	*/
	SDAST_API bool isBasicType( Type const & type );
	/**
	*\brief
	*	Tells if a type is an array type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an array type.
	*/
	SDAST_API bool isArrayType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a struct or ray description type, after unwrapping pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a struct or ray description type, after unwrapping pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*/
	SDAST_API bool isStructType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a pointer type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a pointer type.
	*/
	SDAST_API bool isPointerType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a sampler type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a sampler type.
	*/
	SDAST_API bool isSamplerType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a sampled image type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a sampled image type.
	*/
	SDAST_API bool isSampledImageType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a combined image (texture) type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a combined image (texture) type.
	*/
	SDAST_API bool isTextureType( Type const & type );
	/**
	*\brief
	*	Tells if a type is an image type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an image type.
	*/
	SDAST_API bool isImageType( Type const & type );
	/**
	*\brief
	*	Tells if a type is an acceleration structure type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an acceleration structure type.
	*/
	SDAST_API bool isAccelerationStructureType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a ray query type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a ray query type.
	*/
	SDAST_API bool isRayQueryType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a hit attribute type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a hit attribute type.
	*/
	SDAST_API bool isHitAttributeType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a ray payload type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a ray payload type.
	*/
	SDAST_API bool isRayPayloadType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a callable data type.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is a callable data type.
	*/
	SDAST_API bool isCallableDataType( Type const & type );
	/**
	*\brief
	*	Tells if a type is an opaque type (image, combined image, sampler or acceleration structure), looking through arrays and pointers.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if it is an opaque type (image, combined image, sampler or acceleration structure), looking through arrays and pointers.
	*/
	SDAST_API bool isOpaqueType( Type const & type );
	/**
	*\brief
	*	Retrieves the components count of a kind.
	*\remarks
	*	Returns count * arraySize in case of arrays.
	*\param[in] kind
	*	The type kind.
	*\return
	*	The vector components count, the matrix columns count, 1 for other kinds.
	*/
	SDAST_API uint32_t getComponentCount( Kind kind );
	/**
	*\brief
	*	Retrieves the components count of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The components count, multiplied by the array size for arrays.
	*/
	SDAST_API uint32_t getComponentCount( Type const & type );
	/**
	*\brief
	*	Retrieves the components count of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The components count, multiplied by the array size for arrays.
	*/
	SDAST_API uint32_t getComponentCount( TypePtr const & type );
	/**
	*\brief
	*	Retrieves the component kind of a kind (scalar kind for vectors, column vector kind for matrices).
	*\remarks
	*	Returns \p kind if it is not a matrix or vector type.
	*\param[in] kind
	*	The type kind.
	*\return
	*	The component kind.
	*/
	SDAST_API Kind getComponentType( Kind kind );
	/**
	*\brief
	*	Retrieves the component kind of a type (looking through one array level).
	*\param[in] type
	*	The type.
	*\return
	*	The component kind.
	*/
	SDAST_API Kind getComponentType( Type const & type );
	/**
	*\brief
	*	Retrieves the component kind of a type (looking through one array level).
	*\param[in] type
	*	The type.
	*\return
	*	The component kind.
	*/
	SDAST_API Kind getComponentType( TypePtr const & type );
	/**
	*\brief
	*	Retrieves the scalar kind of a scalar, vector or matrix kind.
	*\param[in] kind
	*	The type kind.
	*\return
	*	The scalar kind.
	*/
	SDAST_API Kind getScalarType( Kind kind );
	/**
	*\brief
	*	Retrieves the composite type matching a vector or matrix kind.
	*\param[in] kind
	*	The type kind, must be a vector or matrix kind.
	*\return
	*	The composite type.
	*/
	SDAST_API expr::CompositeType getCompositeType( Kind kind );
	/**
	*\brief
	*	Retrieves the element type of an array type (one level only).
	*\param[in] type
	*	The type.
	*\return
	*	The array element type, or \p type if it is not an array.
	*/
	SDAST_API Type const & getNonArrayType( Type const & type );
	/**
	*\brief
	*	Retrieves the element type of an array type (one level only).
	*\param[in] type
	*	The type.
	*\return
	*	The array element type, or \p type if it is not an array.
	*/
	SDAST_API TypePtr getNonArrayType( TypePtr type );
	/**
	*\brief
	*	Retrieves the kind of the element type of an array type (one level only).
	*\param[in] type
	*	The type.
	*\return
	*	The array element kind, or the kind of \p type if it is not an array.
	*/
	SDAST_API Kind getNonArrayKind( Type const & type );
	/**
	*\brief
	*	Retrieves the kind of the element type of an array type (one level only).
	*\param[in] type
	*	The type.
	*\return
	*	The array element kind, or the kind of \p type if it is not an array.
	*/
	SDAST_API Kind getNonArrayKind( TypePtr type );
	/**
	*\brief
	*	Retrieves the innermost element type of a (possibly nested) array type.
	*\param[in] type
	*	The type.
	*\return
	*	The innermost non array type.
	*/
	SDAST_API Type const & getNonArrayTypeRec( Type const & type );
	/**
	*\brief
	*	Retrieves the innermost element type of a (possibly nested) array type.
	*\param[in] type
	*	The type.
	*\return
	*	The innermost non array type.
	*/
	SDAST_API TypePtr getNonArrayTypeRec( TypePtr type );
	/**
	*\brief
	*	Retrieves the kind of the innermost element type of a (possibly nested) array type.
	*\param[in] type
	*	The type.
	*\return
	*	The innermost non array kind.
	*/
	SDAST_API Kind getNonArrayKindRec( Type const & type );
	/**
	*\brief
	*	Retrieves the kind of the innermost element type of a (possibly nested) array type.
	*\param[in] type
	*	The type.
	*\return
	*	The innermost non array kind.
	*/
	SDAST_API Kind getNonArrayKindRec( TypePtr type );
	/**
	*\brief
	*	Retrieves the array size of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The array size, NotArray if \p type is not an array.
	*/
	SDAST_API uint32_t getArraySize( Type const & type );
	/**
	*\brief
	*	Retrieves the array size of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The array size, NotArray if \p type is not an array.
	*/
	SDAST_API uint32_t getArraySize( TypePtr type );

	/**
	*\brief
	*	Tells if a type is a wrapper type (ray payload, callable data or hit attribute).
	*\param[in] type
	*	The type.
	*\return
	*	\p true for a wrapper type.
	*/
	SDAST_API bool isWrapperType( Type const & type );
	/**
	*\brief
	*	Tells if a type is a wrapper type (ray payload, callable data or hit attribute).
	*\param[in] type
	*	The type.
	*\return
	*	\p true for a wrapper type.
	*/
	SDAST_API bool isWrapperType( TypePtr type );
	/**
	*\brief
	*	Retrieves the data type wrapped by a wrapper type (ray payload, callable data or hit attribute).
	*\param[in] type
	*	The type.
	*\return
	*	The wrapped data type, or \p type if it is not a wrapper type.
	*/
	SDAST_API Type const & unwrapType( Type const & type );
	/**
	*\brief
	*	Retrieves the data type wrapped by a wrapper type (ray payload, callable data or hit attribute).
	*\param[in] type
	*	The type.
	*\return
	*	The wrapped data type, or \p type if it is not a wrapper type.
	*/
	SDAST_API TypePtr unwrapType( TypePtr type );

	/**
	*\brief
	*	Combines a hash with the std::hash of a value.
	*\tparam T
	*	The value type.
	*\param[in,out] hash
	*	The hash to combine.
	*\param[in] rhs
	*	The value to hash.
	*\return
	*	The combined hash.
	*/
	template< typename T >
	inline size_t hashCombineT( size_t & hash
		, T const & rhs )noexcept
	{
		static const std::hash< T > hasher{};
		return ast::hashCombine( hash, hasher( rhs ) );
	}

	/**
	*\brief
	*	Computes the hash of a basic type from its components.
	*\param[in] kind
	*	The type kind.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The combined hash.
	*/
	inline size_t getHash( ast::type::Kind kind, bool explicitLayout )noexcept
	{
		size_t result = std::hash< uint32_t >{}( uint32_t( kind ) );
		result = hashCombine( result, explicitLayout );
		return result;
	}
}

#endif
