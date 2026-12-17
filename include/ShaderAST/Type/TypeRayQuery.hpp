/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeRayQuery_H___
#define ___AST_TypeRayQuery_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Ray query committed intersection status.
	*/
	enum class CommittedStatus : uint32_t
	{
		eNone,
		eTriangle,
		eProceduralPrimitive,
	};

	/**
	*\brief
	*	Ray query candidate intersection type.
	*/
	enum class CandidateType : uint32_t
	{
		eNonOpaqueTriangle,
		eProceduralPrimitive,
	};

	/**
	*\brief
	*	Ray flags, to be combined in a uint32_t bitmask.
	*/
	enum class RayFlag : uint32_t
	{
		eNone = 0x00,
		eForceOpaque = 0x01,
		eForceNonOpaque = 0x02,
		eAcceptFirstHitAndEndSearch = 0x04,
		eSkipClosestHitShader = 0x08,
		eCullBackFacingTriangles = 0x10,
		eCullFrontFacingTriangles = 0x20,
		eCullOpaque = 0x40,
		eCullNonOpaque = 0x80,
		eSkipTriangles = 0x100,
		eSkipProceduralPrimitives = 0x200
	};

	/**
	*\brief
	*	Combines two ray flags.
	*\param[in] lhs,rhs
	*	The flags to combine.
	*\return
	*	The resulting bitmask.
	*/
	SDAST_API uint32_t operator|( RayFlag lhs, RayFlag rhs );
	/**
	*\brief
	*	Adds a ray flag to a bitmask.
	*\param[in] lhs
	*	The bitmask.
	*\param[in] rhs
	*	The flag to add.
	*\return
	*	The resulting bitmask.
	*/
	SDAST_API uint32_t operator|( uint32_t lhs, RayFlag rhs );
	/**
	*\brief
	*	Adds a ray flag to a bitmask.
	*\param[in] lhs
	*	The flag to add.
	*\param[in] rhs
	*	The bitmask.
	*\return
	*	The resulting bitmask.
	*/
	SDAST_API uint32_t operator|( RayFlag lhs, uint32_t rhs );
	/**
	*\brief
	*	Masks a bitmask with a ray flag.
	*\param[in] lhs
	*	The bitmask.
	*\param[in] rhs
	*	The flag.
	*\return
	*	\p rhs if it is set in \p lhs, RayFlag::eNone otherwise.
	*/
	SDAST_API RayFlag operator&( uint32_t lhs, RayFlag rhs );

	/**
	*\brief
	*	Ray query type (Kind::eRayQuery).
	*/
	class RayQuery
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] baseFlags
		*	The base ray flags (combination of ast::type::RayFlag).
		*/
		SDAST_API explicit RayQuery( TypesCache & typesCache
			, uint32_t baseFlags );// combination of ast::type::RayFlag

		/**
		*\brief
		*	Retrieves the base ray flags.
		*\return
		*	The base flags (combination of ast::type::RayFlag).
		*/
		uint32_t getBaseFlags()const noexcept
		{
			return m_baseFlags;
		}

	private:
		uint32_t m_baseFlags;
	};

	using RayQueryPtr = RayQuery *;//!< Pointer to a RayQuery.
}

#endif
