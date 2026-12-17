/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TaskWriterNV_H___
#define ___SDW_TaskWriterNV_H___

#include "ShaderWriter/TaskWriterEXT.hpp"
#include "ShaderWriter/BaseTypes/TaskPayloadNV.hpp"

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
	struct TaskInNV
		: public StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the task input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] taskCount
		*	The work group size (on X axis, Y and Z are 1).
		*/
		SDW_API TaskInNV( ShaderWriter & writer
			, uint32_t taskCount );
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
		SDW_API TaskInNV( ShaderWriter & writer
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
	*	Holds input data for a task subgroup shader.
	*/
	struct TaskSubgroupInNV
		: private TaskInNV
	{
		/**
		*\brief
		*	Constructor, registers the task subgroup input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] taskCount
		*	The work group size (on X axis, Y and Z are 1).
		*/
		SDW_API TaskSubgroupInNV( ShaderWriter & writer
			, uint32_t taskCount );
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
		SDW_API TaskSubgroupInNV( ShaderWriter & writer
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

		using TaskInNV::updateExpr;
		using TaskInNV::getType;
		using TaskInNV::getExpr;
		using TaskInNV::getWriter;
		using TaskInNV::getBuilder;
		using TaskInNV::isEnabled;

		//! in uint  gl_DrawID;
		using TaskInNV::drawID;
		//! in uvec3 gl_WorkGroupSize;
		using TaskInNV::workGroupSize;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		using TaskInNV::workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		using TaskInNV::localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		using TaskInNV::globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		using TaskInNV::localInvocationIndex;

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
	using TaskNVMainFuncT = std::function< void( TaskInNV
		, TaskPayloadOutNVT< PayloadT > ) >;
	/**
	*\brief
	*	The task shader main function signature, with subgroup builtins.
	*\tparam PayloadT
	*	The user defined task payload data type.
	*/
	template< template< ast::var::Flag FlagT > typename PayloadT >
	using TaskNVSubgroupMainFuncT = std::function< void( TaskSubgroupInNV
		, TaskPayloadOutNVT< PayloadT > ) >;
	using TaskNVMainFunc = TaskNVMainFuncT< VoidT >;	//!< The task shader main function signature, without payload user data.
	using TaskNVSubgroupMainFunc = TaskNVSubgroupMainFuncT< VoidT >;	//!< The task shader main function signature, with subgroup builtins, without payload user data.
	/**@}*/

	/**
	*\brief
	*	Shader writer for task shaders (VK_NV_mesh_shader).
	*/
	class TaskWriterNV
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
		SDW_API explicit TaskWriterNV( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a task NV or modern graphics NV builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit TaskWriterNV( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit TaskWriterNV( ShaderAllocator * allocator = nullptr )
			: TaskWriterNV{ uint32_t( 0u ), allocator }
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
		explicit TaskWriterNV( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: TaskWriterNV{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a task NV or modern graphics NV builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		TaskWriterNV( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: TaskWriterNV{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Writes a mesh tasks dispatch (NV).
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

		/**
		*\brief
		*	Implements the task shader's main function.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] taskCount
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementMainT( uint32_t taskCount
			, TaskPayloadOutNVT< PayloadT > payload
			, TaskNVMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the task shader's main function, with subgroup builtins.
		*\tparam PayloadT
		*	The user defined task payload data type.
		*\param[in] taskCount
		*	The work group size (on X axis, Y and Z are 1).
		*\param[in] payload
		*	The task payload output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename PayloadT >
		void implementMainT( uint32_t taskCount
			, TaskPayloadOutNVT< PayloadT > payload
			, TaskNVSubgroupMainFuncT< PayloadT > const & function );
	};
}

#include "TaskWriterNV.inl"

#endif
