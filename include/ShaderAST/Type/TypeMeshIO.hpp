/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeMeshIO_H___
#define ___AST_TypeMeshIO_H___
#pragma once

#include "TypeTessellationControlIO.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Mesh shader incoming task payload type, NV extension flavour (Kind::eTaskPayloadInNV).
	*/
	class TaskPayloadInNV
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped payload type.
		*/
		SDAST_API explicit TaskPayloadInNV( TypePtr type );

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
	using TaskPayloadInNVPtr = TaskPayloadInNV *;//!< Pointer to a TaskPayloadInNV.

	/**
	*\brief
	*	Mesh shader incoming task payload type (Kind::eTaskPayloadIn).
	*/
	class TaskPayloadIn
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped payload type.
		*/
		SDAST_API explicit TaskPayloadIn( TypePtr type );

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
	using TaskPayloadInPtr = TaskPayloadIn *;//!< Pointer to a TaskPayloadIn.

	/**
	*\brief
	*	Mesh shader per-vertex output type (Kind::eMeshVertexOutput).
	*/
	class MeshVertexOutput
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*/
		SDAST_API MeshVertexOutput( TypePtr type
			, uint32_t maxVertices );

		/**
		*\brief
		*	Retrieves the wrapped output type.
		*\return
		*	The output type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the maximum number of output vertices.
		*\return
		*	The maximum vertex count.
		*/
		uint32_t getMaxVertices()const
		{
			return m_maxVertices;
		}

	private:
		TypePtr m_type{};
		uint32_t m_maxVertices;
	};
	using MeshVertexOutputPtr = MeshVertexOutput *;//!< Pointer to a MeshVertexOutput.

	/**
	*\brief
	*	Mesh shader per-primitive output type (Kind::eMeshPrimitiveOutput).
	*/
	class MeshPrimitiveOutput
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] topology
		*	The output primitives topology.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*/
		SDAST_API MeshPrimitiveOutput( TypePtr type
			, OutputTopology topology
			, uint32_t maxPrimitives );

		/**
		*\brief
		*	Retrieves the wrapped output type.
		*\return
		*	The output type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the output primitives topology.
		*\return
		*	The topology.
		*/
		OutputTopology getTopology()const
		{
			return m_topology;
		}

		/**
		*\brief
		*	Retrieves the maximum number of output primitives.
		*\return
		*	The maximum primitive count.
		*/
		uint32_t getMaxPrimitives()const
		{
			return m_maxPrimitives;
		}

	private:
		TypePtr m_type{};
		OutputTopology m_topology;
		uint32_t m_maxPrimitives;
	};
	using MeshPrimitiveOutputPtr = MeshPrimitiveOutput *;//!< Pointer to a MeshPrimitiveOutput.

	/**
	*\brief
	*	Computes the hash of a mesh primitive output type from its components.
	*\param[in] type
	*	The wrapped output type.
	*\param[in] topology
	*	The output primitives topology.
	*\param[in] maxPrimitives
	*	The maximum number of output primitives.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, OutputTopology topology
		, uint32_t maxPrimitives );
}

#endif
