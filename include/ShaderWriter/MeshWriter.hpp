/*
See LICENSE file in root folder
*/
#ifndef ___SDW_MeshWriter_H___
#define ___SDW_MeshWriter_H___

#if !defined( SDW_PreferredMeshShadingExtension )
#	error "You must define SDW_PreferredMeshShadingExtension to either SDW_MeshShadingEXT or SDW_MeshShadingNV"
#endif

#if SDW_PreferredMeshShadingExtension == SDW_MeshShadingEXT
#	include "ShaderWriter/MeshWriterEXT.hpp"
#else
#	include "ShaderWriter/MeshWriterNV.hpp"
#endif

namespace sdw
{
#if SDW_PreferredMeshShadingExtension == SDW_MeshShadingEXT
/**
*\brief
*	Expands to the mesh shader work group size arguments expected by MeshWriter::implementMainT (x, y, z for EXT).
*/
#	define SDW_MeshLocalSize( x, y, z ) x, y, z

	using MeshWriter = MeshWriterEXT;	//!< The preferred mesh shader writer (MeshWriterEXT).

	using MeshIn = sdw::MeshInEXT;	//!< The preferred mesh shader input (MeshInEXT).
	using MeshSubgroupIn = sdw::MeshSubgroupInEXT;	//!< The preferred mesh shader subgroup input (MeshSubgroupInEXT).

	/**
	*\brief
	*	The preferred mesh shader primitives output, for points topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using PointsMeshPrimitiveListOutT = PointsMeshEXTPrimitiveListOutT< DataT >;
	/**
	*\brief
	*	The preferred mesh shader primitives output, for lines topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LinesMeshPrimitiveListOutT = LinesMeshEXTPrimitiveListOutT< DataT >;
	/**
	*\brief
	*	The preferred mesh shader primitives output, for triangles topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesMeshPrimitiveListOutT = TrianglesMeshEXTPrimitiveListOutT< DataT >;

	using PointsMeshPrimitiveListOut = PointsMeshEXTPrimitiveListOut;	//!< The preferred mesh shader primitives output, for points topology, without user data.
	using LinesMeshPrimitiveListOut = LinesMeshEXTPrimitiveListOut;	//!< The preferred mesh shader primitives output, for lines topology, without user data.
	using TrianglesMeshPrimitiveListOut = TrianglesMeshEXTPrimitiveListOut;	//!< The preferred mesh shader primitives output, for triangles topology, without user data.

	/**
	*\brief
	*	The preferred mesh shader main function signature, for points topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using PointsMeshMainFuncT = PointsMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, for lines topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using LinesMeshMainFuncT = LinesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, for triangles topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using TrianglesMeshMainFuncT = TrianglesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for points topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using PointsMeshSubgroupMainFuncT = PointsMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for lines topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using LinesMeshSubgroupMainFuncT = LinesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for triangles topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using TrianglesMeshSubgroupMainFuncT = TrianglesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
#else
/**
*\brief
*	Expands to the mesh shader work group size arguments expected by MeshWriter::implementMainT (x * y * z for NV).
*/
#	define SDW_MeshLocalSize( x, y, z ) x * y * z

	using MeshWriter = sdw::MeshWriterNV;	//!< The preferred mesh shader writer (MeshWriterNV).

	using MeshIn = sdw::MeshInNV;	//!< The preferred mesh shader input (MeshInNV).
	using MeshSubgroupIn = sdw::MeshSubgroupInNV;	//!< The preferred mesh shader subgroup input (MeshSubgroupInNV).

	/**
	*\brief
	*	The preferred mesh shader primitives output, for points topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using PointsMeshPrimitiveListOutT = PointsMeshNVPrimitiveListOutT< DataT >;
	/**
	*\brief
	*	The preferred mesh shader primitives output, for lines topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LinesMeshPrimitiveListOutT = LinesMeshNVPrimitiveListOutT< DataT >;
	/**
	*\brief
	*	The preferred mesh shader primitives output, for triangles topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesMeshPrimitiveListOutT = TrianglesMeshNVPrimitiveListOutT< DataT >;

	using PointsMeshPrimitiveListOut = PointsMeshNVPrimitiveListOut;	//!< The preferred mesh shader primitives output, for points topology, without user data.
	using LinesMeshPrimitiveListOut = LinesMeshNVPrimitiveListOut;	//!< The preferred mesh shader primitives output, for lines topology, without user data.
	using TrianglesMeshPrimitiveListOut = TrianglesMeshNVPrimitiveListOut;	//!< The preferred mesh shader primitives output, for triangles topology, without user data.

	/**
	*\brief
	*	The preferred mesh shader main function signature, for points topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using PointsMeshMainFuncT = PointsMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, for lines topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using LinesMeshMainFuncT = LinesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, for triangles topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using TrianglesMeshMainFuncT = TrianglesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for points topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using PointsMeshSubgroupMainFuncT = PointsMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for lines topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using LinesMeshSubgroupMainFuncT = LinesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
	/**
	*\brief
	*	The preferred mesh shader main function signature, with subgroup builtins, for triangles topology.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT >
	using TrianglesMeshSubgroupMainFuncT = TrianglesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT >;
#endif
}

#endif
