/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TaskWriterEXT_H___
#define ___SDW_TaskWriterEXT_H___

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
	*	Task.
	*/
	/**@{*/
	/**
	*	Holds input data for a task shader.
	*/
	struct TaskInEXT
		: public StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the task input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*/
		SDW_API TaskInEXT( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the task input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API TaskInEXT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the task input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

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
	*	Holds input data for a task subgroup shader.
	*/
	struct TaskSubgroupInEXT
		: private TaskInEXT
	{
		/**
		*\brief
		*	Constructor, registers the task subgroup input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*/
		SDW_API TaskSubgroupInEXT( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the task subgroup input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API TaskSubgroupInEXT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the task subgroup input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		using TaskInEXT::updateExpr;
		using TaskInEXT::getType;
		using TaskInEXT::getExpr;
		using TaskInEXT::getWriter;
		using TaskInEXT::getBuilder;
		using TaskInEXT::isEnabled;

		//! in uint  gl_DrawID;
		using TaskInEXT::drawID;
		//! in uvec3 gl_WorkGroupSize;
		using TaskInEXT::workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		using TaskInEXT::workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		using TaskInEXT::localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		using TaskInEXT::globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		using TaskInEXT::localInvocationIndex;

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
	*	Task shader entry point types.
	*/
	/**@{*/
	/**
	*\brief
	*	The task shader main function signature.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskEXTMainFuncT = std::function< void( TaskInEXT
		, TaskPayloadOutEXTT< PayloadT > ) >;
	/**
	*\brief
	*	The task shader main function signature, with subgroup builtins.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskEXTSubgroupMainFuncT = std::function< void( TaskSubgroupInEXT
		, TaskPayloadOutEXTT< PayloadT > ) >;
	using TaskEXTMainFunc = TaskEXTMainFuncT< VoidT >;	//!< The task shader main function signature, without payload user data.
	using TaskEXTSubgroupMainFunc = TaskEXTSubgroupMainFuncT< VoidT >;	//!< The task shader main function signature, with subgroup builtins, without payload user data.
	/**@}*/

	/**
	*\brief
	*	Shader writer for task shaders (VK_EXT_mesh_shader).
	*/
	class TaskWriterEXT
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
		SDW_API explicit TaskWriterEXT( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a task or modern graphics EXT builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit TaskWriterEXT( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit TaskWriterEXT( ShaderAllocator * allocator = nullptr )
			: TaskWriterEXT{ uint32_t( 0u ), allocator }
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
		explicit TaskWriterEXT( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: TaskWriterEXT{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a task or modern graphics EXT builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		TaskWriterEXT( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: TaskWriterEXT{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Writes a mesh tasks dispatch statement (EmitMeshTasksEXT).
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

		/**
		*\brief
		*	Implements the task shader's main function.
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadOutEXTT< PayloadT > payload
			, TaskEXTMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the task shader's main function, with subgroup builtins.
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, TaskPayloadOutEXTT< PayloadT > payload
			, TaskEXTSubgroupMainFuncT< PayloadT > const & function );
	};
}

#include "TaskWriterEXT.inl"

#endif
