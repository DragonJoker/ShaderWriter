/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeTessellationEvaluationIO_H___
#define ___AST_TypeTessellationEvaluationIO_H___
#pragma once

#include "TypeTessellationControlIO.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Tessellation evaluation shader per-patch input type (Kind::eTessellationInputPatch).
	*/
	class TessellationInputPatch
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped patch type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] location
		*	The patch location.
		*/
		SDAST_API TessellationInputPatch( TypePtr type
			, PatchDomain domain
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
		PatchDomain m_domain;
		uint32_t m_location;
	};
	using TessellationInputPatchPtr = TessellationInputPatch *;//!< Pointer to a TessellationInputPatch.

	/**
	*\brief
	*	Tessellation evaluation shader input type (Kind::eTessellationEvaluationInput).
	*/
	class TessellationEvaluationInput
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The wrapped input type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation spacing mode.
		*\param[in] order
		*	The generated primitives winding order.
		*\param[in] inputVertices
		*	The number of input vertices per patch.
		*/
		SDAST_API TessellationEvaluationInput( TypePtr type
			, PatchDomain domain
			, Partitioning partitioning
			, PrimitiveOrdering order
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
		*	Retrieves the generated primitives winding order.
		*\return
		*	The order.
		*/
		PrimitiveOrdering getPrimitiveOrdering()const
		{
			return m_order;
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
		PatchDomain m_domain;
		Partitioning m_partitioning;
		PrimitiveOrdering m_order;
		uint32_t m_inputVertices;
	};
	using TessellationEvaluationInputPtr = TessellationEvaluationInput *;//!< Pointer to a TessellationEvaluationInput.

	/**
	*\brief
	*	Computes the hash of a tessellation input patch type from its components.
	*\param[in] type
	*	The wrapped patch type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] location
	*	The patch location.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, PatchDomain domain
		, uint32_t location );
	/**
	*\brief
	*	Computes the hash of a tessellation evaluation input type from its components.
	*\param[in] type
	*	The wrapped input type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] partitioning
	*	The tessellation spacing mode.
	*\param[in] order
	*	The generated primitives winding order.
	*\param[in] inputVertices
	*	The number of input vertices per patch.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, PatchDomain domain
		, Partitioning partitioning
		, PrimitiveOrdering order
		, uint32_t inputVertices );
}

#endif
