/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayDesc_H___
#define ___SDW_RayDesc_H___
#pragma once

#include "ShaderWriter/BaseTypes/Float.hpp"
#include "ShaderWriter/CompositeTypes/StructInstance.hpp"
#include "ShaderWriter/VecTypes/Vec3.hpp"

#include <functional>

namespace sdw
{
	/**
	*\brief
	*	Ray description, used by ray tracing intrinsics.
	*/
	struct RayDesc
		: public StructInstance
	{
	public:
		SDW_DeclStructInstance( SDW_INL_API, RayDesc );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The instance expression.
		*\param[in] enabled
		*	Tells if the instance is enabled.
		*/
		SDW_API RayDesc( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\param[in] cache
		*	The types cache.
		*\return
		*	The RayDesc type from the cache.
		*/
		SDW_API static sdw::type::RayDescPtr makeType( sdw::type::TypesCache & cache );

		sdw::Vec3 origin; //!< The ray origin.
		sdw::Float tMin; //!< The minimal ray distance.
		sdw::Vec3 direction; //!< The ray direction.
		sdw::Float tMax; //!< The maximal ray distance.
	};
}

#endif
