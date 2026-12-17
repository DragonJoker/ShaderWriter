/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeHitAttribute_H___
#define ___AST_TypeHitAttribute_H___
#pragma once

#include "Type.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Ray tracing hit attribute type (Kind::eHitAttribute), wrapping a data type.
	*/
	class HitAttribute
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] dataType
		*	The wrapped data type.
		*/
		SDAST_API explicit HitAttribute( TypePtr dataType );

		/**
		*\brief
		*	Retrieves the kind of the wrapped data type.
		*\return
		*	The wrapped data type's kind (use getRawKind() to get Kind::eHitAttribute).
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

	private:
		TypePtr m_dataType{};
	};
	using HitAttributePtr = HitAttribute *;//!< Pointer to a HitAttribute.
}

#endif
