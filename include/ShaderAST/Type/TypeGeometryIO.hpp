/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeGeometryIO_H___
#define ___AST_TypeGeometryIO_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Geometry shader input primitive layout.
	*/
	enum class InputLayout
	{
		ePointList,
		eLineList,
		eLineStrip,
		eTriangleList,
		eTriangleStrip,
		eTriangleFan,
		eLineListWithAdjacency,
		eLineStripWithAdjacency,
		eTriangleListWithAdjacency,
		eTriangleStripWithAdjacency,
	};

	/**
	*\brief
	*	Retrieves the number of vertices per input primitive for a geometry shader input layout.
	*\param[in] layout
	*	The input layout.
	*\return
	*	The vertex count (1 for points, 2 for lines, 3 for triangles, 4 for lines with adjacency, 6 for triangles with adjacency).
	*/
	constexpr uint32_t getArraySize( InputLayout layout )
	{
		switch ( layout )
		{
		case InputLayout::ePointList:
			return 1u;
		case InputLayout::eLineList:
		case InputLayout::eLineStrip:
			return 2u;
		case InputLayout::eTriangleList:
		case InputLayout::eTriangleStrip:
		case InputLayout::eTriangleFan:
			return 3u;
		case InputLayout::eLineListWithAdjacency:
		case InputLayout::eLineStripWithAdjacency:
			return 4u;
		case InputLayout::eTriangleListWithAdjacency:
		case InputLayout::eTriangleStripWithAdjacency:
			return 6u;
		default:
			return 1u;
		}
	}

	/**
	*\brief
	*	Geometry shader input type (Kind::eGeometryInput).
	*/
	struct GeometryInput
		: public Type
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] ptype
		*	The wrapped input type.
		*\param[in] playout
		*	The input primitive layout.
		*/
		SDAST_API GeometryInput( TypePtr ptype
			, InputLayout playout );

		/**
		*\brief
		*	Retrieves the wrapped input type.
		*\return
		*	The input type.
		*/
		TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the input primitive layout.
		*\return
		*	The input layout.
		*/
		InputLayout getLayout()const
		{
			return m_layout;
		}

	private:
		TypePtr m_type{};
		InputLayout m_layout;
	};
	using GeometryInputPtr = GeometryInput *;//!< Pointer to a GeometryInput.

	/**
	*\brief
	*	Computes the hash of a geometry input type from its components.
	*\param[in] type
	*	The wrapped input type.
	*\param[in] layout
	*	The input primitive layout.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, InputLayout layout );

	/**
	*\brief
	*	Geometry shader output primitive layout.
	*/
	enum class OutputLayout
	{
		ePointList,
		eLineStrip,
		eTriangleStrip,
	};

	/**
	*\brief
	*	Geometry shader output type (Kind::eGeometryOutput).
	*/
	struct GeometryOutput
		: public Type
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] ptype
		*	The wrapped output type.
		*\param[in] playout
		*	The output primitive layout.
		*\param[in] pcount
		*	The maximum number of output vertices.
		*/
		SDAST_API GeometryOutput( TypePtr ptype
			, OutputLayout playout
			, uint32_t pcount );

		/**
		*\brief
		*	Retrieves the wrapped output type.
		*\return
		*	The output type.
		*/
		TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the output primitive layout.
		*\return
		*	The output layout.
		*/
		OutputLayout getLayout()const
		{
			return m_layout;
		}

		/**
		*\brief
		*	Retrieves the maximum number of output vertices.
		*\return
		*	The vertex count.
		*/
		uint32_t getCount()const
		{
			return m_count;
		}

	private:
		TypePtr m_type{};
		OutputLayout m_layout;
		uint32_t m_count;
	};
	using GeometryOutputPtr = GeometryOutput *;//!< Pointer to a GeometryOutput.

	/**
	*\brief
	*	Computes the hash of a geometry output type from its components.
	*\param[in] type
	*	The wrapped output type.
	*\param[in] layout
	*	The output primitive layout.
	*\param[in] count
	*	The maximum number of output vertices.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, OutputLayout layout
		, uint32_t count );
}

#endif
