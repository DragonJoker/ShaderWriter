/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ComputeWriter_H___
#define ___SDW_ComputeWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/Intrinsics/Intrinsics.hpp"

namespace sdw
{
	/**
	*\name
	*	Compute.
	*/
	/**@{*/
	/**
	*\brief
	*	Retrieves the local work group size from a compute input type.
	*\param[in] type
	*	The type, must be an ast::type::ComputeInput.
	*\return
	*	The work group size.
	*/
	SDW_API U32Vec3 getWorkGroupSize( ast::type::Type const & type );
	/**@}*/
	/**
	*\name
	*	Compute inputs.
	*/
	/**@{*/
	/**
	*\brief
	*	Holds input data for a compute shader.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct ComputeInT
		: public InputT< EntryPoint::eCompute, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eCompute, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the compute input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		ComputeInT( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the compute input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		ComputeInT( ShaderWriter & writer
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

		//! in uvec3 gl_NumWorkGroups;
		U32Vec3 const numWorkGroups;
		//! in uvec3 gl_WorkGroupID / SV_GroupID;
		U32Vec3 const workGroupID;
		//! in uvec3 gl_LocalInvocationID / SV_GroupThreadID;
		U32Vec3 const localInvocationID;
		//! in uvec3 gl_GlobalInvocationID / SV_DispatchThreadID;
		U32Vec3 const globalInvocationID;
		//! in uint  gl_LocalInvocationIndex / SV_GroupIndex;
		UInt32 const localInvocationIndex;
		//! const uvec3 gl_WorkGroupSize;
		U32Vec3 const workGroupSize;
	};

	/**
	*\brief
	*	Compute shader input without user data.
	*/
	using ComputeIn = ComputeInT< VoidT >;

	/**
	*\brief
	*	Holds input data for a compute shader, with subgroup builtins.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct SubgroupInT
		: private ComputeInT< DataT >
	{
		using ComputeInT< DataT >::FlagT;

		/**
		*\brief
		*	Constructor, registers the subgroup input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		SubgroupInT( ShaderWriter & writer
			, uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the subgroup input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SubgroupInT( ShaderWriter & writer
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

		using ComputeInT< DataT >::updateExpr;
		using ComputeInT< DataT >::getType;
		using ComputeInT< DataT >::getExpr;
		using ComputeInT< DataT >::getWriter;
		using ComputeInT< DataT >::getBuilder;
		using ComputeInT< DataT >::isEnabled;

		//! in uvec3 gl_NumWorkGroups;
		using ComputeInT< DataT >::numWorkGroups;
		//! in uvec3 gl_WorkGroupID;
		using ComputeInT< DataT >::workGroupID;
		//! in uvec3 gl_LocalInvocationID;
		using ComputeInT< DataT >::localInvocationID;
		//! in uvec3 gl_GlobalInvocationID;
		using ComputeInT< DataT >::globalInvocationID;
		//! in uint  gl_LocalInvocationIndex;
		using ComputeInT< DataT >::localInvocationIndex;
		//! const uvec3 gl_WorkGroupSize;
		using ComputeInT< DataT >::workGroupSize;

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
	*\brief
	*	Compute shader input with subgroup builtins, without user data.
	*/
	using SubgroupIn = SubgroupInT< VoidT >;
	/**@}*/

	/**
	*\brief
	*	The compute shader main function signature.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using ComputeMainFuncT = std::function< void( ComputeInT< DataT > ) >;

	/**
	*\brief
	*	The compute shader main function signature, with subgroup builtins.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using SubgroupMainFuncT = std::function< void( SubgroupInT< DataT > ) >;

	/**
	*\brief
	*	Shader writer for compute shaders.
	*/
	class ComputeWriter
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
		SDW_API explicit ComputeWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a compute builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit ComputeWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit ComputeWriter( ShaderAllocator * allocator = nullptr )
			: ComputeWriter{ uint32_t( 0u ), allocator }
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
		explicit ComputeWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: ComputeWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a compute builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		ComputeWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: ComputeWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the compute shader's main function (Y and Z sizes are 1).
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, ComputeMainFuncT< VoidT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function (Z size is 1).
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, uint32_t localSizeY
			, ComputeMainFuncT< VoidT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, ComputeMainFuncT< VoidT > const & function );

		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins (Y and Z sizes are 1).
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, SubgroupMainFuncT< VoidT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins (Z size is 1).
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, uint32_t localSizeY
			, SubgroupMainFuncT< VoidT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, SubgroupMainFuncT< VoidT > const & function );

		/**
		*\brief
		*	Implements the compute shader's main function (Y and Z sizes are 1).
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, ComputeMainFuncT< DataT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function (Z size is 1).
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, ComputeMainFuncT< DataT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function.
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, ComputeMainFuncT< DataT > const & function );

		/**
		*\brief
		*	Implements the compute shader's main function.
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] in
		*	The shader input.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( ComputeInT< DataT > in
			, ComputeMainFuncT< DataT > const & function );

		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins (Y and Z sizes are 1).
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, SubgroupMainFuncT< DataT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins (Z size is 1).
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, SubgroupMainFuncT< DataT > const & function );
		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins.
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] localSizeX
		*	The work group size, on X axis.
		*\param[in] localSizeY
		*	The work group size, on Y axis.
		*\param[in] localSizeZ
		*	The work group size, on Z axis.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( uint32_t localSizeX
			, uint32_t localSizeY
			, uint32_t localSizeZ
			, SubgroupMainFuncT< DataT > const & function );

		/**
		*\brief
		*	Implements the compute shader's main function, with subgroup builtins.
		*\tparam DataT
		*	The user defined input data type.
		*\param[in] in
		*	The shader input.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename DataT >
		void implementMainT( SubgroupInT< DataT > in
			, SubgroupMainFuncT< DataT > const & function );

		/**
		*\brief
		*	Writes a barrier() call.
		*/
		void barrier()
		{
			sdw::barrier( *this );
		}
	};
}

#include "ComputeWriter.inl"

#endif
