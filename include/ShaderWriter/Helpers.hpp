/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Helpers_H___
#define ___SDW_Helpers_H___

#include "ShaderWriterPrerequisites.hpp"

#include <ShaderAST/Expr/ExprIdentifier.hpp>
#include <ShaderAST/Expr/ExprList.hpp>
#include <ShaderAST/Expr/ExprLiteral.hpp>
#include <ShaderAST/Expr/SwizzleKind.hpp>
#include <ShaderAST/Type/Type.hpp>
#include <ShaderAST/Stmt/Stmt.hpp>
#include <ShaderAST/Stmt/StmtContainer.hpp>
#include <ShaderAST/Stmt/StmtFunctionDecl.hpp>
#include <ShaderAST/Stmt/StmtInputGeometryLayout.hpp>
#include <ShaderAST/Stmt/StmtOutputGeometryLayout.hpp>
#include <ShaderAST/Stmt/StmtPerVertexDecl.hpp>
#include <ShaderAST/Stmt/StmtVariableDecl.hpp>
#include <ShaderAST/Type/TypeImage.hpp>
#include <ShaderAST/Type/TypeCombinedImage.hpp>
#include <ShaderAST/Type/TypeStruct.hpp>
#include <ShaderAST/Var/Variable.hpp>
#include <ShaderAST/Visitors/GetExprName.hpp>

namespace sdw
{
	using namespace ::ast;

	/**
	*\brief
	*	Groups a descriptor binding and its descriptor set.
	*/
	struct LocationHelper
	{
		uint32_t binding; //!< The binding index.
		uint32_t set; //!< The descriptor set index.
	};

	/**
	*\brief
	*	Concept for the types usable as binding or set indices in makeLocation.
	*\remarks
	*	Satisfied by uint32_t, or by enumerations whose underlying type is uint32_t.
	*/
	template< typename TypeT >
	concept U32Compatible = std::is_same_v< uint32_t, TypeT >
		|| std::is_same_v< uint32_t, std::underlying_type_t< TypeT > >;

	/**
	*\brief
	*	Creates a LocationHelper from a binding and a set.
	*\param[in] binding
	*	The binding index.
	*\param[in] set
	*	The descriptor set index.
	*\return
	*	The location.
	*/
	template< U32Compatible BindingT, U32Compatible SetT >
	LocationHelper makeLocation( BindingT binding, SetT set )
	{
		return { .binding = uint32_t( binding ), .set = uint32_t( set ) };
	}

