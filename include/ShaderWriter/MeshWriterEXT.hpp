/*
See LICENSE file in root folder
*/
#ifndef ___SDW_MeshWriterEXT_H___
#define ___SDW_MeshWriterEXT_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/BaseTypes/TaskPayloadEXT.hpp"
#include "ShaderWriter/BaseTypes/UInt.hpp"
#include "ShaderWriter/CompositeTypes/PerVertex.hpp"
#include "ShaderWriter/CompositeTypes/StructInstance.hpp"
#include "ShaderWriter/VecTypes/Vec3.hpp"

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
	struct MeshInEXT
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
		SDW_API MeshInEXT( ShaderWriter & writer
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
		SDW_API MeshInEXT( ShaderWriter & writer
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
		U32Vec3 const workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		U32Vec3 const workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		U32Vec3 const localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		U32Vec3 const globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		UInt32 const localInvocationIndex;
	};
	/**
	*	Holds input data for a mesh subgroup shader.
	*/
	struct MeshSubgroupInEXT
		: private MeshInEXT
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
		SDW_API MeshSubgroupInEXT( ShaderWriter & writer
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
		SDW_API MeshSubgroupInEXT( ShaderWriter & writer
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

		using MeshInEXT::updateExpr;
		using MeshInEXT::getType;
		using MeshInEXT::getExpr;
		using MeshInEXT::getWriter;
		using MeshInEXT::getBuilder;
		using MeshInEXT::isEnabled;

		using MeshInEXT::meshViewCount;	//!< in uint gl_MeshViewCountNV.
		//! in uint  gl_MeshViewIndicesNV[];
		using MeshInEXT::meshViewIndices;
		//! in uint  gl_DrawID;
		using MeshInEXT::drawID;
		//! const uvec3 gl_WorkGroupSize;
		using MeshInEXT::workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		using MeshInEXT::workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		using MeshInEXT::localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		using MeshInEXT::globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		using MeshInEXT::localInvocationIndex;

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
	/**
	*	Holds per vertex data
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct MeshVertexOutT
		: public OutputT< EntryPoint::eMesh, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eMesh, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the mesh vertex output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		MeshVertexOutT( ShaderWriter & writer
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

		PerVertex vtx;	//!< out gl_PerVertex builtins (gl_MeshVerticesEXT[]: position, pointSize, clipDistance, cullDistance).
	};
	/**
	*	Holds list of per vertex data
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct MeshVertexListOutT
		: public Array< MeshVertexOutT< DataT > >
	{
		static constexpr ast::var::Flag FlagT = MeshVertexOutT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the mesh vertices output array variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		MeshVertexListOutT( ShaderWriter & writer
			, uint32_t maxVertices
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the mesh vertices output array variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		MeshVertexListOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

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

	using MeshVertexListOut = MeshVertexListOutT< VoidT >;	//!< Mesh shader vertices output, without user data.

	/**
	*\brief
	*	Describes the primitive indices builtin for an output topology.
	*\tparam TopologyT
	*	The output topology.
	*/
	template< ast::type::OutputTopology TopologyT >
	struct PrimitiveIndexT;
	/**
	*\brief
	*	Primitive indices builtin description for point topology.
	*/
	template<>
	struct PrimitiveIndexT< ast::type::OutputTopology::ePoint >
	{
		using Type = UInt32;	//!< The primitive indices type.
		static constexpr ast::type::Kind Kind = ast::type::Kind::eUInt32;	//!< The primitive indices type kind.
		static constexpr ast::Builtin Builtin = ast::Builtin::ePrimitivePointIndices;	//!< The primitive indices builtin.
		using FnType = std::function< Type( StructInstance const &, ast::Builtin ) >;	//!< The member retrieval function type.
		SDW_API static FnType const getMember;	//!< Retrieves the primitive indices member from a struct instance.
	};
	/**
	*\brief
	*	Primitive indices builtin description for line topology.
	*/
	template<>
	struct PrimitiveIndexT< ast::type::OutputTopology::eLine >
	{
		using Type = U32Vec2;	//!< The primitive indices type.
		static constexpr ast::type::Kind Kind = ast::type::Kind::eVec2U32;	//!< The primitive indices type kind.
		static constexpr ast::Builtin Builtin = ast::Builtin::ePrimitiveLineIndices;	//!< The primitive indices builtin.
		using FnType = std::function< Type( StructInstance const &, ast::Builtin ) >;	//!< The member retrieval function type.
		SDW_API static FnType const getMember;	//!< Retrieves the primitive indices member from a struct instance.
	};
	/**
	*\brief
	*	Primitive indices builtin description for triangle topology.
	*/
	template<>
	struct PrimitiveIndexT< ast::type::OutputTopology::eTriangle >
	{
		using Type = U32Vec3;	//!< The primitive indices type.
		static constexpr ast::type::Kind Kind = ast::type::Kind::eVec3U32;	//!< The primitive indices type kind.
		static constexpr ast::Builtin Builtin = ast::Builtin::ePrimitiveTriangleIndices;	//!< The primitive indices builtin.
		using FnType = std::function< Type( StructInstance const &, ast::Builtin ) >;	//!< The member retrieval function type.
		SDW_API static FnType const getMember;	//!< Retrieves the primitive indices member from a struct instance.
	};
	/**
	*\brief
	*	The primitive indices type for an output topology.
	*\tparam TopologyT
	*	The output topology.
	*/
	template< ast::type::OutputTopology TopologyT >
	using PrimitiveIndexTypeT = typename PrimitiveIndexT< TopologyT >::Type;
	/**
	*	Prevents per primitive and per vertex outputs to be registered using the same base type
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::OutputTopology TopologyT >
	struct TopologyEXTOutT
		: public OutputT< EntryPoint::eMesh, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eMesh, DataT >::FlagT;	//!< The variable flag of this I/O structure.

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
		TopologyEXTOutT( ShaderWriter & writer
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
		, ast::type::OutputTopology TopologyT >//! limited to points, lines or triangles
	struct MeshEXTPrimitiveOutT
		: public TopologyEXTOutT< DataT, TopologyT >
	{
		static constexpr ast::var::Flag FlagT = TopologyEXTOutT< DataT, TopologyT >::FlagT;	//!< The variable flag of this I/O structure.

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
		MeshEXTPrimitiveOutT( ShaderWriter & writer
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

		//! int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;
		//! int gl_Layer / SV_RenderTargetArrayIndex;
		Int32 layer;
		//! int gl_ViewportIndex / SV_ViewportArrayIndex;
		Int32 viewportIndex;
		//! int gl_CullPrimitiveEXT;
		Int32 cullPrimitive;
		//! int gl_ViewportMask[];          //! NV_viewport_array2
		Array< Int32 > viewportMask;
	};
	/**
	*	Holds list of per primitive data
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::OutputTopology TopologyT >//! limited to points, lines or triangles
	struct MeshEXTPrimitiveListOutT
		: public Array< MeshEXTPrimitiveOutT< DataT, TopologyT > >
	{
		static constexpr ast::var::Flag FlagT = MeshEXTPrimitiveOutT< DataT, TopologyT >::FlagT;	//!< The variable flag of this I/O structure.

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
		MeshEXTPrimitiveListOutT( ShaderWriter & writer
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
		MeshEXTPrimitiveListOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Writes a call to setMeshOutputCounts (SetMeshOutputsEXT), setting the actual number of output vertices and primitives.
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
	using PointsMeshEXTPrimitiveListOutT = MeshEXTPrimitiveListOutT< DataT, ast::type::OutputTopology::ePoint >;
	/**
	*\brief
	*	Mesh shader primitives output, for lines topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LinesMeshEXTPrimitiveListOutT = MeshEXTPrimitiveListOutT< DataT, ast::type::OutputTopology::eLine >;
	/**
	*\brief
	*	Mesh shader primitives output, for triangles topology.
	*\tparam DataT
	*	The user defined per primitive output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesMeshEXTPrimitiveListOutT = MeshEXTPrimitiveListOutT< DataT, ast::type::OutputTopology::eTriangle >;

	using PointsMeshEXTPrimitiveListOut = PointsMeshEXTPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for points topology, without user data.
	using LinesMeshEXTPrimitiveListOut = LinesMeshEXTPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for lines topology, without user data.
	using TrianglesMeshEXTPrimitiveListOut = TrianglesMeshEXTPrimitiveListOutT< VoidT >;	//!< Mesh shader primitives output, for triangles topology, without user data.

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
	using MeshEXTMainFuncT = std::function< void( MeshInEXT
		, TaskPayloadInEXTT< PayloadT >
		, MeshVertexListOutT< VertexT >
		, MeshEXTPrimitiveListOutT< PrimitiveT, TopologyT > ) >;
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
	using MeshEXTSubgroupMainFuncT = std::function< void( MeshSubgroupInEXT
		, TaskPayloadInEXTT< PayloadT >
		, MeshVertexListOutT< VertexT >
		, MeshEXTPrimitiveListOutT< PrimitiveT, TopologyT > ) >;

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
	using PointsMeshEXTMainFuncT = MeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::ePoint >;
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
	using LinesMeshEXTMainFuncT = MeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eLine >;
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
	using TrianglesMeshEXTMainFuncT = MeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eTriangle >;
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
	using PointsMeshEXTSubgroupMainFuncT = MeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::ePoint >;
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
	using LinesMeshEXTSubgroupMainFuncT = MeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eLine >;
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
	using TrianglesMeshEXTSubgroupMainFuncT = MeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT, ast::type::OutputTopology::eTriangle >;
	/**@}*/

	/**
	*\brief
	*	Shader writer for mesh shaders (VK_EXT_mesh_shader).
	*/
	class MeshWriterEXT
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
		SDW_API explicit MeshWriterEXT( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a mesh or modern graphics EXT builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit MeshWriterEXT( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit MeshWriterEXT( ShaderAllocator * allocator = nullptr )
			: MeshWriterEXT{ uint32_t( 0u ), allocator }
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
		explicit MeshWriterEXT( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: MeshWriterEXT{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a mesh or modern graphics EXT builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		MeshWriterEXT( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: MeshWriterEXT{ builder, uint32_t( flag ) }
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, PointsMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, PointsMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, PointsMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, LinesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, LinesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, LinesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshEXTMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, uint32_t maxVertices
			, uint32_t maxPrimitives
			, TrianglesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT
			, template< ast::var::Flag FlagT > typename VertexT
			, template< ast::var::Flag FlagT > typename PrimitiveT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadInEXTT< PayloadT > payloadIn
			, MeshVertexListOutT< VertexT > verticesOut
			, TrianglesMeshEXTPrimitiveListOutT< PrimitiveT > primitivesOut
			, TrianglesMeshEXTSubgroupMainFuncT< PayloadT, VertexT, PrimitiveT > const & function );
		/**@}*/
	};
}

#include "MeshWriterEXT.inl"

#endif
