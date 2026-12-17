/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayGenerationWriter_H___
#define ___SDW_RayGenerationWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"

namespace sdw
{
	/**
	*\name
	*	RayGeneration.
	*/
	/**@{*/
	/**
	*	Holds input data for a ray generation shader.
	*/
	struct RayGenerationIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the ray generation input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit RayGenerationIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the ray generation input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API RayGenerationIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the ray generation input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		//in uvec3 gl_LaunchIDEXT;
		U32Vec3 const launchID;	//!< in uvec3 gl_LaunchIDEXT.
		//in uvec3 gl_LaunchSizeEXT;
		U32Vec3 const launchSize;	//!< in uvec3 gl_LaunchSizeEXT.
	};

	/**
	*\brief
	*	The ray generation shader main function signature.
	*/
	using RayGenerationMainFunc = std::function< void( RayGenerationIn ) >;

	/**
	*\brief
	*	Shader writer for ray tracing generation shaders.
	*/
	class RayGenerationWriter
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
		SDW_API explicit RayGenerationWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray generation or ray trace builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit RayGenerationWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit RayGenerationWriter( ShaderAllocator * allocator = nullptr )
			: RayGenerationWriter{ uint32_t( 0u ), allocator }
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
		explicit RayGenerationWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: RayGenerationWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray generation or ray trace builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		RayGenerationWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: RayGenerationWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the ray generation shader's main function.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( RayGenerationMainFunc const & function );
	};
	/**@}*/
}

#endif
