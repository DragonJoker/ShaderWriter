/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeAccelerationStructure_H___
#define ___AST_TypeAccelerationStructure_H___
#pragma once

#include "Type.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Ray tracing acceleration structure type (Kind::eAccelerationStructure).
	*/
	class AccelerationStructure
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*/
		SDAST_API explicit AccelerationStructure( TypesCache & typesCache );
	};
	using AccelerationStructurePtr = AccelerationStructure *;//!< Pointer to an AccelerationStructure.
}

#endif