	/**
	*\brief
	*	Retrieves the AST type matching the given C++ value type.
	*\remarks
	*	Struct, RayDesc and Sampler types are not supported (asserts and returns nullptr).
	*\tparam ValueT
	*	The sdw value type.
	*\param[in] cache
	*	The types cache.
	*\return
	*	The type.
	*/
	template< typename ValueT >
	ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	/**
	*\brief
	*	Creates a condition expression from a value.
	*\param[in] value
	*	The value (usually a Boolean).
	*\return
	*	value.makeCondition().
	*/
	template< typename ValueT >
	expr::ExprPtr makeCondition( ValueT value );
	/**
	*\brief
	*	Retrieves the image configuration of an image value type.
	*\tparam ValueT
	*	The image type.
	*\return
	*	The configuration (default one if ValueT is not a storage image type).
	*/
	template< typename ValueT >
	ast::type::ImageConfiguration makeConfig();
	/**
	*\brief
	*	Retrieves the current statements container of a writer.
	*\param[in] shader
	*	The shader writer.
	*\return
	*	The container.
	*/
	SDW_API ast::stmt::Container * getContainer( ShaderWriter const & shader );
	/**
	*\brief
	*	Retrieves the currently instantiated ShaderWriter.
	*\remarks
	*	Only one ShaderWriter can exist at once.
	*\return
	*	The writer.
	*/
	SDW_API ShaderWriter & getCurrentWriter();
	/**
	*\brief
	*	Retrieves the next variable ID from the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The ID.
	*/
	SDW_API uint32_t getNextVarId( ShaderWriter & writer );
	/**
	*\brief
	*	Retrieves the next variable ID from a builder.
	*\param[in] builder
	*	The shader builder.
	*\return
	*	The ID.
	*/
	SDW_API uint32_t getNextVarId( ShaderBuilder & builder );
	/**
	*\brief
	*	Registers a function in the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\param[in] type
	*	The function type.
	*\param[in] name
	*	The function name.
	*\param[in] flags
	*	The function flags (ast::stmt::FunctionFlag combination).
	*\return
	*	The function variable.
	*/
	SDW_API ast::var::VariablePtr registerFunction( ShaderWriter & writer
		, ast::type::FunctionPtr type
		, std::string name
		, uint32_t flags );
	/**
	*\name
	*	Caches and builder accessors.
	*/
	/**@{*/
	/**
	*\brief
	*	Retrieves the statements cache.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The statements cache.
	*/
	SDW_API ast::stmt::StmtCache & getStmtCache( ShaderWriter const & writer );
	/**
	*\brief
	*	Retrieves the statements cache.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The statements cache.
	*/
	SDW_API ast::stmt::StmtCache & getStmtCache( ShaderWriter const * writer );
	/**
	*\brief
	*	Retrieves the statements cache.
	*\param[in] shader
	*	The shader.
	*\return
	*	The statements cache.
	*/
	SDW_API ast::stmt::StmtCache & getStmtCache( Shader const & shader );
	/**
	*\brief
	*	Retrieves the statements cache.
	*\param[in] builder
	*	The shader builder.
	*\return
	*	The statements cache.
	*/
	SDW_API ast::stmt::StmtCache & getStmtCache( ShaderBuilder const & builder );
	/**
	*\brief
	*	Retrieves the expressions cache.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The expressions cache.
	*/
	SDW_API ast::expr::ExprCache & getExprCache( ShaderWriter const & writer );
	/**
	*\brief
	*	Retrieves the expressions cache.
	*\param[in] shader
	*	The shader.
	*\return
	*	The expressions cache.
	*/
	SDW_API ast::expr::ExprCache & getExprCache( Shader const & shader );
	/**
	*\brief
	*	Retrieves the expressions cache.
	*\param[in] builder
	*	The shader builder.
	*\return
	*	The expressions cache.
	*/
	SDW_API ast::expr::ExprCache & getExprCache( ShaderBuilder const & builder );
	/**
	*\brief
	*	Retrieves the types cache.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The types cache.
	*/
	SDW_API ast::type::TypesCache & getTypesCache( ShaderWriter const & writer );
	/**
	*\brief
	*	Retrieves the types cache.
	*\param[in] shader
	*	The shader.
	*\return
	*	The types cache.
	*/
	SDW_API ast::type::TypesCache & getTypesCache( Shader const & shader );
	/**
	*\brief
	*	Retrieves the types cache.
	*\param[in] builder
	*	The shader builder.
	*\return
	*	The types cache.
	*/
	SDW_API ast::type::TypesCache & getTypesCache( ShaderBuilder const & builder );
	/**
	*\brief
	*	Retrieves the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The builder.
	*/
	SDW_API ShaderBuilder & getBuilder( ShaderWriter & writer );
	/**
	*\brief
	*	Retrieves the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\return
	*	The builder.
	*/
	SDW_API ShaderBuilder const & getBuilder( ShaderWriter const & writer );

	/**@}*/
	/**
	*\name
	*	Literal expressions creation.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates a bool literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, bool value );
	/**
	*\brief
	*	Creates a int8_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, int8_t value );
	/**
	*\brief
	*	Creates a int16_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, int16_t value );
	/**
	*\brief
	*	Creates a int32_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, int32_t value );
	/**
	*\brief
	*	Creates a int64_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, int64_t value );
	/**
	*\brief
	*	Creates a uint8_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, uint8_t value );
	/**
	*\brief
	*	Creates a uint16_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, uint16_t value );
	/**
	*\brief
	*	Creates a uint32_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, uint32_t value );
	/**
	*\brief
	*	Creates a uint64_t literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, uint64_t value );
	/**
	*\brief
	*	Creates a float literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, float value );
	/**
	*\brief
	*	Creates a double literal expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal.
	*/
	SDW_API expr::LiteralPtr makeLiteral( ShaderWriter const & writer
		, double value );

