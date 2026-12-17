/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ModernGraphicsWriterNV_H___
#define ___SDW_ModernGraphicsWriterNV_H___

#include "ShaderWriter/GraphicsPipelineWriter.hpp"
#include "ShaderWriter/MeshWriterNV.hpp"
#include "ShaderWriter/TaskWriterNV.hpp"

namespace sdw
{
	/**
	*\brief
	*	Writer for a whole modern graphics pipeline (task, mesh and fragment shaders), using VK_NV_mesh_shader.
	*/
	class ModernGraphicsWriterNV
		: public GraphicsPipelineWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit ModernGraphicsWriterNV( ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a modern graphics NV builder, otherwise an ast::Exception is thrown).
		*/
		SDW_API explicit ModernGraphicsWriterNV( ShaderBuilder & builder );
		using GraphicsPipelineWriter::implementEntryPoint;
		using GraphicsPipelineWriter::implementEntryPointT;
#pragma region Task Shader
#pragma region Entry point declaration
		/**
		*\name
		*	Task shader entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the task shader entry point.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] taskCount
		*	The task shader work group size (on X axis, Y and Z are 1).
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementEntryPointT( uint32_t taskCount
			, TaskPayloadOutNVT< PayloadT > payload
			, TaskNVMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the task shader entry point, with subgroup builtins.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] taskCount
		*	The task shader work group size (on X axis, Y and Z are 1).
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementEntryPointT( uint32_t taskCount
			, TaskPayloadOutNVT< PayloadT > payload
			, TaskNVSubgroupMainFuncT< PayloadT > const & function );
		/**@}*/
#pragma endregion
		/**
		*\brief
		*	Writes a mesh tasks dispatch (NV), from the task shader.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] numGroups
		*	The number of mesh tasks.
		*\param[in] payload
		*	The task payload sent to the mesh shaders.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void dispatchMesh( UInt numGroups
			, TaskPayloadOutNVT< PayloadT > const & payload );
#pragma endregion
#pragma region Mesh Shader
#pragma region Points
		/**
		*\name
		*	Mesh shader entry point declaration, for points topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader entry point, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
#pragma endregion
#pragma region Lines
		/**
		*\name
		*	Mesh shader entry point declaration, for lines topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader entry point, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
#pragma endregion
#pragma region Triangles
		/**
		*\name
		*	Mesh shader entry point declaration, for triangles topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader entry point, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] numGroups
		*	The mesh shader work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementEntryPointT( uint32_t numGroups
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
#pragma endregion
#pragma endregion
	};
}

#include "ModernGraphicsWriterNV.inl"

#endif
