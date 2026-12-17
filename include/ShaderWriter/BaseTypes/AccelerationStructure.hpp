/*
See LICENSE file in root folder
*/
#ifndef ___SDW_AccelerationStructure_H___
#define ___SDW_AccelerationStructure_H___
#pragma once

#include "ShaderWriter/Value.hpp"

namespace sdw
{
	/**
	*\brief
	*	Ray tracing acceleration structure value.
	*/
	struct AccelerationStructure
		: public Value
	{
		/**
		*\brief
		*	Constructor.
		*	Throws if the expression's type is not an acceleration structure type.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The value's expression.
		*\param[in] writeStmt
		*	Tells if a simple statement holding the expression must be written.
		*/
		SDW_API AccelerationStructure( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool writeStmt = true );
		/**
		*\brief
		*	Constructor from a generic value.
		*\param[in] rhs
		*	The value.
		*/
		SDW_API explicit AccelerationStructure( Value rhs );

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The acceleration structure type.
		*/
		SDW_API static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#endif
