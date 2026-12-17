/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TaskWriter_H___
#define ___SDW_TaskWriter_H___

#include "ShaderWriterPrerequisites.hpp"

#if !defined( SDW_PreferredMeshShadingExtension )
#	error "You must define SDW_PreferredMeshShadingExtension to either SDW_MeshShadingEXT or SDW_MeshShadingNV"
#endif

#if SDW_PreferredMeshShadingExtension == SDW_MeshShadingEXT
#	include "ShaderWriter/TaskWriterEXT.hpp"
#else
#	include "ShaderWriter/TaskWriterNV.hpp"
#endif

namespace sdw
{
#if SDW_PreferredMeshShadingExtension == SDW_MeshShadingEXT
/**
*\brief
*	Expands to the task shader work group size arguments expected by TaskWriter::implementMainT (x, y, z for EXT).
*/
#	define SDW_TaskLocalSize( x, y, z ) x, y, z
/**
*\brief
*	Expands to the mesh tasks dispatch size arguments (x, y, z for EXT).
*/
#	define SDW_TaskDispatch( x, y, z ) x, y, z

	using TaskWriter = sdw::TaskWriterEXT;	//!< The preferred task shader writer (TaskWriterEXT).

	/**
	*\brief
	*	The preferred task payload output type.
	*\tparam DataT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TaskPayloadOutT = sdw::TaskPayloadOutEXTT< DataT >;
	/**
	*\brief
	*	The preferred task payload input type.
	*\tparam DataT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TaskPayloadInT = sdw::TaskPayloadInEXTT< DataT >;

	using TaskPayloadOut = TaskPayloadOutEXT;	//!< The preferred task payload output type, without user data.
	using TaskPayloadIn = TaskPayloadInEXT;	//!< The preferred task payload input type, without user data.

	using TaskIn = TaskInEXT;	//!< The preferred task shader input (TaskInEXT).
	using TaskSubgroupIn = TaskSubgroupInEXT;	//!< The preferred task shader subgroup input (TaskSubgroupInEXT).

	/**
	*\brief
	*	The preferred task shader main function signature.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskMainFuncT = TaskEXTMainFuncT< PayloadT >;
	/**
	*\brief
	*	The preferred task shader main function signature, with subgroup builtins.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskSubgroupMainFuncT = TaskEXTSubgroupMainFuncT< PayloadT >;

	using TaskMainFunc = TaskEXTMainFunc;	//!< The preferred task shader main function signature, without payload user data.
	using TaskSubgroupMainFunc = TaskEXTSubgroupMainFunc;	//!< The preferred task shader main function signature, with subgroup builtins, without payload user data.

	/**
	*\brief
	*	Dispatches mesh tasks using the given payload (numTasks x 1 x 1 work groups).
	*\tparam DataT
	*	The user defined task payload data type.
	*\param[in] payload
	*	The task payload.
	*\param[in] numTasks
	*	The number of mesh tasks.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	void dispatchMesh( TaskPayloadOutT< DataT > const & payload
		, sdw::UInt const & numTasks )
	{
		payload.dispatchMesh( numTasks, 1_u, 1_u );
	}
#else
/**
*\brief
*	Expands to the task shader work group size arguments expected by TaskWriter::implementMainT (x * y * z for NV).
*/
#	define SDW_TaskLocalSize( x, y, z ) x * y * z
/**
*\brief
*	Expands to the mesh tasks dispatch size arguments (x * y * z for NV).
*/
#	define SDW_TaskDispatch( x, y, z ) x * y * z

	using TaskWriter = sdw::TaskWriterNV;	//!< The preferred task shader writer (TaskWriterNV).

	/**
	*\brief
	*	The preferred task payload output type.
	*\tparam DataT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TaskPayloadOutT = sdw::TaskPayloadOutNVT< DataT >;
	/**
	*\brief
	*	The preferred task payload input type.
	*\tparam DataT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TaskPayloadInT = sdw::TaskPayloadInNVT< DataT >;

	using TaskPayloadOut = TaskPayloadOutNV;	//!< The preferred task payload output type, without user data.
	using TaskPayloadIn = TaskPayloadInNV;	//!< The preferred task payload input type, without user data.

	using TaskIn = TaskInNV;	//!< The preferred task shader input (TaskInNV).
	using TaskSubgroupIn = TaskSubgroupInNV;	//!< The preferred task shader subgroup input (TaskSubgroupInNV).

	/**
	*\brief
	*	The preferred task shader main function signature.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskMainFuncT = TaskNVMainFuncT< PayloadT >;
	/**
	*\brief
	*	The preferred task shader main function signature, with subgroup builtins.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskSubgroupMainFuncT = TaskNVSubgroupMainFuncT< PayloadT >;

	using TaskMainFunc = TaskNVMainFunc;	//!< The preferred task shader main function signature, without payload user data.
	using TaskSubgroupMainFunc = TaskNVSubgroupMainFunc;	//!< The preferred task shader main function signature, with subgroup builtins, without payload user data.

	/**
	*\brief
	*	Dispatches mesh tasks using the given payload (numTasks mesh tasks).
	*\tparam DataT
	*	The user defined task payload data type.
	*\param[in] payload
	*	The task payload.
	*\param[in] numTasks
	*	The number of mesh tasks.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	void dispatchMesh( TaskPayloadOutT< DataT > const & payload
		, sdw::UInt const & numTasks )
	{
		payload.dispatchMesh( numTasks );
	}

#endif
}

#endif
