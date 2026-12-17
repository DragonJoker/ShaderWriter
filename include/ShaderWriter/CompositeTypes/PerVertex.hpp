/*
See LICENSE file in root folder
*/
#ifndef ___SDW_PerVertex_H___
#define ___SDW_PerVertex_H___
#pragma once

#include "ShaderWriter/BaseTypes/Array.hpp"
#include "ShaderWriter/BaseTypes/Float.hpp"
#include "ShaderWriter/VecTypes/Vec4.hpp"

#include <ShaderAST/Stmt/StmtPerVertexDecl.hpp>
#include <ShaderAST/Var/VariableList.hpp>

namespace sdw
{
	/**
	*\brief
	*	The gl_PerVertex builtin block members.
	*/
	struct PerVertex
	{
		/**
		*\brief
		*	Constructor, retrieves the builtin members from the given instance.
		*\param[in] instance
		*	The struct instance holding the builtins.
		*/
		SDW_API explicit PerVertex( StructInstance const & instance );

		Vec4 position; //!< The Position builtin.
		Float pointSize; //!< The PointSize builtin.
		Array< Float > clipDistance; //!< The ClipDistance builtin.
		Array< Float > cullDistance; //!< The CullDistance builtin.

		/**
		*\brief
		*	Declares the per vertex builtin members in the given IO struct, if not already present.
		*\param[in,out] structType
		*	The IO struct type.
		*/
		SDW_API static void fillType( ast::type::IOStruct & structType );
	};
}

#endif
