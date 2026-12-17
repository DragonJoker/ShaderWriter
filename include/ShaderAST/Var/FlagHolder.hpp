/*
See LICENSE file in root folder
*/
#ifndef ___AST_FlagHolder_H___
#define ___AST_FlagHolder_H___
#pragma once

namespace ast::var
{
	/**
	*\brief
	*	The variable flags, combinable as a bitmask.
	*/
	enum class Flag
		: uint64_t
	{
		eNone = 0,	//!< No flag.
		eParam = 1ULL << 0,	//!< Function parameter.
		eInputParam = 1ULL << 1,	//!< Function input parameter.
		eOutputParam = 1ULL << 2,	//!< Function output parameter.
		eUniform = 1ULL << 3,	//!< Uniform variable (descriptors, uniform buffers, and their members).
		eConstant = 1ULL << 4,	//!< Constant variable.
		eShaderInput = 1ULL << 5,	//!< Shader input.
		eShaderOutput = 1ULL << 6,	//!< Shader output.
		eShaderConstant = 1ULL << 7,	//!< Shader constant.
		eSpecialisationConstant = 1ULL << 8,	//!< Specialisation constant.
		ePushConstant = 1ULL << 9,	//!< Push constant.
		eLocale = 1ULL << 10,	//!< Local variable.
		eBuiltin = 1ULL << 11,	//!< Built-in variable.
		eImplicit = 1ULL << 12,	//!< Implicit variable.
		eMember = 1ULL << 13,	//!< Member of an outer variable.
		eFunction = 1ULL << 14,	//!< Function.
		eStatic = 1ULL << 15,	//!< Static variable.
		eFlat = 1ULL << 16,	//!< Flat interpolation.
		eNoPerspective = 1ULL << 17,	//!< No perspective interpolation.
		ePatchInput = 1ULL << 18,	//!< Tessellation patch input.
		ePatchOutput = 1ULL << 19,	//!< Tessellation patch output.
		eCentroid = 1ULL << 20,	//!< Centroid interpolation.
		ePerSample = 1ULL << 21,	//!< Per sample interpolation.
		eGeometryStream = 1ULL << 22,	//!< Geometry shader stream.
		eBlendIndex = 1ULL << 23,	//!< Blend index.
		eLoopVar = 1ULL << 24,	//!< Loop variable.
		eTemp = 1ULL << 25,	//!< Temporary variable.
		eAlias = 1ULL << 26,	//!< Alias variable.
		eStorageBuffer = 1ULL << 27,	//!< Storage buffer.
		eIncomingRayPayload = 1ULL << 28,	//!< Incoming ray payload.
		eRayPayload = 1ULL << 29,	//!< Ray payload.
		eIncomingCallableData = 1ULL << 30,	//!< Incoming callable data.
		eCallableData = 1ULL << 31,	//!< Callable data.
		eHitAttribute = 1ULL << 32,	//!< Hit attribute.
		eBufferReference = 1ULL << 33,	//!< Buffer reference.
		ePerPrimitive = 1ULL << 34,	//!< Per primitive variable (mesh shaders).
		ePerView = 1ULL << 35,	//!< Per view variable.
		ePerTaskNV = 1ULL << 36,	//!< Per task variable (NV_mesh_shader).
		ePerTask = 1ULL << 37,	//!< Per task variable (EXT_mesh_shader).
		eShared = 1ULL << 38,	//!< Shared (workgroup) variable.
	};

	/**
	*\brief
	*	Tells if a flag is set in a bitmask.
	*\param[in] flags
	*	The bitmask.
	*\param[in] flag
	*	The flag.
	*\return
	*	\p true if \p flag is set in \p flags (always \p false for Flag::eNone).
	*/
	inline bool hasFlag( uint64_t flags, Flag flag )noexcept
	{
		return flag == Flag::eNone
			? false
			: Flag( flags & uint64_t( flag ) ) == flag;
	}

