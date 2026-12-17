/*
See LICENSE file in root folder
*/
#ifndef ___AST_VariableList_H___
#define ___AST_VariableList_H___
#pragma once

#include "Variable.hpp"

namespace ast::var
{
	/**
	*\brief
	*	A list of variables.
	*/
	using VariableList = std::vector< VariablePtr >;
}

#endif
