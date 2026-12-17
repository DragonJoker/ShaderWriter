/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GetOutermostExpr_H___
#define ___SDW_GetOutermostExpr_H___
#pragma once

#include "ShaderAST/Expr/Expr.hpp"

namespace ast
{
	/**
	*\brief
	*	Retrieves the outermost expression of an expression: walks through left hand operands, member selections, swizzles and called functions,
	*	until it reaches an identifier, a literal, a composite construction, an intrinsic or image access call, or a ternary expression.
	*\param[in] expr
	*	The expression.
	*\return
	*	The outermost expression, \p nullptr if none was found.
	*/
	SDAST_API expr::Expr const * getOutermostExpr( expr::Expr const & expr );
}

#endif
