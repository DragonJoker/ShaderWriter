/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprCache_H___
#define ___AST_ExprCache_H___
#pragma once

#include "ShaderAST/ShaderAllocator.hpp"
#include "ShaderAST/Type/TypeCache.hpp"
#include "ShaderAST/Expr/ExprCombinedImageAccessCall.hpp"
#include "ShaderAST/Expr/ExprStorageImageAccessCall.hpp"
#include "ShaderAST/Expr/ExprIntrinsicCall.hpp"
#include "ShaderAST/Expr/IntrinsicCallHelpers.hpp"
#include "ShaderAST/Expr/SwizzleKind.hpp"

#include <memory>
#include <vector>

namespace ast::expr
{
	/**
	*\brief
	*	Allocates and creates the expressions, and frees them when they are destroyed (see DeleteExpr).
	*/
	class ExprCache
	{
	private:
		ExprCache( ExprCache const & ) = delete;
		ExprCache( ExprCache && ) = delete;
		ExprCache & operator=( ExprCache const & ) = delete;
		ExprCache & operator=( ExprCache && ) = delete;

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used for the expressions memory.
		*/
		SDAST_API explicit ExprCache( ShaderAllocatorBlock & allocator );
		/**
		*\brief
		*	Destructor (asserts that all allocated expressions have been freed).
		*/
		SDAST_API ~ExprCache()noexcept;