	/**@}*/
	/**
	*\name
	*	Expression creation.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates an identifier expression for a variable.
	*\param[in] writer
	*	The shader writer.
	*\param[in] var
	*	The variable.
	*\param[in] force
	*	Unused.
	*\return
	*	The identifier expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, var::VariablePtr const & var
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a bool value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, bool value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a int8_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, int8_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a int16_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, int16_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a int32_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, int32_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a int64_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, int64_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a uint8_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, uint8_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a uint16_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, uint16_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a uint32_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, uint32_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a uint64_t value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, uint64_t value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a float value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, float value
		, bool force = true );
	/**
	*\brief
	*	Creates a literal expression from a double value.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, double value
		, bool force = true );
	/**
	*\brief
	*	Creates a uint32_t literal expression from memory semantics.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The memory semantics.
	*\param[in] force
	*	Unused.
	*\return
	*	The literal expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, type::MemorySemantics value
		, bool force = true );
	/**
	*\brief
	*	Clones an expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] expr
	*	The expression.
	*\param[in] force
	*	Unused.
	*\return
	*	The cloned expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, ast::expr::Expr const * expr
		, bool force = true );
	/**
	*\brief
	*	Clones an expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] expr
	*	The expression.
	*\param[in] force
	*	Unused.
	*\return
	*	The cloned expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, ast::expr::Expr const & expr
		, bool force = true );

	/**@}*/
	/**
	*\brief
	*	Creates an expression from a value, and flags it as constant.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The value.
	*\param[in] force
	*	Forwarded to makeExpr.
	*\return
	*	The constant expression.
	*/
	template< typename T >
	expr::ExprPtr makeConstExpr( ShaderWriter const & writer
		, T const & value
		, bool force = true );

	/**
	*\brief
	*	Creates a function arguments list holding a clone of an expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] expr
	*	The expression.
	*\return
	*	The arguments list.
	*/
	SDW_API expr::ExprList makeFnArg( ShaderWriter const & writer
		, ast::expr::Expr const * expr );
	/**
	*\brief
	*	Creates a function arguments list holding a clone of an expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] expr
	*	The expression.
	*\return
	*	The arguments list.
	*/
	SDW_API expr::ExprList makeFnArg( ShaderWriter const & writer
		, ast::expr::Expr const & expr );

