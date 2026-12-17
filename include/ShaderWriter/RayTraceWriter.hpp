/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayTraceWriter_H___
#define ___SDW_RayTraceWriter_H___

#include "ShaderWriter/CallableWriter.hpp"
#include "ShaderWriter/PipelineWriter.hpp"
#include "ShaderWriter/RayAnyHitWriter.hpp"
#include "ShaderWriter/RayClosestHitWriter.hpp"
#include "ShaderWriter/RayGenerationWriter.hpp"
#include "ShaderWriter/RayIntersectionWriter.hpp"
#include "ShaderWriter/RayMissWriter.hpp"

namespace sdw
{
	/**
	*\brief
	*	Writer for a whole ray tracing pipeline (ray generation, intersection, any hit, closest hit, miss and callable shaders).
	*/
	class RayTraceWriter
		: public PipelineWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit RayTraceWriter( ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a ray trace builder, otherwise an ast::Exception is thrown).
		*/
		SDW_API explicit RayTraceWriter( ShaderBuilder & builder );
		/**
		*\name
		*	Callable.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the callable shader entry point.
		*\tparam ValueT
		*	The callable data type.
		*\param[in] dataLocation
		*	The location of the incoming callable data.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename ValueT >
		void implementEntryPointT( uint32_t dataLocation
			, CallableMainFuncT< ValueT > const & function );
		/**
		*\brief
		*	Implements the callable shader entry point.
		*\tparam ValueT
		*	The callable data type.
		*\param[in] data
		*	The incoming callable data.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename ValueT >
		void implementEntryPointT( CallableDataInT< ValueT > data
			, CallableMainFuncT< ValueT > const & function );
		/**@}*/
		/**
		*\name
		*	Ray Any Hit.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the ray any hit shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\tparam AttrT
		*	The hit attribute data type.
		*\param[in] payloadLocation
		*	The location of the incoming ray payload.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT, typename AttrT >
		void implementEntryPointT( uint32_t payloadLocation
			, RayAnyHitMainFuncT< PayloadT, AttrT > const & function );
		/**
		*\brief
		*	Implements the ray any hit shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\tparam AttrT
		*	The hit attribute data type.
		*\param[in] payload
		*	The incoming ray payload.
		*\param[in] attribute
		*	The hit attribute.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT, typename AttrT >
		void implementEntryPointT( RayPayloadInT< PayloadT > payload
			, HitAttributeT< AttrT > attribute
			, RayAnyHitMainFuncT< PayloadT, AttrT > const & function );

		/**
		*\brief
		*	Writes an ignoreIntersectionEXT statement (any hit shader).
		*/
		SDW_API void ignoreIntersection();
		/**
		*\brief
		*	Writes a terminateRayEXT statement (any hit shader).
		*/
		SDW_API void terminateRay();
		/**@}*/
		/**
		*\name
		*	Ray Closest Hit.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the ray closest hit shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\tparam AttrT
		*	The hit attribute data type.
		*\param[in] payloadLocation
		*	The location of the incoming ray payload.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT, typename AttrT >
		void implementEntryPointT( uint32_t payloadLocation
			, RayClosestHitMainFuncT< PayloadT, AttrT > const & function );
		/**
		*\brief
		*	Implements the ray closest hit shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\tparam AttrT
		*	The hit attribute data type.
		*\param[in] payload
		*	The incoming ray payload.
		*\param[in] attribute
		*	The hit attribute.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT, typename AttrT >
		void implementEntryPointT( RayPayloadInT< PayloadT > payload
			, HitAttributeT< AttrT > attribute
			, RayClosestHitMainFuncT< PayloadT, AttrT > const & function );
		/**@}*/
		/**
		*\name
		*	Ray Generation.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the ray generation shader entry point.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		SDW_API void implementEntryPoint( RayGenerationMainFunc const & function );
		/**@}*/
		/**
		*\name
		*	Ray Intersection.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the ray intersection shader entry point.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		SDW_API void implementEntryPoint( RayIntersectionMainFunc const & function );
		/**@}*/
		/**
		*\name
		*	Ray Miss.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the ray miss shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\param[in] payloadLocation
		*	The location of the incoming ray payload.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT >
		void implementEntryPointT( uint32_t payloadLocation
			, RayMissMainFuncT< PayloadT > const & function );
		/**
		*\brief
		*	Implements the ray miss shader entry point.
		*\tparam PayloadT
		*	The ray payload data type.
		*\param[in] payload
		*	The incoming ray payload.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename PayloadT >
		void implementEntryPointT( RayPayloadInT< PayloadT > payload
			, RayMissMainFuncT< PayloadT > const & function );
		/**@}*/
	};
}

#include "RayTraceWriter.inl"

#endif
