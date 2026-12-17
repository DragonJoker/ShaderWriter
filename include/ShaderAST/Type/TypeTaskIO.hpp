/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeTaskIO_H___
#define ___AST_TypeTaskIO_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Task shader output payload type, NV extension flavour (Kind::eTaskPayloadNV).
	*/
	class TaskPayloadNV
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped payload type.
		*/
		SDAST_API explicit TaskPayloadNV( TypePtr type );

		/**
		*\brief
		*	Retrieves the wrapped payload type.
		*\return
		*	The payload type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

	private:
		TypePtr m_type{};
	};
	using TaskPayloadNVPtr = TaskPayloadNV *;//!< Pointer to a TaskPayloadNV.

	/**
	*\brief
	*	Task shader output payload type (Kind::eTaskPayload).
	*/
	class TaskPayload
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped payload type.
		*/
		SDAST_API explicit TaskPayload( TypePtr type );

		/**
		*\brief
		*	Retrieves the wrapped payload type.
		*\return
		*	The payload type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

	private:
		TypePtr m_type{};
	};
	using TaskPayloadPtr = TaskPayload *;//!< Pointer to a TaskPayload.
}

#endif
