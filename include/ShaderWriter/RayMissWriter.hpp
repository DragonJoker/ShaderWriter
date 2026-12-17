/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayMissWriter_H___
#define ___SDW_RayMissWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/BaseTypes/RayPayload.hpp"
#include "ShaderWriter/MatTypes/Mat4x3.hpp"
#include "ShaderWriter/MatTypes/Mat3x4.hpp"

namespace sdw
{
	/**
	*\name
	*	RayMiss.
	*/
	/**@{*/
	/**
	*	Holds input data for a ray miss shader.
	*/
	struct RayMissIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the ray miss input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit RayMissIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the ray miss input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API RayMissIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the ray miss input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		// Work dimensions
		//in uvec3 gl_LaunchIDEXT;
		U32Vec3 launchID;	//!< in uvec3 gl_LaunchIDEXT.
		//in uvec3 gl_LaunchSizeEXT;
		U32Vec3 launchSize;	//!< in uvec3 gl_LaunchSizeEXT.

		// World space parameters
		//in vec3 gl_WorldRayOriginEXT;
		Vec3 worldRayOrigin;	//!< in vec3 gl_WorldRayOriginEXT.
		//in vec3 gl_WorldRayDirectionEXT;
		Vec3 worldRayDirection;	//!< in vec3 gl_WorldRayDirectionEXT.

		// Ray parameters
		//in float gl_RayTminEXT;
		Float rayTmin;	//!< in float gl_RayTminEXT.
		//in float gl_RayTmaxEXT;
		Float rayTmax;	//!< in float gl_RayTmaxEXT.
		//in uint gl_IncomingRayFlagsEXT;
		UInt32 incomingRayFlags;	//!< in uint gl_IncomingRayFlagsEXT.

		Float hitT;	//!< in float gl_HitTEXT (same builtin as rayTmax).
	};

	/**
	*\brief
	*	The ray miss shader main function signature.
	*\tparam PayloadT
	*	The ray payload data type.
	*/
	template< typename PayloadT >
	using RayMissMainFuncT = std::function< void( RayMissIn, RayPayloadInT< PayloadT > ) >;

	/**
	*\brief
	*	Shader writer for ray tracing miss shaders.
	*/
	class RayMissWriter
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
		SDW_API explicit RayMissWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray miss or ray trace builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit RayMissWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit RayMissWriter( ShaderAllocator * allocator = nullptr )
			: RayMissWriter{ uint32_t( 0u ), allocator }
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
		explicit RayMissWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: RayMissWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray miss or ray trace builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		RayMissWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: RayMissWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the ray miss shader's main function.
		*\tparam PayloadT
		*	The ray payload data type.
		*\param[in] payloadLocation
		*	The location of the incoming ray payload.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< typename PayloadT >
		void implementMainT( uint32_t payloadLocation
			, RayMissMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the ray miss shader's main function.
		*\tparam PayloadT
		*	The ray payload data type.
		*\param[in] payload
		*	The incoming ray payload.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< typename PayloadT >
		void implementMainT( RayPayloadInT< PayloadT > payload
			, RayMissMainFuncT< PayloadT > const & function );
	};
	/**@}*/
}

#include "RayMissWriter.inl"

#endif