		/**
		*\brief
		*	Creates an addition expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API AddPtr makeAdd( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an addition assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API AddAssignPtr makeAddAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an aggregate initialisation expression (its type is the identifier type).
		*\param[in] identifier
		*	The initialised variable identifier.
		*\param[in] initialisers
		*	The initialisers.
		*\return
		*	The created expression.
		*/
		SDAST_API AggrInitPtr makeAggrInit( IdentifierPtr identifier, ExprList initialisers );
		/**
		*\brief
		*	Creates an aggregate initialisation expression.
		*\param[in] type
		*	The expression type.
		*\param[in] initialisers
		*	The initialisers.
		*\return
		*	The created expression.
		*/
		SDAST_API AggrInitPtr makeAggrInit( type::TypePtr type, ExprList initialisers );
		/**
		*\brief
		*	Creates an alias expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API AliasPtr makeAlias( type::TypePtr type, IdentifierPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a bitwise AND assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API AndAssignPtr makeAndAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an array access expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API ArrayAccessPtr makeArrayAccess( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API AssignPtr makeAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a bitwise AND expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API BitAndPtr makeBitAnd( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a bitwise NOT expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API BitNotPtr makeBitNot( ExprPtr operand );
		/**
		*\brief
		*	Creates a bitwise OR expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API BitOrPtr makeBitOr( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a bitwise XOR expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API BitXorPtr makeBitXor( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a cast expression.
		*\param[in] dstType
		*	The destination type.
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API CastPtr makeCast( type::TypePtr dstType, ExprPtr operand );
		/**
		*\brief
		*	Creates a combined image access call expression.
		*\param[in] type
		*	The expression type.
		*\param[in] texelAccess
		*	The combined image access function.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API CombinedImageAccessCallPtr makeCombinedImageAccessCall( type::TypePtr type, CombinedImageAccess texelAccess, ExprList argList );
		/**
		*\brief
		*	Creates a comma expression (its type is the type of \p rhs, or of \p lhs if \p rhs is null).
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API CommaPtr makeComma( ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a composite construction expression.
		*\param[in] composite
		*	The composite type.
		*\param[in] component
		*	The component type.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API CompositeConstructPtr makeCompositeConstruct( CompositeType composite, type::Kind component, ExprList argList );
		/**
		*\brief
		*	Creates a composite construction expression, combining a sampled image and a sampler.
		*\param[in] image
		*	The sampled image.
		*\param[in] sampler
		*	The sampler.
		*\return
		*	The created expression.
		*/
		SDAST_API CompositeConstructPtr makeCompositeConstruct( ExprPtr image, ExprPtr sampler );
		/**
		*\brief
		*	Creates a copy expression (its type is the operand type).
		*\param[in] op
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API CopyPtr makeCopy( ExprPtr op );
		/**
		*\brief
		*	Creates a division expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API DividePtr makeDivide( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a division assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API DivideAssignPtr makeDivideAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an equality comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API EqualPtr makeEqual( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a function call expression.
		*\param[in] type
		*	The expression type.
		*\param[in] fn
		*	The function identifier.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API FnCallPtr makeFnCall( type::TypePtr type, IdentifierPtr fn, ExprList argList );
		/**
		*\brief
		*	Creates a member function call expression.
		*\param[in] type
		*	The expression type.
		*\param[in] fn
		*	The function identifier.
		*\param[in] instance
		*	The instance the function is called on.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API FnCallPtr makeMemberFnCall( type::TypePtr type, IdentifierPtr fn, ExprPtr instance, ExprList argList );
		/**
		*\brief
		*	Creates a greater than comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API GreaterPtr makeGreater( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a greater or equal comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API GreaterEqualPtr makeGreaterEqual( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an identifier expression (its type is the variable type).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] var
		*	The variable.
		*\return
		*	The created expression.
		*/
		SDAST_API IdentifierPtr makeIdentifier( type::TypesCache & typesCache, var::VariablePtr var );
		/**
		*\brief
		*	Creates an initialisation expression.
		*\param[in] identifier
		*	The initialised variable identifier.
		*\param[in] initialiser
		*	The initialiser.
		*\return
		*	The created expression.
		*/
		SDAST_API InitPtr makeInit( IdentifierPtr identifier, ExprPtr initialiser );
		/**
		*\brief
		*	Creates an intrinsic call expression.
		*\param[in] type
		*	The expression type.
		*\param[in] intrinsic
		*	The intrinsic function.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API IntrinsicCallPtr makeIntrinsicCall( type::TypePtr type, Intrinsic intrinsic, ExprList argList );
		/**
		*\brief
		*	Creates a less than comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LessPtr makeLess( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a less or equal comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LessEqualPtr makeLessEqual( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, bool value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, int8_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, int16_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, int32_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, int64_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, uint8_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, uint16_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, uint32_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, uint64_t value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, float value );
		/**
		*\brief
		*	Creates a literal expression.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( type::TypesCache & typesCache, double value );
		/**
		*\brief
		*	Creates a logical AND expression (its type is a boolean).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogAndPtr makeLogAnd( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a logical NOT expression (its type is a boolean).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogNotPtr makeLogNot( type::TypesCache & typesCache, ExprPtr operand );
		/**
		*\brief
		*	Creates a logical OR expression (its type is a boolean).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogOrPtr makeLogOr( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a left shift expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LShiftPtr makeLShift( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a left shift assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LShiftAssignPtr makeLShiftAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a member selection expression.
		*\param[in] outer
		*	The outer expression.
		*\param[in] memberIndex
		*	The member index in the structure.
		*\param[in] flags
		*	The variable flags for the member.
		*\return
		*	The created expression.
		*/
		SDAST_API MbrSelectPtr makeMbrSelect( ExprPtr outer, uint32_t memberIndex, uint64_t flags );
		/**
		*\brief
		*	Creates a subtraction expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API MinusPtr makeMinus( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a subtraction assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API MinusAssignPtr makeMinusAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a modulo expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API ModuloPtr makeModulo( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a modulo assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API ModuloAssignPtr makeModuloAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an inequality comparison expression (its type is a boolean scalar or vector, with the components count of \p lhs).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API NotEqualPtr makeNotEqual( type::TypesCache & typesCache, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a bitwise OR assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API OrAssignPtr makeOrAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a post-decrement expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API PostDecrementPtr makePostDecrement( ExprPtr operand );
		/**
		*\brief
		*	Creates a post-increment expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API PostIncrementPtr makePostIncrement( ExprPtr operand );
		/**
		*\brief
		*	Creates a pre-decrement expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API PreDecrementPtr makePreDecrement( ExprPtr operand );
		/**
		*\brief
		*	Creates a pre-increment expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API PreIncrementPtr makePreIncrement( ExprPtr operand );
		/**
		*\brief
		*	Creates a ternary conditional expression.
		*\param[in] type
		*	The expression type.
		*\param[in] ctrlExpr
		*	The condition.
		*\param[in] trueExpr
		*	The expression used when the condition is true.
		*\param[in] falseExpr
		*	The expression used when the condition is false.
		*\return
		*	The created expression.
		*/
		SDAST_API QuestionPtr makeQuestion( type::TypePtr type, ExprPtr ctrlExpr, ExprPtr trueExpr, ExprPtr falseExpr );
		/**
		*\brief
		*	Creates a right shift expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API RShiftPtr makeRShift( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a right shift assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API RShiftAssignPtr makeRShiftAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a storage image access call expression.
		*\param[in] type
		*	The expression type.
		*\param[in] imageAccess
		*	The storage image access function.
		*\param[in] argList
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		SDAST_API StorageImageAccessCallPtr makeStorageImageAccessCall( type::TypePtr type, StorageImageAccess imageAccess, ExprList argList );
		/**
		*\brief
		*	Creates a stream append expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API StreamAppendPtr makeStreamAppend( ExprPtr operand );
		/**
		*\brief
		*	Creates a switch case expression.
		*\param[in] label
		*	The case label literal.
		*\return
		*	The created expression.
		*/
		SDAST_API SwitchCasePtr makeSwitchCase( LiteralPtr label );
		/**
		*\brief
		*	Creates a switch test expression.
		*\param[in] value
		*	The value.
		*\return
		*	The created expression.
		*/
		SDAST_API SwitchTestPtr makeSwitchTest( ExprPtr value );
		/**
		*\brief
		*	Creates a swizzle expression.
		*\param[in] outer
		*	The outer expression.
		*\param[in] swizzle
		*	The swizzle.
		*\return
		*	The created expression.
		*/
		SDAST_API SwizzlePtr makeSwizzle( ExprPtr outer, SwizzleKind swizzle );
		/**
		*\brief
		*	Creates a multiplication expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API TimesPtr makeTimes( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a multiplication assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API TimesAssignPtr makeTimesAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a unary minus expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API UnaryMinusPtr makeUnaryMinus( ExprPtr operand );
		/**
		*\brief
		*	Creates a unary plus expression (its type is the operand type).
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API UnaryPlusPtr makeUnaryPlus( ExprPtr operand );
		/**
		*\brief
		*	Creates a bitwise XOR assignment expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API XorAssignPtr makeXorAssign( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a dummy expression (base Expr with Kind::eIdentifier and the Flag::eDummy flag).
		*\param[in] type
		*	The expression type.
		*\return
		*	The created expression.
		*/
		SDAST_API ExprPtr makeDummyExpr( type::TypePtr type );

