/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeCallableData_H___
#define ___AST_TypeCallableData_H___
#pragma once

#include "Type.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Callable data type (Kind::eCallableData), wrapping a data type bound to a callable data location.
	*/
	class CallableData
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] dataType
		*	The wrapped data type.
		*\param[in] location
		*	The callable data location.
		*/
		SDAST_API CallableData( TypePtr dataType
			, uint32_t location );

		/**
		*\brief
		*	Retrieves the kind of the wrapped data type.
		*\return
		*	The wrapped data type's kind (use getRawKind() to get Kind::eCallableData).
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
		*	Retrieves the callable data location.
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
	using CallableDataPtr = CallableData *;//!< Pointer to a CallableData.
}

#endif
