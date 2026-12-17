/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeRayPayload_H___
#define ___AST_TypeRayPayload_H___
#pragma once

#include "Type.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Ray tracing payload type (Kind::eRayPayload), wrapping a data type bound to a payload location.
	*/
	class RayPayload
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] dataType
		*	The wrapped data type.
		*\param[in] location
		*	The ray payload location.
		*/
		SDAST_API RayPayload( TypePtr dataType
			, uint32_t location );

		/**
		*\brief
		*	Retrieves the kind of the wrapped data type.
		*\return
		*	The wrapped data type's kind (use getRawKind() to get Kind::eRayPayload).
		*/
		Kind getKind()const noexcept override
		{
			return m_dataType->getKind();
		}

		/**
		*\brief
		*	Retrieves the wrapped data type.
		*\return
		*	The data type.
		*/
		TypePtr getDataType()const
		{
			return m_dataType;
		}

		/**
		*\brief
		*	Retrieves the ray payload location.
		*\return
		*	The location.
		*/
		uint32_t getLocation()const
		{
			return m_location;
		}

	private:
		TypePtr m_dataType{};
		uint32_t m_location;
	};
	using RayPayloadPtr = RayPayload *;//!< Pointer to a RayPayload.
}

#endif