	/**
	*\brief
	*	Creates a variable initialisation expression.
	*\param[in] var
	*	The initialised variable.
	*\param[in] init
	*	The initialiser expression.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeInit( var::VariablePtr var
		, expr::ExprPtr init );
	/**
	*\brief
	*	Creates an aggregate initialisation expression for a variable.
	*\param[in] var
	*	The initialised variable.
	*\param[in] init
	*	The initialiser expressions.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAggrInit( var::VariablePtr var
		, expr::ExprList && init );
	/**
	*\brief
	*	Creates an aggregate initialisation expression for a type (unnamed aggregate).
	*\param[in] type
	*	The aggregate type.
	*\param[in] init
	*	The initialiser expressions.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAggrInit( type::TypePtr type
		, expr::ExprList && init );
	/**
	*\name
	*	Operators and other expressions creation.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates an addition expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAdd( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a subtraction expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeMinus( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a multiplication expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeTimes( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a division expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeDivide( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a modulo expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeModulo( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a left shift expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLShift( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a right shift expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeRShift( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise and expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeBitAnd( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise or expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeBitOr( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise xor expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeBitXor( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise not expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeBitNot( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a copy expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeCopy( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a logical and expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLogAnd( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a logical or expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLogOr( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a logical not expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLogNot( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates an assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates an addition assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAddAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a subtraction assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeMinusAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a multiplication assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeTimesAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a division assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeDivideAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a modulo assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeModuloAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a left shift assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLShiftAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a right shift assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeRShiftAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise and assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeAndAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise or assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeOrAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a bitwise xor assignment expression.
	*\param[in] type
	*	The expression type.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeXorAssign( type::TypePtr type
		, expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates an array access expression.
	*\param[in] type
	*	The accessed element type.
	*\param[in] array
	*	The array expression.
	*\param[in] index
	*	The index expression.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeArrayAccess( type::TypePtr type
		, expr::ExprPtr array
		, expr::ExprPtr index );
	/**
	*\brief
	*	Creates an unary minus expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeUnMinus( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates an unary plus expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeUnPlus( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a post-increment expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makePostInc( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a post-decrement expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makePostDec( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a pre-increment expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makePreInc( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates a pre-decrement expression.
	*\param[in] operand
	*	The operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makePreDec( expr::ExprPtr operand );
	/**
	*\brief
	*	Creates an equality comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeEqual( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates an inequality comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeNEqual( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a less than comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLess( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a less than or equal comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeLEqual( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a greater than comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeGreater( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a greater than or equal comparison expression (boolean result).
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeGEqual( expr::ExprPtr lhs
		, expr::ExprPtr rhs );
	/**
	*\brief
	*	Creates a function call expression.
	*\param[in] type
	*	The return type.
	*\param[in] name
	*	The function identifier.
	*\param[in] args
	*	The arguments.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeFnCall( type::TypePtr type
		, expr::IdentifierPtr name
		, expr::ExprList && args );
	/**
	*\brief
	*	Creates a member function call expression.
	*\param[in] type
	*	The return type.
	*\param[in] name
	*	The function identifier.
	*\param[in] instance
	*	The instance identifier.
	*\param[in] args
	*	The arguments.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeFnCall( type::TypePtr type
		, expr::IdentifierPtr name
		, expr::IdentifierPtr instance
		, expr::ExprList && args );
	/**
	*\brief
	*	Creates a composite construct expression (vector, matrix, ...).
	*\param[in] composite
	*	The composite type.
	*\param[in] component
	*	The component type kind.
	*\param[in] args
	*	The constructor arguments.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeCompositeCtor( expr::CompositeType composite
		, type::Kind component
		, expr::ExprList && args );
	/**
	*\brief
	*	Creates a composite construct expression combining an image and a sampler.
	*\param[in] image
	*	The image expression.
	*\param[in] sampler
	*	The sampler expression.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeCompositeCtor( expr::ExprPtr image
		, expr::ExprPtr sampler );
	/**
	*\brief
	*	Creates a member selection expression.
	*\param[in] outer
	*	The outer (struct) expression.
	*\param[in] memberIndex
	*	The selected member index.
	*\param[in] flags
	*	The member variable flags.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeMbrSelect( expr::ExprPtr outer
		, uint32_t memberIndex
		, uint64_t flags );
	/**
	*\brief
	*	Creates a swizzle expression.
	*\param[in] outer
	*	The swizzled expression.
	*\param[in] swizzle
	*	The swizzle.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeSwizzle( expr::ExprPtr outer
		, expr::SwizzleKind swizzle );
	/**
	*\brief
	*	Creates a ternary (question) expression.
	*\param[in] type
	*	The result type.
	*\param[in] ctrlExpr
	*	The condition.
	*\param[in] trueExpr
	*	The expression selected when the condition is true.
	*\param[in] falseExpr
	*	The expression selected when the condition is false.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeQuestion( type::TypePtr type
		, expr::ExprPtr ctrlExpr
		, expr::ExprPtr trueExpr
		, expr::ExprPtr falseExpr );
	/**
	*\brief
	*	Creates a cast expression.
	*\param[in] destType
	*	The destination type.
	*\param[in] operand
	*	The cast expression.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeCast( type::TypePtr destType
		, expr::ExprPtr operand );
	/**
	*\brief
	*	Creates an identifier expression.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] cache
	*	The types cache.
	*\param[in] var
	*	The variable.
	*\return
	*	The identifier.
	*/
	SDW_API expr::IdentifierPtr makeIdent( expr::ExprCache & exprCache
		, type::TypesCache & cache
		, var::VariablePtr var );
	/**
	*\brief
	*	Creates a DispatchMeshNV intrinsic call expression.
	*\param[in] cache
	*	The types cache.
	*\param[in] payload
	*	The task payload.
	*\param[in] numTasks
	*	The tasks count.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeDispatchMeshNV( type::TypesCache & cache
		, expr::ExprPtr payload
		, expr::ExprPtr numTasks );

	/**@}*/
	/**
	*\name
	*	Statements creation.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates a simple statement (expression statement).
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] expr
	*	The expression.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeSimple( stmt::StmtCache & stmtCache
		, expr::ExprPtr expr );
	/**
	*\brief
	*	Creates a structure declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] type
	*	The structure type.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeStructureDecl( stmt::StmtCache & stmtCache
		, type::StructPtr type );
	/**
	*\brief
	*	Creates a uniform buffer declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] uboInstance
	*	The buffer variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeConstantBufferDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr uboInstance
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a storage buffer declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] ssboInstance
	*	The buffer variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeShaderBufferDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr ssboInstance
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a buffer reference declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] type
	*	The buffer reference type.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeBufferReferenceDecl( stmt::StmtCache & stmtCache
		, type::TypePtr type );
	/**
	*\brief
	*	Creates a return statement with a value.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] expr
	*	The returned expression.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeReturn( stmt::StmtCache & stmtCache
		, expr::ExprPtr expr );
	/**
	*\brief
	*	Creates a return statement without value.
	*\param[in] stmtCache
	*	The statements cache.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeReturn( stmt::StmtCache & stmtCache );
	/**
	*\brief
	*	Creates a variable declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\return
	*	The statement.
	*/
	SDW_API stmt::VariableDeclPtr makeVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var );
	/**
	*\brief
	*	Creates a hit attribute variable declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeHitAttributeVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var );
	/**
	*\brief
	*	Creates a callable data variable declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The variable location.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeInOutCallableDataVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location );
	/**
	*\brief
	*	Creates a ray payload variable declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The variable location.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeInOutRayPayloadVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location );
	/**
	*\brief
	*	Creates a shader input/output variable declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The variable location.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeInOutVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location );
	/**
	*\brief
	*	Creates a shader output variable declaration statement, with a stream index.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The variable location.
	*\param[in] streamIndex
	*	The geometry stream index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeInOutStreamVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location
		, uint32_t streamIndex );
	/**
	*\brief
	*	Creates a shader output variable declaration statement, with a blend index.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The variable location.
	*\param[in] blendIndex
	*	The blend index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeInOutBlendVariableDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location
		, uint32_t blendIndex );
	/**
	*\brief
	*	Creates a specialisation constant declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] location
	*	The specialisation constant ID.
	*\param[in] literal
	*	The default value.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeSpecialisationConstantDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t location
		, expr::LiteralPtr literal );
	/**
	*\brief
	*	Creates a sampled image declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeSampledImageDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a combined image/sampler declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeCombinedImageDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a storage image declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeImageDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates an acceleration structure declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeAccelerationStructureDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a sampler declaration statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] var
	*	The variable.
	*\param[in] bindingPoint
	*	The binding index.
	*\param[in] bindingSet
	*	The descriptor set index.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeSamplerDecl( stmt::StmtCache & stmtCache
		, var::VariablePtr var
		, uint32_t bindingPoint
		, uint32_t bindingSet );
	/**
	*\brief
	*	Creates a mesh tasks dispatch statement.
	*\param[in] stmtCache
	*	The statements cache.
	*\param[in] numGroupsX
	*	The groups count on X.
	*\param[in] numGroupsY
	*	The groups count on Y.
	*\param[in] numGroupsZ
	*	The groups count on Z.
	*\param[in] payload
	*	The task payload.
	*\return
	*	The statement.
	*/
	SDW_API stmt::StmtPtr makeDispatchMesh( stmt::StmtCache & stmtCache
		, expr::ExprPtr numGroupsX
		, expr::ExprPtr numGroupsY
		, expr::ExprPtr numGroupsZ
		, expr::ExprPtr payload );

	/**@}*/
	/**
	*\brief
	*	Creates an expressions list from a list of values.
	*\param[in] writer
	*	The shader writer.
	*\param[in] values
	*	The values.
	*\param[in] force
	*	Forwarded to makeExpr.
	*\return
	*	The expressions list.
	*/
	template< typename T >
	expr::ExprList makeExpr( ShaderWriter const & writer
		, std::vector< T > const & values
		, bool force = true );
	/**
	*\brief
	*	Creates an expressions list from a list of values, each one flagged as constant.
	*\param[in] writer
	*	The shader writer.
	*\param[in] value
	*	The values.
	*\param[in] force
	*	Forwarded to makeExpr.
	*\return
	*	The expressions list.
	*/
	template< typename T >
	expr::ExprList makeConstExpr( ShaderWriter const & writer
		, std::vector< T > const & value
		, bool force = true );

	/**
	*\name
	*	Statements and variables registration.
	*/
	/**@{*/
	/**
	*\brief
	*	Adds a statement to the current block of the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] stmt
	*	The statement.
	*/
	SDW_API void addStmt( ShaderBuilder & builder
		, stmt::StmtPtr stmt );
	/**
	*\brief
	*	Adds a statement to the current block of the writer.
	*\param[in] writer
	*	The shader writer.
	*\param[in] stmt
	*	The statement.
	*/
	SDW_API void addStmt( ShaderWriter & writer
		, stmt::StmtPtr stmt );
	/**
	*\brief
	*	Adds a statement to the global scope of the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] stmt
	*	The statement.
	*/
	SDW_API void addGlobalStmt( ShaderBuilder & builder
		, stmt::StmtPtr stmt );
	/**
	*\brief
	*	Adds a statement to the global scope of the writer.
	*\param[in] writer
	*	The shader writer.
	*\param[in] stmt
	*	The statement.
	*/
	SDW_API void addGlobalStmt( ShaderWriter & writer
		, stmt::StmtPtr stmt );
	/**
	*\brief
	*	Registers a variable name in the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerName( ShaderBuilder & builder
		, std::string name
		, type::TypePtr type );
	/**
	*\brief
	*	Registers a variable name in the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerName( ShaderBuilder & builder
		, std::string name
		, type::TypePtr type
		, var::Flag flag );
	/**
	*\brief
	*	Registers a variable name in the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\param[in] flags
	*	The variable flags (ast::var::Flag combination).
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerName( ShaderBuilder & builder
		, std::string name
		, type::TypePtr type
		, uint64_t flags );
	/**
	*\brief
	*	Registers a variable name in the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerName( ShaderWriter & writer
		, std::string name
		, type::TypePtr type );
	/**
	*\brief
	*	Registers a variable name in the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\param[in] flags
	*	The variable flags (ast::var::Flag combination).
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerName( ShaderWriter & writer
		, std::string name
		, type::TypePtr type
		, uint64_t flags );
	/**
	*\brief
	*	Registers a member variable of an outer variable.
	*\param[in] writer
	*	The shader writer.
	*\param[in] outer
	*	The outer variable.
	*\param[in] name
	*	The member name.
	*\param[in] type
	*	The member type.
	*\return
	*	The member variable.
	*/
	SDW_API var::VariablePtr registerMember( ShaderWriter & writer
		, var::VariablePtr outer
		, std::string name
		, type::TypePtr type );
	/**
	*\brief
	*	Registers a block (interface block) variable.
	*\param[in] writer
	*	The shader writer.
	*\param[in] name
	*	The variable name.
	*\param[in] type
	*	The variable type.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerBlockVariable( ShaderWriter & writer
		, std::string name
		, type::TypePtr type );
	/**
	*\brief
	*	Registers a storage buffer variable.
	*\param[in] writer
	*	The shader writer.
	*\param[in] name
	*	The buffer name.
	*\param[in] type
	*	The buffer type.
	*\param[in] binding
	*	The binding index.
	*\param[in] set
	*	The descriptor set index.
	*\param[in] flag
	*	The variable flag.
	*\param[in] enabled
	*	Tells whether the buffer is enabled.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr registerStorageBuffer( ShaderWriter & writer
		, std::string name
		, type::TypePtr type
		, uint32_t binding
		, uint32_t set
		, var::Flag flag = var::Flag::eStorageBuffer
		, bool enabled = true );
	/**
	*\brief
	*	Tells if a variable is registered in the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] name
	*	The variable name.
	*\param[in] isLocale
	*	true to search in the current scope, false to search the global scope.
	*\return
	*	true if found.
	*/
	SDW_API bool hasVariable( ShaderBuilder const & builder
		, std::string_view name
		, bool isLocale );
	/**
	*\brief
	*	Retrieves a variable registered in the builder.
	*\param[in] builder
	*	The shader builder.
	*\param[in] name
	*	The variable name.
	*\param[in] isLocale
	*	true to search in the current scope, false to search the global scope.
	*\return
	*	The variable.
	*/
	SDW_API var::VariablePtr getVariable( ShaderBuilder const & builder
		, std::string_view name
		, bool isLocale );
	/**
	*\brief
	*	Retrieves a member variable of an outer variable.
	*\param[in] writer
	*	The shader writer.
	*\param[in] outer
	*	The outer variable.
	*\param[in] name
	*	The member name.
	*\return
	*	The member variable.
	*/
	SDW_API var::VariablePtr getMemberVariable( ShaderWriter const & writer
		, ast::var::VariablePtr outer
		, std::string_view name );

	/**@}*/
	/**
	*\brief
	*	Adds a typed statement to the current block of the writer.
	*\param[in] writer
	*	The shader writer.
	*\param[in] stmt
	*	The statement.
	*/
	template< typename StmtT >
	void addStmt( ShaderWriter & writer
		, stmt::StmtPtrT< StmtT > stmt )
	{
#pragma warning( push )
#pragma warning( disable: 4946 )
		addStmt( writer, stmt::StmtPtr{ reinterpret_cast< stmt::Stmt * >( stmt.release() ) } );
#pragma warning( pop )
	}

	/**
	*\brief
	*	Retrieves the variable of the identifier found in a value's expression.
	*\param[in] value
	*	The value.
	*\return
	*	The variable, nullptr if no identifier was found.
	*/
	SDW_API var::VariablePtr findIdentVar( Value const & value );

	/**
	*\name
	*	Types creation (forwarded to the type's types cache).
	*/
	/**@{*/
	/**
	*\brief
	*	Creates an array type.
	*\param[in] type
	*	The element type.
	*\param[in] dimension
	*	The array size.
	*\return
	*	The type.
	*/
	SDW_API type::TypePtr makeArrayType( type::TypePtr type
		, uint32_t dimension );
	/**
	*\brief
	*	Creates a compute shader input type.
	*\param[in] type
	*	The input type.
	*\param[in] localSizeX
	*	The workgroup size on X.
	*\param[in] localSizeY
	*	The workgroup size on Y.
	*\param[in] localSizeZ
	*	The workgroup size on Z.
	*\return
	*	The type.
	*/
	SDW_API type::TypePtr makeComputeInputType( type::TypePtr type
		, uint32_t localSizeX
		, uint32_t localSizeY
		, uint32_t localSizeZ );
	/**
	*\brief
	*	Creates a fragment shader input type.
	*\param[in] type
	*	The input type.
	*\param[in] origin
	*	The fragment origin.
	*\param[in] center
	*	The fragment center.
	*\param[in] ordering
	*	The invocation ordering.
	*\return
	*	The type.
	*/
	SDW_API type::FragmentInputPtr makeFragmentInputType( type::TypePtr type
		, FragmentOrigin origin
		, FragmentCenter center
		, InvocationOrdering ordering );
	/**
	*\brief
	*	Creates a geometry shader input type.
	*\param[in] type
	*	The input type.
	*\param[in] layout
	*	The input layout.
	*\return
	*	The type.
	*/
	SDW_API type::GeometryInputPtr makeGeometryInputType( type::TypePtr type
		, type::InputLayout layout );
	/**
	*\brief
	*	Creates a geometry shader output type.
	*\param[in] type
	*	The output type.
	*\param[in] layout
	*	The output layout.
	*\param[in] count
	*	The maximum output vertices count.
	*\return
	*	The type.
	*/
	SDW_API type::GeometryOutputPtr makeGeometryOutputType( type::TypePtr type
		, type::OutputLayout layout
		, uint32_t count );
	/**
	*\brief
	*	Creates a tessellation output patch type.
	*\param[in] type
	*	The patch type.
	*\param[in] location
	*	The patch location.
	*\return
	*	The type.
	*/
	SDW_API type::TessellationOutputPatchPtr makeTessellationOutputPatchType( type::TypePtr type
		, uint32_t location );
	/**
	*\brief
	*	Creates a tessellation control shader input type.
	*\param[in] type
	*	The input type.
	*\param[in] inputVertices
	*	The input vertices count.
	*\return
	*	The type.
	*/
	SDW_API type::TessellationControlInputPtr makeTessellationControlInputType( type::TypePtr type
		, uint32_t inputVertices );
	/**
	*\brief
	*	Creates a tessellation control shader output type.
	*\param[in] type
	*	The output type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] partitioning
	*	The partitioning.
	*\param[in] topology
	*	The output topology.
	*\param[in] order
	*	The primitive ordering.
	*\param[in] outputVertices
	*	The output vertices count.
	*\return
	*	The type.
	*/
	SDW_API type::TessellationControlOutputPtr makeTessellationControlOutputType( type::TypePtr type
		, type::PatchDomain domain
		, type::Partitioning partitioning
		, type::OutputTopology topology
		, type::PrimitiveOrdering order
		, uint32_t outputVertices );
	/**
	*\brief
	*	Creates a tessellation input patch type.
	*\param[in] type
	*	The patch type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] location
	*	The patch location.
	*\return
	*	The type.
	*/
	SDW_API type::TessellationInputPatchPtr makeTessellationInputPatchType( type::TypePtr type
		, type::PatchDomain domain
		, uint32_t location );
	/**
	*\brief
	*	Creates a tessellation evaluation shader input type.
	*\param[in] type
	*	The input type.
	*\param[in] domain
	*	The patch domain.
	*\param[in] partitioning
	*	The partitioning.
	*\param[in] order
	*	The primitive ordering.
	*\param[in] inputVertices
	*	The input vertices count.
	*\return
	*	The type.
	*/
	SDW_API type::TessellationEvaluationInputPtr makeTessellationEvaluationInputType( type::TypePtr type
		, type::PatchDomain domain
		, type::Partitioning partitioning
		, type::PrimitiveOrdering order
		, uint32_t inputVertices );
	/**
	*\brief
	*	Creates a mesh shader primitive output type.
	*\param[in] type
	*	The output type.
	*\param[in] topology
	*	The output topology.
	*\param[in] maxPrimitives
	*	The maximum primitives count.
	*\return
	*	The type.
	*/
	SDW_API type::MeshPrimitiveOutputPtr makeMeshPrimitiveOutputType( type::TypePtr type
		, type::OutputTopology topology
		, uint32_t maxPrimitives );
	/**
	*\brief
	*	Creates a mesh shader vertex output type.
	*\param[in] type
	*	The output type.
	*\param[in] maxVertices
	*	The maximum vertices count.
	*\return
	*	The type.
	*/
	SDW_API type::MeshVertexOutputPtr makeMeshVertexOutputType( type::TypePtr type
		, uint32_t maxVertices );
	/**
	*\brief
	*	Creates an incoming task payload (EXT) type.
	*\param[in] type
	*	The payload type.
	*\return
	*	The type.
	*/
	SDW_API type::TaskPayloadInPtr makeTaskPayloadInType( type::TypePtr type );
	/**
	*\brief
	*	Creates an incoming task payload (NV) type.
	*\param[in] type
	*	The payload type.
	*\return
	*	The type.
	*/
	SDW_API type::TaskPayloadInNVPtr makeTaskPayloadInNVType( type::TypePtr type );
	/**
	*\brief
	*	Creates a task payload (EXT) type.
	*\param[in] type
	*	The payload type.
	*\return
	*	The type.
	*/
	SDW_API type::TaskPayloadPtr makeTaskPayloadType( type::TypePtr type );
	/**
	*\brief
	*	Creates a task payload (NV) type.
	*\param[in] type
	*	The payload type.
	*\return
	*	The type.
	*/
	SDW_API type::TaskPayloadNVPtr makeTaskPayloadNVType( type::TypePtr type );
	/**
	*\brief
	*	Retrieves the explicit layout version of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The type.
	*/
	SDW_API type::TypePtr makeExplicitLayoutType( type::TypePtr type );
	/**
	*\brief
	*	Retrieves the non explicit layout version of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The type.
	*/
	SDW_API type::TypePtr makeNonExplicitLayoutType( type::TypePtr type );
	/**
	*\brief
	*	Creates a storage buffer type holding a runtime sized array.
	*\remarks
	*	The type is named name + "Type"; if empty, a member named "data" is registered with an unknown array size.
	*\param[in] cache
	*	The types cache.
	*\param[in] name
	*	The buffer name.
	*\param[in] layout
	*	The memory layout.
	*\param[in] dataType
	*	The array element type.
	*\return
	*	The type.
	*/
	SDW_API type::StorageBufferPtr makeArrayStorageBufferType( type::TypesCache & cache
		, std::string const & name
		, type::MemoryLayout layout
		, Struct const & dataType );
	/**
	*\brief
	*	Creates a storage buffer type holding a runtime sized array.
	*\remarks
	*	The type is named name + "Type"; if empty, a member named "data" is registered with an unknown array size.
	*\param[in] cache
	*	The types cache.
	*\param[in] name
	*	The buffer name.
	*\param[in] layout
	*	The memory layout.
	*\param[in] dataType
	*	The array element type.
	*\return
	*	The type.
	*/
	SDW_API type::StorageBufferPtr makeArrayStorageBufferType( type::TypesCache & cache
		, std::string const & name
		, type::MemoryLayout layout
		, type::TypePtr dataType );
	/**
	*\brief
	*	Creates a storage buffer type.
	*\param[in] cache
	*	The types cache.
	*\param[in] name
	*	The type name.
	*\param[in] layout
	*	The memory layout.
	*\param[in] isArray
	*	Forwarded to StorageBuffer::makeType.
	*\return
	*	The type.
	*/
	SDW_API ast::type::StorageBufferPtr makeStorageBufferType( ast::type::TypesCache & cache
		, std::string const & name
		, ast::type::MemoryLayout layout
		, bool isArray );
	/**@}*/
}

#include "Helpers.inl"

#endif
