/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeComputeIO_H___
#define ___AST_TypeComputeIO_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Compute shader input type (Kind::eComputeInput), holding the workgroup local sizes.
	*/
	struct ComputeInput
		: public Type
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] localSizeX
		*	The workgroup local size on X.
		*\param[in] localSizeY
		*	The workgroup local size on Y.
		*\param[in] localSizeZ
		*	The workgroup local size on Z.
		*/
		SDAST_API ComputeInput( TypePtr type
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ );

		/**
		*\brief
		*	Retrieves the wrapped input type.
		*\return
		*	The input type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the workgroup local size on X.
		*\return
		*	The local size on X.
		*/
		uint32_t getLocalSizeX()const
		{
			return m_localSizeX;
		}

		/**
		*\brief
		*	Retrieves the workgroup local size on Y.
		*\return
		*	The local size on Y.
		*/
		uint32_t getLocalSizeY()const
		{
			return m_localSizeY;
		}

		/**
		*\brief
		*	Retrieves the workgroup local size on Z.
		*\return
		*	The local size on Z.
		*/
		uint32_t getLocalSizeZ()const
		{
			return m_localSizeZ;
		}

	private:
		TypePtr m_type{};
		uint32_t m_localSizeX;
		uint32_t m_localSizeY;
		uint32_t m_localSizeZ;
	};
	using ComputeInputPtr = ComputeInput *;//!< Pointer to a ComputeInput.

	/**
	*\brief
	*	Computes the hash of a compute input type from its components.
	*\param[in] type
	*	The wrapped input type.
	*\param[in] localSizeX
	*	The workgroup local size on X.
	*\param[in] localSizeY
	*	The workgroup local size on Y.
	*\param[in] localSizeZ
	*	The workgroup local size on Z.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, uint32_t localSizeX
		, uint32_t localSizeY
		, uint32_t localSizeZ );
}

#endif
