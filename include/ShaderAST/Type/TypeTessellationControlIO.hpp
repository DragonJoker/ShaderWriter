/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeTessellationControlIO_H___
#define ___AST_TypeTessellationControlIO_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Tessellation patch domain.
	*/
	enum class PatchDomain
	{
		eIsolines,
		eTriangles,
		eQuads,
	};

	/**
	*\brief
	*	Tessellation spacing (partitioning) mode.
	*/
	enum class Partitioning
	{
		eEqual,
		eFractionalEven,
		eFractionalOdd,
	};

	/**
	*\brief
	*	Tessellation generated primitives winding order.
	*/
	enum class PrimitiveOrdering
	{
		eCW,
		eCCW,
	};

	/**
	*\brief
	*	Output primitives topology (used by tessellation and mesh shaders).
	*/
	enum class OutputTopology
	{
		ePoint,
		eLine,
		eTriangle,
		eQuad,
	};

	/**
	*\brief
	*	Tessellation control shader per-patch output type (Kind::eTessellationOutputPatch).
	*/
	class TessellationOutputPatch
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped patch type.
		*\param[in] location
		*	The patch location.
		*/
		SDAST_API TessellationOutputPatch( TypePtr type
			, uint32_t location );

		/**
		*\brief
		*	Retrieves the wrapped patch type.
		*\return
		*	The patch type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the patch location.
		*\return
		*	The location.
		*/
		uint32_t getLocation()const
		{
			return m_location;
		}

	private:
		TypePtr m_type{};
		uint32_t m_location;
	};
	using TessellationOutputPatchPtr = TessellationOutputPatch *;//!< Pointer to a TessellationOutputPatch.

	/**
	*\brief
	*	Tessellation control shader input type (Kind::eTessellationControlInput).
	*/
	class TessellationControlInput
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] inputVertices
		*	The number of input vertices per patch.
		*/
		SDAST_API TessellationControlInput( TypePtr type
			, uint32_t inputVertices );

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
		*	Retrieves the number of input vertices per patch.
		*\return
		*	The vertex count.
		*/
		uint32_t getInputVertices()const
		{
			return m_inputVertices;
		}

	private:
		TypePtr m_type{};
		uint32_t m_inputVertices;
	};
	using TessellationControlInputPtr = TessellationControlInput *;//!< Pointer to a TessellationControlInput.

	/**
	*\brief
	*	Tessellation control shader output type (Kind::eTessellationControlOutput).
	*/
	class TessellationControlOutput
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped output type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation spacing mode.
		*\param[in] topology
		*	The output primitives topology.
		*\param[in] order
		*	The generated primitives winding order.
		*\param[in] outputVertices
		*	The number of output vertices per patch.
		*/
		SDAST_API TessellationControlOutput( TypePtr type
			, PatchDomain domain
			, Partitioning partitioning
			, OutputTopology topology
			, PrimitiveOrdering order
			, uint32_t outputVertices );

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
		*	Retrieves the patch domain.
		*\return
		*	The domain.
		*/
		PatchDomain getDomain()const
		{
			return m_domain;
		}

		/**
		*\brief
		*	Retrieves the tessellation spacing mode.
		*\return
		*	The partitioning.
		*/
		Partitioning getPartitioning()const
		{
			return m_partitioning;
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
		*	Retrieves the generated primitives winding order.
		*\return
		*	The order.
		*/
		PrimitiveOrdering getOrder()const
		{
			return m_order;
		}

		/**
		*\brief
		*	Retrieves the number of output vertices per patch.
		*\return
		*	The vertex count.
		*/
		uint32_t getOutputVertices()const
		{
			return m_outputVertices;
		}

	private:
		TypePtr m_type{};
		PatchDomain m_domain;
		Partitioning m_partitioning;
		OutputTopology m_topology;
		PrimitiveOrdering m_order;
		uint32_t m_outputVertices;
	};
	using TessellationControlOutputPtr = TessellationControlOutput *;//!< Pointer to a TessellationControlOutput.

	/**
	*\brief
	*	Computes the hash of a tessellation control output type from its components.
	*\param[in] type
	*	The wrapped output type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] partitioning
	*	The tessellation spacing mode.
	*\param[in] topology
	*	The output primitives topology.
	*\param[in] order
	*	The generated primitives winding order.
	*\param[in] outputVertices
	*	The number of output vertices per patch.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, PatchDomain domain
		, Partitioning partitioning
		, OutputTopology topology
		, PrimitiveOrdering order
		, uint32_t outputVertices );
}

#endif