		/**
		*\brief
		*	Creates a literal expression, copy of another literal.
		*\param[in] rhs
		*	The copied literal.
		*\return
		*	The created expression.
		*/
		SDAST_API LiteralPtr makeLiteral( Literal const & rhs );
		/**
		*\brief
		*	Creates an identifier expression, copy of another identifier.
		*\param[in] rhs
		*	The copied identifier.
		*\return
		*	The created expression.
		*/
		SDAST_API IdentifierPtr makeIdentifier( Identifier const & rhs );

		/**
		*\brief
		*	Creates an equality comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API EqualPtr makeEqual( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a greater than comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API GreaterPtr makeGreater( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a greater or equal comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API GreaterEqualPtr makeGreaterEqual( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a less than comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LessPtr makeLess( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a less or equal comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LessEqualPtr makeLessEqual( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates an inequality comparison expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API NotEqualPtr makeNotEqual( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a logical AND expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogAndPtr makeLogAnd( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );
		/**
		*\brief
		*	Creates a logical NOT expression.
		*\param[in] type
		*	The expression type.
		*\param[in] operand
		*	The operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogNotPtr makeLogNot( type::TypePtr type, ExprPtr operand );
		/**
		*\brief
		*	Creates a logical OR expression.
		*\param[in] type
		*	The expression type.
		*\param[in] lhs
		*	The left hand operand.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The created expression.
		*/
		SDAST_API LogOrPtr makeLogOr( type::TypePtr type, ExprPtr lhs, ExprPtr rhs );

