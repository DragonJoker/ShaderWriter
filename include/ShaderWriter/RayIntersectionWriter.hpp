/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayIntersectionWriter_H___
#define ___SDW_RayIntersectionWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/MatTypes/Mat4x3.hpp"
#include "ShaderWriter/MatTypes/Mat3x4.hpp"

namespace sdw
{
	/**
	*\name
	*	RayIntersection.
	*/
	/**@{*/
	/**
	*	Holds input data for a ray intersection shader.
	*/
	struct RayIntersectionIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the ray intersection input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit RayIntersectionIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the ray intersection input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API RayIntersectionIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the ray intersection input struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		// Work dimensions
		// in uvec3 gl_LaunchIDEXT;
		U32Vec3 launchID;	//!< in uvec3 gl_LaunchIDEXT.
		// in uvec3 gl_LaunchSizeEXT;
		U32Vec3 launchSize;	//!< in uvec3 gl_LaunchSizeEXT.

		// Geometry instance ids
		// in int gl_PrimitiveID;
		Int32 primitiveID;	//!< in int gl_PrimitiveID.
		// in int gl_InstanceID;
		Int32 instanceID;	//!< in int gl_InstanceID.
		// in int gl_InstanceCustomIndexEXT;
		Int32 instanceCustomIndex;	//!< in int gl_InstanceCustomIndexEXT.
		// in int gl_GeometryIndexEXT;
		Int32 geometryIndex;	//!< in int gl_GeometryIndexEXT.

		// World space parameters
		// in vec3 gl_WorldRayOriginEXT;
		Vec3 worldRayOrigin;	//!< in vec3 gl_WorldRayOriginEXT.
		// in vec3 gl_WorldRayDirectionEXT;
		Vec3 worldRayDirection;	//!< in vec3 gl_WorldRayDirectionEXT.
		// in vec3 gl_ObjectRayOriginEXT;
		Vec3 objectRayOrigin;	//!< in vec3 gl_ObjectRayOriginEXT.
		// in vec3 gl_ObjectRayDirectionEXT;
		Vec3 objectRayDirection;	//!< in vec3 gl_ObjectRayDirectionEXT.

		// Ray parameters
		// in float gl_RayTminEXT;
		Float rayTmin;	//!< in float gl_RayTminEXT.
		// in volatile float gl_RayTmaxEXT;
		Float rayTmax;	//!< in float gl_RayTmaxEXT.
		// in uint gl_IncomingRayFlagsEXT;
		UInt32 incomingRayFlags;	//!< in uint gl_IncomingRayFlagsEXT.

		// Transform matrices
		// in mat4x3 gl_ObjectToWorldEXT;
		Mat4x3 objectToWorld;	//!< in mat4x3 gl_ObjectToWorldEXT.
		// in mat4x3 gl_WorldToObjectEXT;
		Mat4x3 worldToObject;	//!< in mat4x3 gl_WorldToObjectEXT.

		Float hitT;	//!< in float gl_HitTEXT (same builtin as rayTmax).
	};

	/**
	*\brief
	*	The ray intersection shader main function signature.
	*/
	using RayIntersectionMainFunc = std::function< void( RayIntersectionIn ) >;

	/**
	*\brief
	*	Shader writer for ray tracing intersection shaders.
	*/
	class RayIntersectionWriter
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
		SDW_API explicit RayIntersectionWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray intersection or ray trace builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit RayIntersectionWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit RayIntersectionWriter( ShaderAllocator * allocator = nullptr )
			: RayIntersectionWriter{ uint32_t( 0u ), allocator }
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
		explicit RayIntersectionWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: RayIntersectionWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray intersection or ray trace builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		RayIntersectionWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: RayIntersectionWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the ray intersection shader's main function.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( RayIntersectionMainFunc const & function );
	};
	/**@}*/
}

#endif
