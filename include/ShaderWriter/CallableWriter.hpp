/*
See LICENSE file in root folder
*/
#ifndef ___SDW_CallableWriter_H___
#define ___SDW_CallableWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/BaseTypes/CallableData.hpp"

namespace sdw
{
	/**
	*\name
	*	Callable.
	*/
	/**@{*/
	/**
	*	Holds input data for a callable shader.
	*/
	struct CallableIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the callable input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit CallableIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the callable input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API CallableIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the callable input struct type.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		// Work dimensions
		//in uvec3 gl_LaunchIDEXT / DispatchRaysIndex;
		U32Vec3 launchID;	//!< in uvec3 gl_LaunchIDEXT / DispatchRaysIndex.
		//in uvec3 gl_LaunchSizeEXT / DispatchRaysDimensions;
		U32Vec3 launchSize;	//!< in uvec3 gl_LaunchSizeEXT / DispatchRaysDimensions.
	};

	/**
	*\brief
	*	The callable shader main function signature.
	*\tparam ValueT
	*	The callable data type.
	*/
	template< typename ValueT >
	using CallableMainFuncT = std::function< void( CallableIn, CallableDataInT< ValueT > ) >;

	/**
	*\brief
	*	Shader writer for ray tracing callable shaders.
	*/
	class CallableWriter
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
		SDW_API explicit CallableWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a callable or ray trace builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit CallableWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit CallableWriter( ShaderAllocator * allocator = nullptr )
			: CallableWriter{ uint32_t( 0u ), allocator }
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
		explicit CallableWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: CallableWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a callable or ray trace builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		CallableWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: CallableWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the callable shader's main function.
		*\tparam ValueT
		*	The callable data type.
		*\param[in] dataLocation
		*	The location of the incoming callable data.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< typename ValueT >
		void implementMainT( uint32_t dataLocation
			, CallableMainFuncT< ValueT > const & function );
		/**
		*\brief
		*	Implements the callable shader's main function.
		*\tparam ValueT
		*	The callable data type.
		*\param[in] data
		*	The incoming callable data.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< typename ValueT >
		void implementMainT( CallableDataInT< ValueT > data
			, CallableMainFuncT< ValueT > const & function );
	};
	/**@}*/
}

#include "CallableWriter.inl"

#endif