		/**
		*\brief
		*	Creates a combined image access call expression, from variadic arguments.
		*\tparam Params
		*	The arguments types (convertible to ExprPtr).
		*\param[in] type
		*	The call result type.
		*\param[in] texelAccess
		*	The combined image access function.
		*\param[in] args
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		template< typename ... Params >
		CombinedImageAccessCallPtr makeCombinedImageAccessCall( type::TypePtr type
			, CombinedImageAccess texelAccess
			, Params && ... args )
		{
			ExprList argList;
			( argList.emplace_back( std::forward< Params >( args ) ), ... );
			return makeCombinedImageAccessCall( std::move( type )
				, texelAccess
				, std::move( argList ) );
		}

		/**
		*\brief
		*	Creates a storage image access call expression, from variadic arguments.
		*\tparam Params
		*	The arguments types (convertible to ExprPtr).
		*\param[in] type
		*	The call result type.
		*\param[in] imageAccess
		*	The storage image access function.
		*\param[in] args
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		template< typename ... Params >
		StorageImageAccessCallPtr makeStorageImageAccessCall( type::TypePtr type
			, StorageImageAccess imageAccess
			, Params && ... args )
		{
			ExprList argList;
			( argList.emplace_back( std::forward< Params >( args ) ), ... );
			return makeStorageImageAccessCall( std::move( type )
				, imageAccess
				, std::move( argList ) );
		}

		/**
		*\brief
		*	Creates an intrinsic call expression, from variadic arguments.
		*\tparam Params
		*	The arguments types (convertible to ExprPtr).
		*\param[in] type
		*	The call result type.
		*\param[in] intrinsic
		*	The intrinsic function.
		*\param[in] args
		*	The call arguments.
		*\return
		*	The created expression.
		*/
		template< typename ... Params >
		IntrinsicCallPtr makeIntrinsicCall( type::TypePtr type
			, Intrinsic intrinsic
			, Params && ... args )
		{
			ExprList argList;
			( argList.emplace_back( std::forward< Params >( args ) ), ... );
			return makeIntrinsicCall( std::move( type )
				, intrinsic
				, std::move( argList ) );
		}

		/**
		*\brief
		*	Allocates memory for an expression from the allocator, and constructs it there (the memory is released if the constructor throws an ast::Exception).
		*\tparam ExprT
		*	The expression type.
		*\param[in] params
		*	The expression constructor parameters, following the expressions cache.
		*\return
		*	The created expression.
		*/
		template< typename ExprT
			, typename ... ParamsT >
		std::unique_ptr< ExprT, DeleteExpr > makeExpr( ParamsT && ... params )
		{
			auto mem = m_allocator->allocate( sizeof( ExprT ) );
			++m_allocatedExprs;

			try
			{
				return std::unique_ptr< ExprT, DeleteExpr >{ new ( mem )ExprT{ *this, std::forward< ParamsT >( params )... } };
			}
			catch ( ast::Exception & )
			{
				--m_allocatedExprs;
				m_allocator->deallocate( mem, sizeof( ExprT ) );
				throw;
			}
		}

		/**
		*\brief
		*	Retrieves the allocator.
		*\return
		*	The allocator.
		*/
		ShaderAllocatorBlock & getAllocator()const
		{
			return *m_allocator;
		}

	private:
		friend struct DeleteExpr;

		void freeExpr( Expr * expr )noexcept;

	private:
		ShaderAllocatorBlock * m_allocator;
		int64_t m_allocatedExprs{};
	};
}

#endif
