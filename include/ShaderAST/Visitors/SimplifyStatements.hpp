/*
See LICENSE file in root folder
*/
#ifndef ___SDW_SimplifyStatements_H___
#define ___SDW_SimplifyStatements_H___
#pragma once

#include "ShaderAST/Expr/SwizzleKind.hpp"
#include "ShaderAST/Visitors/CloneStmt.hpp"

namespace ast
{
	/**
	*\brief
	*	Creates an expressions list.
	*\param[in] arg0
	*	Expression number 1.
	*\return
	*	The list.
	*/
	SDAST_API expr::ExprList makeList( expr::ExprPtr arg0 );
	/**
	*\brief
	*	Creates an expressions list.
	*\param[in] arg0
	*	Expression number 1.
	*\param[in] arg1
	*	Expression number 2.
	*\return
	*	The list.
	*/
	SDAST_API expr::ExprList makeList( expr::ExprPtr arg0
		, expr::ExprPtr arg1 );
	/**
	*\brief
	*	Creates an expressions list.
	*\param[in] arg0
	*	Expression number 1.
	*\param[in] arg1
	*	Expression number 2.
	*\param[in] arg2
	*	Expression number 3.
	*\return
	*	The list.
	*/
	SDAST_API expr::ExprList makeList( expr::ExprPtr arg0
		, expr::ExprPtr arg1
		, expr::ExprPtr arg2 );
	/**
	*\brief
	*	Creates an expressions list.
	*\param[in] arg0
	*	Expression number 1.
	*\param[in] arg1
	*	Expression number 2.
	*\param[in] arg2
	*	Expression number 3.
	*\param[in] arg3
	*	Expression number 4.
	*\return
	*	The list.
	*/
	SDAST_API expr::ExprList makeList( expr::ExprPtr arg0
		, expr::ExprPtr arg1
		, expr::ExprPtr arg2
		, expr::ExprPtr arg3 );
	/**
	*\brief
	*	Tells if an operation is a multiplication between a matrix and a vector (in any order).
	*\param[in] exprKind
	*	The operation kind (must not be an intrinsic or image access call).
	*\param[in] lhsTypeKind
	*	The left hand operand type kind.
	*\param[in] rhsTypeKind
	*	The right hand operand type kind.
	*\param[out] switchParams
	*	Receives \p true for a multiplication of a scalar by a vector or matrix.
	*\param[out] needMatchingVectors
	*	Receives \p false for a multiplication involving a vector with a floating point operand, \p true otherwise.
	*\return
	*	\p true for a multiplication (or multiplication assignment) of a matrix by a vector, or of a vector by a matrix.
	*/
	SDAST_API bool isMatrixTimesVector( expr::Kind exprKind
		, type::Kind lhsTypeKind
		, type::Kind rhsTypeKind
		, bool & switchParams
		, bool & needMatchingVectors );
	/**
	*\brief
	*	Splits a swizzle into its single component swizzles.
	*\param[in] swizzle
	*	The swizzle.
	*\return
	*	One swizzle per component.
	*/
	SDAST_API std::vector< expr::SwizzleKind > getSwizzleValues( expr::SwizzleKind swizzle );
	/**
	*\brief
	*	Retrieves the component indices selected by a swizzle.
	*\param[in] swizzle
	*	The swizzle.
	*\return
	*	One index per component.
	*/
	SDAST_API std::vector< uint32_t > getSwizzleIndices( expr::SwizzleKind swizzle );
	/**
	*\brief
	*	Retrieves the swizzle selecting the first components.
	*\param[in] count
	*	The components count (1 to 3).
	*\return
	*	The swizzle (e0, e01 or e012).
	*/
	SDAST_API expr::SwizzleKind getSwizzleComponents( uint32_t count );
	/**
	*\brief
	*	Retrieves the components count of a composite type (columns count for matrices).
	*\param[in] type
	*	The composite type.
	*\return
	*	The count, 2 for CompositeType::eCombine.
	*/
	SDAST_API uint32_t getComponentsCount( expr::CompositeType type );
	/**
	*\brief
	*	Retrieves the scalar or vector composite type for a components count.
	*\param[in] count
	*	The components count (1 to 4).
	*\return
	*	The composite type.
	*/
	SDAST_API expr::CompositeType getCompositeType( uint32_t count );
	/**
	*\brief
	*	Creates a literal (or composite construction of literals) with value one, for a scalar or vector type.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] typeKind
	*	The scalar or vector type kind.
	*\return
	*	The expression.
	*/
	SDAST_API expr::ExprPtr makeOne( expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, type::Kind typeKind );
	/**
	*\brief
	*	Creates a literal (or composite construction of literals) with value one, for a scalar or vector type.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] type
	*	The scalar or vector type.
	*\return
	*	The expression.
	*/
	SDAST_API expr::ExprPtr makeOne( expr::ExprCache & exprCache
		, type::TypePtr type );
	/**
	*\brief
	*	Creates a literal (or composite construction of literals) with value zero, for a scalar or vector type.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] typeKind
	*	The scalar or vector type kind.
	*\return
	*	The expression.
	*/
	SDAST_API expr::ExprPtr makeZero( expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, type::Kind typeKind );
	/**
	*\brief
	*	Creates a literal (or composite construction of literals) with value zero, for a scalar or vector type.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] type
	*	The scalar or vector type.
	*\return
	*	The expression.
	*/
	SDAST_API expr::ExprPtr makeZero( expr::ExprCache & exprCache
		, type::TypePtr type );
	/**
	*\brief
	*	Simplifies statements: expressions are simplified (see the expression overload),
	*	and non boolean control expressions of if and do while statements are converted to boolean.
	*\param[in] stmtCache
	*	The cache used to create the resulting statements.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] stmt
	*	The statements.
	*\return
	*	The resulting statements.
	*/
	SDAST_API stmt::ContainerPtr simplify( stmt::StmtCache & stmtCache
		, expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, stmt::Container const & stmt );
	/**
	*\brief
	*	Simplifies an expression: compound assignments are turned into assignments of binary operations,
	*	binary operations operands are adapted (per component matrix operations, matching vector operands),
	*	conversions to and from boolean types are made explicit.
	*\param[in] exprCache
	*	The cache used to create the resulting expressions.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] expr
	*	The expression.
	*\return
	*	The resulting expression.
	*/
	SDAST_API expr::ExprPtr simplify( expr::ExprCache & exprCache
		, type::TypesCache & typesCache
		, expr::Expr const & expr );
}

#endif
