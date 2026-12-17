/*
See LICENSE file in root folder
*/
#ifndef ___SDW_MeshWriterNV_H___
#define ___SDW_MeshWriterNV_H___

#include "ShaderWriter/MeshWriterEXT.hpp"
#include "ShaderWriter/BaseTypes/TaskPayloadNV.hpp"

namespace sdw
{
	/**
	*\name
	*	Mesh.
	*/
	/**@{*/
	/**
	*	Holds input intrinsics for a mesh shader.
	*/
	struct MeshInNV
		: public StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the mesh input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API MeshInNV( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );
		/**
		*\brief
		*	Constructor, registers the mesh input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*/
		SDW_API MeshInNV( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ );

		/**
		*\brief
		*	Creates the mesh input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		//! in uint  gl_MeshViewCountNV;
		UInt32 const meshViewCount;
		//! in uint  gl_MeshViewIndicesNV[];
		Array< UInt32 > const meshViewIndices;
		//! in uint  gl_DrawID;
		UInt32 const drawID;
		//! const uvec3 gl_WorkGroupSize;
		UInt32 const workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		UInt32 const workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		UInt32 const localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		UInt32 const globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		UInt32 const localInvocationIndex;
	};
	/**
	*	Holds input data for a mesh subgroup shader.
	*/
	struct MeshSubgroupInNV
		: private MeshInNV
	{
		/**
		*\brief
		*	Constructor, registers the mesh subgroup input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*/
		SDW_API MeshSubgroupInNV( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the mesh subgroup input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API MeshSubgroupInNV( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the mesh subgroup input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		using MeshInNV::updateExpr;
		using MeshInNV::getType;
		using MeshInNV::getExpr;
		using MeshInNV::getWriter;
		using MeshInNV::getBuilder;
		using MeshInNV::isEnabled;

		using MeshInNV::meshViewCount;	//!< in uint gl_MeshViewCountNV.
		//! in uint  gl_MeshViewIndicesNV[];
		using MeshInNV::meshViewIndices;
		//! in uint  gl_DrawID;
		using MeshInNV::drawID;
		//! const uvec3 gl_WorkGroupSize;
		using MeshInNV::workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		using MeshInNV::workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		using MeshInNV::localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		using MeshInNV::globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		using MeshInNV::localInvocationIndex;

		//! in uint gl_NumSubgroups;
		UInt32 const numSubgroups;
		//! in uint gl_SubgroupID;
		UInt32 const subgroupID;
		//! in uint gl_SubgroupSize;
		UInt32 const subgroupSize;
		//! in uint gl_SubgroupInvocationID;
		UInt32 const subgroupInvocationID;
		//! in uvec4 gl_SubgroupEqMask;
		U32Vec4 const subgroupEqMask;
		//! const uvec4 gl_SubgroupGeMask;
		U32Vec4 const subgroupGeMask;
		//! const uvec4 gl_SubgroupGtMask;
		U32Vec4 const subgroupGtMask;
		//! const uvec4 gl_SubgroupLeMask;
		U32Vec4 const subgroupLeMask;
		//! const uvec4 gl_SubgroupLtMask;
		U32Vec4 const subgroupLtMask;
	};
	/**@}*/
	/**
	*\name
	*	Mesh outputs.
	*/
	/**@{*/
	/**
	*	Prevents per primitive and per vertex outputs to be registered using the same base type
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::OutputTopology TopologyT >
	struct TopologyNVOutT
		: public OutputT< EntryPoint::eMeshNV, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eMeshNV, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the per primitive output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TopologyNVOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the I/O struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		//! in uint  gl_PrimitiveIndicesNV[];
		PrimitiveIndexTypeT< TopologyT > primitiveIndex;
	};
	/**
	*	Holds per primitive data
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::OutputTopology TopologyT >//!  limited to points, lines or triangles
	struct MeshNVPrimitiveOutT
		: public TopologyNVOutT< DataT, TopologyT >
	{
		static constexpr ast::var::Flag FlagT = TopologyNVOutT< DataT, TopologyT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the per primitive output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		MeshNVPrimitiveOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the I/O struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		//!  int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;
		//!  int gl_Layer / SV_RenderTargetArrayIndex;
		Int32 layer;
		//!  int gl_ViewportIndex / SV_ViewportArrayIndex;
		Int32 viewportIndex;
		//!  int gl_ViewportMask[];          //!  NV_viewport_array2
		Array< Int32 > viewportMask;
	};
	/**
	*	Holds list of per primitive data
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::OutputTopology TopologyT >//!  limited to points, lines or triangles
	struct MeshNVPrimitiveListOutT
		: public Array< MeshNVPrimitiveOutT< DataT, TopologyT > >
	{
		static constexpr ast::var::Flag FlagT = MeshNVPrimitiveOutT< DataT, TopologyT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the mesh primitives output array variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		MeshNVPrimitiveListOutT( ShaderWriter & writer
			, uint32_t maxPrimitives
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the mesh primitives output array variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		MeshNVPrimitiveListOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Writes a call to setMeshOutputCountsNV, setting the actual number of output vertices and primitives.
		*\param[in] numVertices
		*	The number of output vertices.
		*\param[in] numPrimitives
		*	The number of output primitives.
		*/
		void setMeshOutputCounts( UInt32 const & numVertices
			, UInt32 const & numPrimitives );

		/**
		*\brief
		*	Creates the element I/O struct type.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};

	/**
	*\brief
	*	Mesh shader primitives output, for points topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using PointsMeshNVPrimitiveListOutT = MeshNVPrimitiveListOutT< DataT, ast::type::OutputTopology::ePoint >;
	/**
	*\brief
	*	Mesh shader primitives output, for lines topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LinesMeshNVPrimitiveListOutT = MeshNVPrimitiveListOutT< DataT, ast::type::OutputTopology::eLine >;
	/**
	*\brief
	*	Mesh shader primitives output, for triangles topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesMeshNVPrimitiveListOutT = MeshNVPrimitiveListOutT< DataT, ast::type::OutputTopology::eTriangle >;

	using PointsMeshNVPrimitiveListOut = PointsMeshNVPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for points topology, without user data.
	using LinesMeshNVPrimitiveListOut = LinesMeshNVPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for lines topology, without user data.
	using TrianglesMeshNVPrimitiveListOut = TrianglesMeshNVPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for triangles topology, without user data.
	/**@}*/
	/**
	*\name
	*	Mesh shader entry point types.
	*/
	/**@{*/
	/**
	*\brief
	*	The mesh shader main function signature.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*\tparam TopologyT
	*	The output topology.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT
		, ast::type::OutputTopology TopologyT >
	using MeshNVMainFuncT = std::function< void( MeshInNV
		, TaskPayloadInNVT< PayloadT >
		, MeshVertexListOutT< VertexT >
		, MeshNVPrimitiveListOutT< PrimitiveT, TopologyT > ) >;
	/**
	*\brief
	*	The mesh shader main function signature, with subgroup builtins.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*\tparam VertexT
	*	The user defined per vertex output data type.
	*\tparam PrimitiveT
	*	The user defined per primitive output data type.
	*\tparam TopologyT
	*	The output topology.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT
		, template< ast::var::Flag FlagT > typename VertexT
		, template< ast::var::Flag FlagT > typename PrimitiveT
		, ast::type::OutputTopology TopologyT >
	using MeshNVSubgroupMainFuncT = std::function< void( MeshSubgroupInNV
		, TaskPayloadInNVT< PayloadT >
		, MeshVertexListOutT< VertexT >
		, MeshNVPrimitiveListOutT< PrimitiveT, TopologyT > ) >;

	/**
	*\brief
	*	The mesh shader main function signature, for points topology.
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
	using PointsMeshNVMainFuncT = MeshNVMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::ePoint >;
	/**
	*\brief
	*	The mesh shader main function signature, for lines topology.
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
	using LinesMeshNVMainFuncT = MeshNVMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eLine >;
	/**
	*\brief
	*	The mesh shader main function signature, for triangles topology.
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
	using TrianglesMeshNVMainFuncT = MeshNVMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eTriangle >;
	/**
	*\brief
	*	The mesh shader main function signature, with subgroup builtins, for points topology.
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
	using PointsMeshNVSubgroupMainFuncT = MeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::ePoint >;
	/**
	*\brief
	*	The mesh shader main function signature, with subgroup builtins, for lines topology.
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
	using LinesMeshNVSubgroupMainFuncT = MeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eLine >;
	/**
	*\brief
	*	The mesh shader main function signature, with subgroup builtins, for triangles topology.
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
	using TrianglesMeshNVSubgroupMainFuncT = MeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eTriangle >;
	/**@}*/

	/**
	*\brief
	*	Shader writer for mesh shaders (VK_NV_mesh_shader).
	*/
	class MeshWriterNV
		: public EntryPointWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit MeshWriterNV( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a mesh NV or modern graphics NV builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit MeshWriterNV( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit MeshWriterNV( ShaderAllocator * allocator = nullptr )
			: MeshWriterNV{ uint32_t( 0u ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] flag
		*	The entry point function flag.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit MeshWriterNV( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: MeshWriterNV{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a mesh NV or modern graphics NV builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		MeshWriterNV( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: MeshWriterNV{ builder, uint32_t( flag ) }
		{
		}
		/**
		*\name
		*	Entry point declaration, for points topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader's main function, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for points topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
		/**
		*\name
		*	Entry point declaration, for lines topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader's main function, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for lines topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
		/**
		*\name
		*	Entry point declaration, for triangles topology.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the mesh shader's main function, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshNVMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**
		*\brief
		*	Implements the mesh shader's main function, with subgroup builtins, for triangles topology.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\tparam VertexT
		*	The user defined per vertex output data type.
		*\tparam PrimitiveT
		*	The user defined per primitive output data type.
		*\param[in] localSizeX
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payloadIn
		*	The task payload input.
		*\param[out] verticesOut
		*	The vertices output.
		*\param[out] primitivesOut
		*	The primitives output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, TaskPayloadInNVT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshNVPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshNVSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
	};
}

#include "MeshWriterNV.inl"

#endif