	/**
	*\brief
	*	Holds a combination of var::Flag values.
	*/
	class FlagHolder
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] flag
		*	The initial flag.
		*/
		explicit FlagHolder( Flag flag )noexcept
			: m_flags{ uint64_t( flag ) }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] flags
		*	The initial flags (combination of var::Flag).
		*/
		explicit FlagHolder( uint64_t flags )noexcept
			: m_flags{ flags }
		{
		}

		/**
		*\brief
		*	Retrieves the flags.
		*\return
		*	The flags bitmask.
		*/
		uint64_t getFlags()const noexcept
		{
			return m_flags;
		}

		/**
		*\brief
		*	Sets or clears a flag.
		*\param[in] flag
		*	The flag.
		*\param[in] set
		*	\p true to set the flag, \p false to clear it.
		*/
		void updateFlag( Flag flag, bool set = true )noexcept
		{
			if ( set )
			{
				m_flags |= uint64_t( flag );
			}
			else
			{
				m_flags &= ~uint64_t( flag );
			}
		}

		/**
		*\brief
		*	Tells if a flag is set.
		*\param[in] flag
		*	The flag.
		*\return
		*	\p true if set (always \p false for Flag::eNone).
		*/
		bool hasFlag( Flag flag )const noexcept
		{
			return ast::var::hasFlag( m_flags, flag );
		}

		/**
		*\brief
		*	Tells if one of the Flag::eParam, Flag::eInputParam or Flag::eOutputParam flags is set.
		*\return
		*	\p true if the variable is a function parameter.
		*/
		bool isParam()const noexcept
		{
			return hasFlag( Flag::eParam )
				|| hasFlag( Flag::eInputParam )
				|| hasFlag( Flag::eOutputParam );
		}

		/**
		*\brief
		*	Tells if Flag::eStatic is set.
		*\return
		*	\p true if set.
		*/
		bool isStatic()const noexcept
		{
			return hasFlag( Flag::eStatic );
		}

		/**
		*\brief
		*	Tells if Flag::eInputParam is set.
		*\return
		*	\p true if set.
		*/
		bool isInputParam()const noexcept
		{
			return hasFlag( Flag::eInputParam );
		}

		/**
		*\brief
		*	Tells if Flag::eOutputParam is set.
		*\return
		*	\p true if set.
		*/
		bool isOutputParam()const noexcept
		{
			return hasFlag( Flag::eOutputParam );
		}

		/**
		*\brief
		*	Tells if Flag::eShaderInput is set.
		*\return
		*	\p true if set.
		*/
		bool isShaderInput()const noexcept
		{
			return hasFlag( Flag::eShaderInput );
		}

		/**
		*\brief
		*	Tells if Flag::eShaderOutput is set.
		*\return
		*	\p true if set.
		*/
		bool isShaderOutput()const noexcept
		{
			return hasFlag( Flag::eShaderOutput );
		}

		/**
		*\brief
		*	Tells if Flag::ePushConstant is set.
		*\return
		*	\p true if set.
		*/
		bool isPushConstant()const noexcept
		{
			return hasFlag( Flag::ePushConstant );
		}

		/**
		*\brief
		*	Tells if Flag::eShaderConstant is set.
		*\return
		*	\p true if set.
		*/
		bool isShaderConstant()const noexcept
		{
			return hasFlag( Flag::eShaderConstant );
		}

		/**
		*\brief
		*	Tells if Flag::eSpecialisationConstant is set.
		*\return
		*	\p true if set.
		*/
		bool isSpecialisationConstant()const noexcept
		{
			return hasFlag( Flag::eSpecialisationConstant );
		}

		/**
		*\brief
		*	Tells if Flag::eLocale is set.
		*\return
		*	\p true if set.
		*/
		bool isLocale()const noexcept
		{
			return hasFlag( Flag::eLocale );
		}

		/**
		*\brief
		*	Tells if Flag::eBuiltin is set.
		*\return
		*	\p true if set.
		*/
		bool isBuiltin()const noexcept
		{
			return hasFlag( Flag::eBuiltin );
		}

		/**
		*\brief
		*	Tells if Flag::eUniform is set.
		*\return
		*	\p true if set.
		*/
		bool isUniform()const noexcept
		{
			return hasFlag( Flag::eUniform );
		}

		/**
		*\brief
		*	Tells if Flag::eConstant is set.
		*\return
		*	\p true if set.
		*/
		bool isConstant()const noexcept
		{
			return hasFlag( Flag::eConstant );
		}

		/**
		*\brief
		*	Tells if Flag::eImplicit is set.
		*\return
		*	\p true if set.
		*/
		bool isImplicit()const noexcept
		{
			return hasFlag( Flag::eImplicit );
		}

		/**
		*\brief
		*	Tells if Flag::eFlat is set.
		*\return
		*	\p true if set.
		*/
		bool isFlat()const noexcept
		{
			return hasFlag( Flag::eFlat );
		}

		/**
		*\brief
		*	Tells if Flag::eLoopVar is set.
		*\return
		*	\p true if set.
		*/
		bool isLoopVar()const noexcept
		{
			return hasFlag( Flag::eLoopVar );
		}

		/**
		*\brief
		*	Tells if Flag::eMember is set.
		*\return
		*	\p true if set.
		*/
		bool isMember()const noexcept
		{
			return hasFlag( Flag::eMember );
		}

		/**
		*\brief
		*	Tells if Flag::eNoPerspective is set.
		*\return
		*	\p true if set.
		*/
		bool isNoPerspective()const noexcept
		{
			return hasFlag( Flag::eNoPerspective );
		}

		/**
		*\brief
		*	Tells if Flag::ePatchInput is set.
		*\return
		*	\p true if set.
		*/
		bool isPatchInput()const noexcept
		{
			return hasFlag( Flag::ePatchInput );
		}

		/**
		*\brief
		*	Tells if Flag::ePatchOutput is set.
		*\return
		*	\p true if set.
		*/
		bool isPatchOutput()const noexcept
		{
			return hasFlag( Flag::ePatchOutput );
		}

		/**
		*\brief
		*	Tells if Flag::eCentroid is set.
		*\return
		*	\p true if set.
		*/
		bool isCentroid()const noexcept
		{
			return hasFlag( Flag::eCentroid );
		}

		/**
		*\brief
		*	Tells if Flag::ePerSample is set.
		*\return
		*	\p true if set.
		*/
		bool isPerSample()const noexcept
		{
			return hasFlag( Flag::ePerSample );
		}

		/**
		*\brief
		*	Tells if Flag::eGeometryStream is set.
		*\return
		*	\p true if set.
		*/
		bool isGeometryStream()const noexcept
		{
			return hasFlag( Flag::eGeometryStream );
		}

		/**
		*\brief
		*	Tells if Flag::eBlendIndex is set.
		*\return
		*	\p true if set.
		*/
		bool isBlendIndex()const noexcept
		{
			return hasFlag( Flag::eBlendIndex );
		}

		/**
		*\brief
		*	Tells if Flag::eTemp is set.
		*\return
		*	\p true if set.
		*/
		bool isTempVar()const noexcept
		{
			return hasFlag( Flag::eTemp );
		}

		/**
		*\brief
		*	Tells if Flag::eAlias is set.
		*\return
		*	\p true if set.
		*/
		bool isAlias()const noexcept
		{
			return hasFlag( Flag::eAlias );
		}

		/**
		*\brief
		*	Tells if Flag::eStorageBuffer is set.
		*\return
		*	\p true if set.
		*/
		bool isStorageBuffer()const noexcept
		{
			return hasFlag( Flag::eStorageBuffer );
		}

		/**
		*\brief
		*	Tells if Flag::eIncomingRayPayload is set.
		*\return
		*	\p true if set.
		*/
		bool isIncomingRayPayload()const noexcept
		{
			return hasFlag( Flag::eIncomingRayPayload );
		}

		/**
		*\brief
		*	Tells if Flag::eRayPayload is set.
		*\return
		*	\p true if set.
		*/
		bool isRayPayload()const noexcept
		{
			return hasFlag( Flag::eRayPayload );
		}

		/**
		*\brief
		*	Tells if Flag::eIncomingCallableData is set.
		*\return
		*	\p true if set.
		*/
		bool isIncomingCallableData()const noexcept
		{
			return hasFlag( Flag::eIncomingCallableData );
		}

		/**
		*\brief
		*	Tells if Flag::eCallableData is set.
		*\return
		*	\p true if set.
		*/
		bool isCallableData()const noexcept
		{
			return hasFlag( Flag::eCallableData );
		}

		/**
		*\brief
		*	Tells if Flag::eHitAttribute is set.
		*\return
		*	\p true if set.
		*/
		bool isHitAttribute()const noexcept
		{
			return hasFlag( Flag::eHitAttribute );
		}

		/**
		*\brief
		*	Tells if Flag::eBufferReference is set.
		*\return
		*	\p true if set.
		*/
		bool isBufferReference()const noexcept
		{
			return hasFlag( Flag::eBufferReference );
		}

		/**
		*\brief
		*	Tells if Flag::ePerPrimitive is set.
		*\return
		*	\p true if set.
		*/
		bool isPerPrimitive()const noexcept
		{
			return hasFlag( Flag::ePerPrimitive );
		}

		/**
		*\brief
		*	Tells if Flag::ePerView is set.
		*\return
		*	\p true if set.
		*/
		bool isPerView()const noexcept
		{
			return hasFlag( Flag::ePerView );
		}

		/**
		*\brief
		*	Tells if Flag::ePerTaskNV is set.
		*\return
		*	\p true if set.
		*/
		bool isPerTaskNV()const noexcept
		{
			return hasFlag( Flag::ePerTaskNV );
		}

		/**
		*\brief
		*	Tells if Flag::ePerTask is set.
		*\return
		*	\p true if set.
		*/
		bool isPerTask()const noexcept
		{
			return hasFlag( Flag::ePerTask );
		}

		/**
		*\brief
		*	Tells if Flag::eShared is set.
		*\return
		*	\p true if set.
		*/
		bool isShared()const noexcept
		{
			return hasFlag( Flag::eShared );
		}

		/**
		*\brief
		*	Tells if Flag::ePatchInput or Flag::ePatchOutput is set.
		*\return
		*	\p true if the variable is a patch input or output.
		*/
		bool isPatch()const noexcept
		{
			return isPatchInput() || isPatchOutput();
		}

		/**
		*\brief
		*	Tells if Flag::eShaderInput or Flag::ePatchInput is set.
		*\return
		*	\p true if the variable is an input.
		*/
		bool isInput()const noexcept
		{
			return isShaderInput() || isPatchInput();
		}

		/**
		*\brief
		*	Tells if Flag::eShaderOutput or Flag::ePatchOutput is set.
		*\return
		*	\p true if the variable is an output.
		*/
		bool isOutput()const noexcept
		{
			return isShaderOutput() || isPatchOutput();
		}

	private:
		uint64_t m_flags;
	};

	/**
	*\brief
	*	Combines two flags.
	*\param[in] lhs
	*	The left hand flag.
	*\param[in] rhs
	*	The right hand flag.
	*\return
	*	The resulting bitmask.
	*/
	inline uint64_t operator|( Flag const lhs, Flag const rhs )noexcept
	{
		return uint64_t( lhs ) | uint64_t( rhs );
	}

	/**
	*\brief
	*	Combines a flag with a bitmask.
	*\param[in] lhs
	*	The flag.
	*\param[in] rhs
	*	The bitmask.
	*\return
	*	The resulting bitmask.
	*/
	inline uint64_t operator|( Flag const lhs, uint64_t const rhs )noexcept
	{
		return uint64_t( lhs ) | uint64_t( rhs );
	}

	/**
	*\brief
	*	Combines a bitmask with a flag.
	*\param[in] lhs
	*	The bitmask.
	*\param[in] rhs
	*	The flag.
	*\return
	*	The resulting bitmask.
	*/
	inline uint64_t operator|( uint64_t const lhs, Flag const rhs )noexcept
	{
		return uint64_t( lhs ) | uint64_t( rhs );
	}

	/**
	*\brief
	*	Tells if a flag is set in a value (both types must have the same size).
	*\param[in] value
	*	The value.
	*\param[in] flag
	*	The flag.
	*\return
	*	\p true if all bits of \p flag are set in \p value.
	*/
	template< typename T, typename U >
	constexpr bool checkFlag( T const & value, U const & flag )noexcept
	{
		static_assert( sizeof( T ) == sizeof( U )
			, "Can't check flags for different size parameters" );
		return U( value & T( flag ) ) == flag;
	}
}

#endif
