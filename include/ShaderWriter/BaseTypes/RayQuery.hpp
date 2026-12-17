/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayQuery_H___
#define ___SDW_RayQuery_H___
#pragma once

#include "ShaderWriter/Value.hpp"
#include "ShaderWriter/BaseTypes/IntegerValue.hpp"
#include "ShaderWriter/MatTypes/Mat4x3.hpp"
#include "ShaderWriter/VecTypes/Vec3.hpp"

namespace sdw
{
	/**
	*\brief
	*	Ray query value.
	*/
	struct RayQuery
		: public Value
	{
		SDW_DeclValueBase( SDW_API, RayQuery );

		/**
		*\brief
		*	Constructor.
		*	Throws if the expression's type is not a ray query type.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The value's expression.
		*\param[in] enabled
		*	Tells if the value is enabled.
		*/
		SDW_API RayQuery( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\param[in] baseFlags
		*	The ray query flags.
		*\return
		*	The ray query type.
		*/
		SDW_API static ast::type::TypePtr makeType( ast::type::TypesCache & cache, uint32_t baseFlags );

		/**
		*\name
		*	Status checks.
		*\brief
		*	Compare committedStatus() or candidateType() to a specific value.
		*\return
		*	The comparison result.
		*/
		/**@{*/
		/**
		*\brief
		*	Tells if committedStatus() is CommittedStatus::eNone.
		*\return
		*	The comparison result.
		*/
		SDW_API ReturnWrapperT< Boolean > isCommittedStatusNone()const;
		/**
		*\brief
		*	Tells if committedStatus() is CommittedStatus::eTriangle.
		*\return
		*	The comparison result.
		*/
		SDW_API ReturnWrapperT< Boolean > isCommittedStatusTriangle()const;
		/**
		*\brief
		*	Tells if committedStatus() is CommittedStatus::eProceduralPrimitive.
		*\return
		*	The comparison result.
		*/
		SDW_API ReturnWrapperT< Boolean > isCommittedStatusProceduralPrimitive()const;
		/**
		*\brief
		*	Tells if candidateType() is CandidateType::eNonOpaqueTriangle.
		*\return
		*	The comparison result.
		*/
		SDW_API ReturnWrapperT< Boolean > isCandidateTypeNonOpaqueTriangle()const;
		/**
		*\brief
		*	Tells if candidateType() is CandidateType::eProceduralPrimitive.
		*\return
		*	The comparison result.
		*/
		SDW_API ReturnWrapperT< Boolean > isCandidateTypeProceduralPrimitive()const;
		/**@}*/

		/**
		*\brief
		*	Initialises the ray query, for the given acceleration structure and ray.
		*\param[in] topLevel
		*	The top level acceleration structure.
		*\param[in] rayFlags
		*	The ray flags.
		*\param[in] cullMask
		*	The cull mask.
		*\param[in] rayDesc
		*	The ray description.
		*/
		SDW_API void traceRay( AccelerationStructure const & topLevel, uint32_t rayFlags, UInt32 const & cullMask, RayDesc const & rayDesc )const;
		/**
		*\brief
		*	Makes the ray query proceed.
		*\return
		*	The rayQueryProceed result.
		*/
		SDW_API ReturnWrapperT< Boolean > proceed()const;
		/**
		*\brief
		*	Aborts the ray query.
		*/
		SDW_API void abort()const;
		/**
		*\brief
		*	Retrieves the candidate intersection type.
		*\return
		*	The candidate type.
		*/
		SDW_API ReturnWrapperT< UInt32 > candidateType()const;
		/**
		*\brief
		*	Tells if the candidate procedural primitive is non opaque.
		*\return
		*	The rayQueryCandidateProceduralPrimitiveNonOpaque result.
		*/
		SDW_API ReturnWrapperT< Boolean > candidateProceduralPrimitiveNonOpaque()const;
		/**
		*\brief
		*	Commits the current non opaque triangle candidate hit.
		*/
		SDW_API void commitNonOpaqueTriangleHit()const;
		/**
		*\brief
		*	Commits the current procedural primitive candidate hit.
		*\param[in] t
		*	The hit distance.
		*/
		SDW_API void commitProceduralPrimitiveHit( Float const & t )const;
		/**
		*\brief
		*	Retrieves the committed intersection status.
		*\return
		*	The committed status.
		*/
		SDW_API ReturnWrapperT< UInt32 > committedStatus()const;
		// Ray system values
		/**
		*\name
		*	Ray system values.
		*\brief
		*	Retrieve the ray query's ray related values.
		*\return
		*	The requested value.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the ray flags (rayQueryGetRayFlags).
		*\return
		*	The ray flags.
		*/
		SDW_API ReturnWrapperT< UInt32 > getRayFlags()const;
		/**
		*\brief
		*	Retrieves the world space ray origin (rayQueryGetWorldRayOrigin).
		*\return
		*	The ray origin.
		*/
		SDW_API ReturnWrapperT< Vec3 > getWorldRayOrigin()const;
		/**
		*\brief
		*	Retrieves the world space ray direction (rayQueryGetWorldRayDirection).
		*\return
		*	The ray direction.
		*/
		SDW_API ReturnWrapperT< Vec3 > getWorldRayDirection()const;
		/**
		*\brief
		*	Retrieves the ray minimal parametric distance (rayQueryGetRayTMin).
		*\return
		*	The ray Tmin.
		*/
		SDW_API ReturnWrapperT< Float > getRayTMin()const;
		/**
		*\brief
		*	Retrieves the parametric distance of the candidate triangle intersection (rayQueryCandidateTriangleRayT).
		*\return
		*	The intersection distance.
		*/
		SDW_API ReturnWrapperT< Float > candidateTriangleRayT()const;
		/**
		*\brief
		*	Retrieves the parametric distance of the committed intersection (rayQueryCommittedRayT).
		*\return
		*	The intersection distance.
		*/
		SDW_API ReturnWrapperT< Float > committedRayT()const;
		/**@}*/
		// Primitive/object space system values
		/**
		*\name
		*	Primitive/object space system values.
		*\brief
		*	Retrieve the candidate or committed intersection's instance, geometry, primitive and object space values.
		*\return
		*	The requested value.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the candidate intersection's instance index (rayQueryCandidateInstanceIndex).
		*\return
		*	The instance index.
		*/
		SDW_API ReturnWrapperT< UInt > candidateInstanceIndex()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's instance custom index (rayQueryCandidateInstanceID).
		*\return
		*	The instance custom index.
		*/
		SDW_API ReturnWrapperT< UInt > candidateInstanceID()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's instance shader binding table record offset (rayQueryCandidateInstanceContributionToHitGroupIndex).
		*\return
		*	The record offset.
		*/
		SDW_API ReturnWrapperT< UInt > candidateInstanceContributionToHitGroupIndex()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's geometry index (rayQueryCandidateGeometryIndex).
		*\return
		*	The geometry index.
		*/
		SDW_API ReturnWrapperT< UInt > candidateGeometryIndex()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's primitive index (rayQueryCandidatePrimitiveIndex).
		*\return
		*	The primitive index.
		*/
		SDW_API ReturnWrapperT< UInt > candidatePrimitiveIndex()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's object space ray origin (rayQueryCandidateObjectRayOrigin).
		*\return
		*	The ray origin.
		*/
		SDW_API ReturnWrapperT< Vec3 > candidateObjectRayOrigin()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's object space ray direction (rayQueryCandidateObjectRayDirection).
		*\return
		*	The ray direction.
		*/
		SDW_API ReturnWrapperT< Vec3 > candidateObjectRayDirection()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's object to world transform matrix (rayQueryCandidateObjectToWorld).
		*\return
		*	The transform matrix.
		*/
		SDW_API ReturnWrapperT< Mat4x3 > candidateObjectToWorld()const;
		/**
		*\brief
		*	Retrieves the candidate intersection's world to object transform matrix (rayQueryCandidateWorldToObject).
		*\return
		*	The transform matrix.
		*/
		SDW_API ReturnWrapperT< Mat4x3 > candidateWorldToObject()const;
		/**
		*\brief
		*	Retrieves the committed intersection's instance index (rayQueryCommittedInstanceIndex).
		*\return
		*	The instance index.
		*/
		SDW_API ReturnWrapperT< UInt > committedInstanceIndex()const;
		/**
		*\brief
		*	Retrieves the committed intersection's instance custom index (rayQueryCommittedInstanceID).
		*\return
		*	The instance custom index.
		*/
		SDW_API ReturnWrapperT< UInt > committedInstanceID()const;
		/**
		*\brief
		*	Retrieves the committed intersection's instance shader binding table record offset (rayQueryCommittedInstanceContributionToHitGroupIndex).
		*\return
		*	The record offset.
		*/
		SDW_API ReturnWrapperT< UInt > committedInstanceContributionToHitGroupIndex()const;
		/**
		*\brief
		*	Retrieves the committed intersection's geometry index (rayQueryCommittedGeometryIndex).
		*\return
		*	The geometry index.
		*/
		SDW_API ReturnWrapperT< UInt > committedGeometryIndex()const;
		/**
		*\brief
		*	Retrieves the committed intersection's primitive index (rayQueryCommittedPrimitiveIndex).
		*\return
		*	The primitive index.
		*/
		SDW_API ReturnWrapperT< UInt > committedPrimitiveIndex()const;
		/**
		*\brief
		*	Retrieves the committed intersection's object space ray origin (rayQueryCommittedObjectRayOrigin).
		*\return
		*	The ray origin.
		*/
		SDW_API ReturnWrapperT< Vec3 > committedObjectRayOrigin()const;
		/**
		*\brief
		*	Retrieves the committed intersection's object space ray direction (rayQueryCommittedObjectRayDirection).
		*\return
		*	The ray direction.
		*/
		SDW_API ReturnWrapperT< Vec3 > committedObjectRayDirection()const;
		/**
		*\brief
		*	Retrieves the committed intersection's object to world transform matrix (rayQueryCommittedObjectToWorld).
		*\return
		*	The transform matrix.
		*/
		SDW_API ReturnWrapperT< Mat4x3 > committedObjectToWorld()const;
		/**
		*\brief
		*	Retrieves the committed intersection's world to object transform matrix (rayQueryCommittedWorldToObject).
		*\return
		*	The transform matrix.
		*/
		SDW_API ReturnWrapperT< Mat4x3 > committedWorldToObject()const;
		/**@}*/
		// Hit specific system values
		/**
		*\name
		*	Hit specific system values.
		*\brief
		*	Retrieve the candidate or committed triangle intersection's barycentrics and facing.
		*\return
		*	The requested value.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the candidate triangle intersection's barycentrics (rayQueryCandidateTriangleBarycentrics).
		*\return
		*	The barycentric coordinates.
		*/
		SDW_API ReturnWrapperT< Vec2 > candidateTriangleBarycentrics()const;
		/**
		*\brief
		*	Tells if the candidate triangle intersection is front facing (rayQueryCandidateTriangleFrontFace).
		*\return
		*	The facing status.
		*/
		SDW_API ReturnWrapperT< Boolean > candidateTriangleFrontFace()const;
		/**
		*\brief
		*	Retrieves the committed triangle intersection's barycentrics (rayQueryCommittedTriangleBarycentrics).
		*\return
		*	The barycentric coordinates.
		*/
		SDW_API ReturnWrapperT< Vec2 > committedTriangleBarycentrics()const;
		/**
		*\brief
		*	Tells if the committed triangle intersection is front facing (rayQueryCommittedTriangleFrontFace).
		*\return
		*	The facing status.
		*/
		SDW_API ReturnWrapperT< Boolean > committedTriangleFrontFace()const;
		/**@}*/
	};
}

#endif
