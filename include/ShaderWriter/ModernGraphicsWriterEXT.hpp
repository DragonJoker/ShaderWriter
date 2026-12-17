/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ModernGraphicsWriterEXT_H___
#define ___SDW_ModernGraphicsWriterEXT_H___

#include "ShaderWriter/GraphicsPipelineWriter.hpp"
#include "ShaderWriter/MeshWriterEXT.hpp"
#include "ShaderWriter/TaskWriterEXT.hpp"

namespace sdw
{
	/**
	*\brief
	*	Writer for a whole modern graphics pipeline (task, mesh and fragment shaders), using VK_EXT_mesh_shader.
	*/
	class ModernGraphicsWriterEXT
		: public GraphicsPipelineWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit ModernGraphicsWriterEXT( ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a modern graphics EXT builder, otherwise an ast::Exception is thrown).
		*/
		SDW_API explicit ModernGraphicsWriterEXT( ShaderBuilder & builder );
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
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadOutEXTT< PayloadT > payload
			, TaskEXTMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the task shader entry point, with subgroup builtins.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadOutEXTT< PayloadT > payload
			, TaskEXTSubgroupMainFuncT< PayloadT > const & function );
		/**@}*/
#pragma endregion
		/**
		*\brief
		*	Writes a mesh tasks dispatch statement, from the task shader.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] numGroupsX
		*	The number of mesh work groups, on X axis.
		*\param[in] numGroupsY
		*	The number of mesh work groups, on Y axis.
		*\param[in] numGroupsZ
		*	The number of mesh work groups, on Z axis.
		*\param[in] payload
		*	The task payload sent to the mesh shaders.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void dispatchMesh( UInt numGroupsX
			, UInt numGroupsY
			, UInt numGroupsZ
			, TaskPayloadOutEXTT< PayloadT > const & payload );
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
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader entry point, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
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
		void implementEntryPointT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
#pragma endregion
#pragma endregion
	};
}

#include "ModernGraphicsWriterEXT.inl"

#endif
