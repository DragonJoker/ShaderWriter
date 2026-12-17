/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Writer_H___
#define ___SDW_Writer_H___

#include "ShaderWriter/BaseTypes/HitAttribute.hpp"
#include "ShaderWriter/BaseTypes/RayPayload.hpp"
#include "ShaderWriter/BaseTypes/RayQuery.hpp"
#include "ShaderWriter/BaseTypes/SampledImage.hpp"
#include "ShaderWriter/CompositeTypes/ArrayStorageBuffer.hpp"
#include "ShaderWriter/CompositeTypes/BufferReference.hpp"
#include "ShaderWriter/CompositeTypes/Builtins.hpp"
#include "ShaderWriter/CompositeTypes/Function.hpp"
#include "ShaderWriter/CompositeTypes/PushConstantBuffer.hpp"
#include "ShaderWriter/CompositeTypes/StorageBuffer.hpp"
#include "ShaderWriter/CompositeTypes/Struct.hpp"
#include "ShaderWriter/CompositeTypes/UniformBuffer.hpp"
#include "ShaderWriter/CompositeTypes/StorageBuffer.hpp"
#include "ShaderWriter/Helpers.hpp"

#include <ShaderAST/Shader.hpp>
#include <ShaderAST/ShaderBuilder.hpp>
#include <ShaderAST/Stmt/StmtIf.hpp>
#include <ShaderAST/Stmt/StmtSwitch.hpp>

#include <functional>

#pragma GCC diagnostic ignored "-Wshadow"

#ifdef None
#	undef None
#endif

namespace sdw
{
	/**
	*\brief
	*	Helpers creating UInt32 values from ast::RayFlag values.
	*/
	struct RayFlags
	{
		/**
		*\name
		*	Ray flags values (one function per ast::RayFlag value).
		*/
		/**@{*/
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eNone.
		*\return
		*	The value of ast::RayFlag::eNone.
		*/
		static UInt32 None()
		{
			return UInt32{ uint32_t( ast::RayFlag::eNone ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eOpaque.
		*\return
		*	The value of ast::RayFlag::eOpaque.
		*/
		static UInt32 Opaque()
		{
			return UInt32{ uint32_t( ast::RayFlag::eOpaque ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eNoOpaque.
		*\return
		*	The value of ast::RayFlag::eNoOpaque.
		*/
		static UInt32 NoOpaque()
		{
			return UInt32{ uint32_t( ast::RayFlag::eNoOpaque ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eTerminateOnFirstHit.
		*\return
		*	The value of ast::RayFlag::eTerminateOnFirstHit.
		*/
		static UInt32 TerminateOnFirstHit()
		{
			return UInt32{ uint32_t( ast::RayFlag::eTerminateOnFirstHit ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eSkipClosestHitShader.
		*\return
		*	The value of ast::RayFlag::eSkipClosestHitShader.
		*/
		static UInt32 SkipClosestHitShader()
		{
			return UInt32{ uint32_t( ast::RayFlag::eSkipClosestHitShader ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eCullBackFacingTriangles.
		*\return
		*	The value of ast::RayFlag::eCullBackFacingTriangles.
		*/
		static UInt32 CullBackFacingTriangles()
		{
			return UInt32{ uint32_t( ast::RayFlag::eCullBackFacingTriangles ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eCullFrontFacingTriangles.
		*\return
		*	The value of ast::RayFlag::eCullFrontFacingTriangles.
		*/
		static UInt32 CullFrontFacingTriangles()
		{
			return UInt32{ uint32_t( ast::RayFlag::eCullFrontFacingTriangles ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eCullOpaque.
		*\return
		*	The value of ast::RayFlag::eCullOpaque.
		*/
		static UInt32 CullOpaque()
		{
			return UInt32{ uint32_t( ast::RayFlag::eCullOpaque ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayFlag::eCullNoOpaque.
		*\return
		*	The value of ast::RayFlag::eCullNoOpaque.
		*/
		static UInt32 CullNoOpaque()
		{
			return UInt32{ uint32_t( ast::RayFlag::eCullNoOpaque ) };
		}
		/**@}*/
	};

	/**
	*\brief
	*	Helpers creating UInt32 values from ast::RayHitKind values.
	*/
	struct RayHitKinds
	{
		/**
		*\name
		*	Ray hit kinds values (one function per ast::RayHitKind value).
		*/
		/**@{*/
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayHitKind::eFrontFacingTriangle.
		*\return
		*	The value of ast::RayHitKind::eFrontFacingTriangle.
		*/
		static UInt32 FrontFacingTriangle()
		{
			return UInt32{ uint32_t( ast::RayHitKind::eFrontFacingTriangle ) };
		}
		/**
		*\brief
		*	Creates the UInt32 value of ast::RayHitKind::eBackFacingTriangle.
		*\return
		*	The value of ast::RayHitKind::eBackFacingTriangle.
		*/
		static UInt32 BackFacingTriangle()
		{
			return UInt32{ uint32_t( ast::RayHitKind::eBackFacingTriangle ) };
		}
		/**@}*/
	};

	/**
	*\brief
	*	Base class of all shader writers.
	*	Provides the API used to write a shader: variables, constants, resources, functions and control statements declaration.
	*\remarks
	*	Only one ShaderWriter can be instantiated at once (the constructors throw ast::Exception otherwise).
	*/
	class ShaderWriter
	{
	protected:
		/**
		*\brief
		*	Constructor, creating and owning its own ShaderBuilder.
		*\param[in] type
		*	The shader stage.
		*\param[in] allocator
		*	The allocator used by the builder.
		*/
		SDW_API explicit ShaderWriter( ast::ShaderStage type
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor, using an external ShaderBuilder.
		*\param[in] builder
		*	The shader builder.
		*/
		SDW_API explicit ShaderWriter( ShaderBuilder & builder );
		/**
		*\brief
		*	Destructor.
		*/
		SDW_API ~ShaderWriter()noexcept;

	public:
#pragma region Type registration
		/**
		*\name
		*	Type registration.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a structure type and adds its declaration to the global statements.
		*\tparam TypeT
		*	The structure type (must provide a static makeType).
		*\param[in] params
		*	The parameters forwarded to TypeT::makeType.
		*\return
		*	The structure type.
		*/
		template< typename TypeT, typename ... ParamsT >
		type::StructPtr declType( ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Variables registration
		/**
		*\name
		*	Variables registration.
		*/
		/**@{*/
		/**
		*\brief
		*	Tells if a global variable with the given name exists.
		*\param[in] name
		*	The variable name.
		*\return
		*	true if found.
		*/
		SDW_API bool hasGlobalVariable( std::string_view name )const;
		/**
		*\brief
		*	Tells if a variable with the given name exists.
		*\param[in] name
		*	The variable name.
		*\param[in] isLocale
		*	true to search in the current scope, false to search the global scope.
		*\return
		*	true if found.
		*/
		SDW_API bool hasVariable( std::string_view name
			, bool isLocale )const;
		/**
		*\brief
		*	Retrieves a variable.
		*\param[in] name
		*	The variable name.
		*\param[in] isLocale
		*	true to search in the current scope, false to search the global scope.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr getVariable( std::string_view name
			, bool isLocale )const;
		/**
		*\brief
		*	Registers a variable name.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] flags
		*	The variable flags (ast::var::Flag combination).
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerName( std::string name
			, type::TypePtr type
			, uint64_t flags );
		/**
		*\brief
		*	Registers a local variable.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerLocale( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a loop variable.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerLoopVar( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an input function parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerInParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an output function parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerOutParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an input/output function parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerInOutParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Adds a statement to the current block.
		*\param[in] stmt
		*	The statement.
		*/
		SDW_API void addStmt( stmt::StmtPtr stmt );
		/**
		*\brief
		*	Adds a statement to the global scope.
		*\param[in] stmt
		*	The statement.
		*/
		SDW_API void addGlobalStmt( stmt::StmtPtr stmt );
		/**
		*\brief
		*	Registers a storage buffer's information in the builder.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDW_API void registerSsbo( std::string name
			, SsboInfo const & info );
		/**
		*\brief
		*	Registers a uniform buffer's information in the builder.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDW_API void registerUbo( std::string name
			, UboInfo const & info );
		/**@}*/
#pragma endregion
#pragma region Functions
		/**
		*\name
		*	Functions
		*/
		/**@{*/
		/**
		*\brief
		*	Implements a function, without flags.
		*\tparam ReturnT
		*	The function return type.
		*\param[in] name
		*	The function name.
		*\param[in] function
		*	The function writing the body, receiving the parameters.
		*\param[in] params
		*	The function parameters.
		*\return
		*	The function object, used to call it.
		*/
		template< typename ReturnT, typename ... ParamsT >
		Function< ReturnT, ParamsT... > implementFunction( std::string name
			, std::function< void( ParamTranslaterT< ParamsT >... ) > const & function
			, ParamsT && ... params );
		/**
		*\brief
		*	Implements a function, with a single flag.
		*\tparam ReturnT
		*	The function return type.
		*\param[in] name
		*	The function name.
		*\param[in] flag
		*	The function flag.
		*\param[in] function
		*	The function writing the body, receiving the parameters.
		*\param[in] params
		*	The function parameters.
		*\return
		*	The function object, used to call it.
		*/
		template< typename ReturnT, typename ... ParamsT >
		Function< ReturnT, ParamsT... > implementFunction( std::string name
			, ast::stmt::FunctionFlag flag
			, std::function< void( ParamTranslaterT< ParamsT >... ) > const & function
			, ParamsT && ... params );
		/**
		*\brief
		*	Implements a function.
		*\remarks
		*	If a function with the same name and flags is already registered, it is reused and its body is not written again.
		*	Throws ast::Exception if a non function variable with this name already exists.
		*\tparam ReturnT
		*	The function return type.
		*\param[in] name
		*	The function name.
		*\param[in] flags
		*	The function flags (ast::stmt::FunctionFlag combination).
		*\param[in] function
		*	The function writing the body, receiving the parameters.
		*\param[in] params
		*	The function parameters.
		*\return
		*	The function object, used to call it.
		*/
		template< typename ReturnT, typename ... ParamsT >
		Function< ReturnT, ParamsT... > implementFunction( std::string name
			, uint32_t flags
			, std::function< void( ParamTranslaterT< ParamsT >... ) > const & function
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Cast
		/**
		*\name
		*	Cast.
		*/
		/**@{*/
		/**
		*\brief
		*	Casts an int32_t value to DestT.
		*\tparam DestT
		*	The destination type.
		*\param[in] from
		*	The source value.
		*\return
		*	The converted value.
		*/
		template< typename DestT >
		DestT cast( int32_t from );
		/**
		*\brief
		*	Casts an uint32_t value to DestT.
		*\tparam DestT
		*	The destination type.
		*\param[in] from
		*	The source value.
		*\return
		*	The converted value.
		*/
		template< typename DestT >
		DestT cast( uint32_t from );
		/**
		*\brief
		*	Casts a float value to DestT.
		*\tparam DestT
		*	The destination type.
		*\param[in] from
		*	The source value.
		*\return
		*	The converted value.
		*/
		template< typename DestT >
		DestT cast( float from );
		/**
		*\brief
		*	Casts a double value to DestT.
		*\tparam DestT
		*	The destination type.
		*\param[in] from
		*	The source value.
		*\return
		*	The converted value.
		*/
		template< typename DestT >
		DestT cast( double from );
		/**
		*\brief
		*	Casts a value to DestT.
		*\remarks
		*	Both types must have the same components count; a cast expression is only written if the types differ.
		*\tparam DestT
		*	The destination type.
		*\tparam SourceT
		*	The source type.
		*\param[in] from
		*	The source value.
		*\return
		*	The converted value.
		*/
		template< typename DestT, typename SourceT >
		DestT cast( SourceT const & from );
		/**@}*/
#pragma endregion
#pragma region Control statements
		/**
		*\name
		*	Control statements.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes a demote to helper invocation statement (fragment shaders only).
		*/
		SDW_API void demote();
		/**
		*\brief
		*	Writes a terminate invocation statement (fragment shaders only).
		*/
		SDW_API void terminate();
		/**
		*\brief
		*	Writes a return statement without value.
		*/
		SDW_API void returnStmt();
		/**
		*\brief
		*	Writes a return statement with a value.
		*\tparam RetType
		*	The returned value type.
		*\param[in] value
		*	The returned value.
		*/
		template< typename RetType >
		void returnStmt( RetType const & value );
		/**
		*\brief
		*	Opens a new compound statement scope.
		*/
		SDW_API void pushScope();
		/**
		*\brief
		*	Closes the current scope.
		*/
		SDW_API void popScope();
		/**
		*\brief
		*	Tells the builder to save the next expression, instead of writing it (see loadExpr).
		*/
		SDW_API void saveNextExpr();
		/**
		*\brief
		*	Loads the expression saved through saveNextExpr.
		*\param[in] value
		*	The value whose expression is loaded.
		*\return
		*	The loaded expression.
		*/
		SDW_API ast::expr::ExprPtr loadExpr( Value const & value );
		/**
		*\brief
		*	Creates a ternary expression.
		*\tparam ExprType
		*	The resulting value type.
		*\param[in] condition
		*	The condition.
		*\param[in] left
		*	The expression selected when the condition is true.
		*\param[in] right
		*	The expression selected when the condition is false.
		*\return
		*	The resulting value, of left's type.
		*/
		template< typename ExprType >
		ExprType ternary( expr::ExprPtr condition
			, expr::ExprPtr left
			, expr::ExprPtr right );
		/**
		*\brief
		*	Creates a ternary expression.
		*\tparam ExprType
		*	The resulting value type.
		*\param[in] condition
		*	The condition.
		*\param[in] left
		*	The value selected when the condition is true.
		*\param[in] right
		*	The value selected when the condition is false.
		*\return
		*	The resulting value, enabled if all operands are.
		*/
		template< typename ExprType >
		ExprType ternary( Boolean condition
			, ExprType left
			, ExprType right );
		/**
		*\brief
		*	Creates a ternary expression.
		*\tparam ExprType
		*	The resulting value type.
		*\param[in] condition
		*	The condition.
		*\param[in] left
		*	The value selected when the condition is true.
		*\param[in] right
		*	The value selected when the condition is false.
		*\return
		*	The resulting value, enabled if all operands are.
		*/
		template< typename ExprType >
		ExprType ternary( Boolean condition
			, ReturnWrapperT< ExprType > left
			, ExprType right );
		/**
		*\brief
		*	Creates a ternary expression.
		*\tparam ExprType
		*	The resulting value type.
		*\param[in] condition
		*	The condition.
		*\param[in] left
		*	The value selected when the condition is true.
		*\param[in] right
		*	The value selected when the condition is false.
		*\return
		*	The resulting value, enabled if all operands are.
		*/
		template< typename ExprType >
		ExprType ternary( Boolean condition
			, ExprType left
			, ReturnWrapperT< ExprType > right );
		/**
		*\brief
		*	Writes a for loop statement, using a loop variable.
		*\remarks
		*	Used by the sdwFOR macro.
		*\param[in] loopVar
		*	The loop variable.
		*\param[in] init
		*	The loop variable initial value.
		*\param[in] condition
		*	The loop condition.
		*\param[in] increment
		*	The increment expression.
		*\param[in] function
		*	The function writing the loop body.
		*/
		template< typename InitT, typename CondT, typename IncrT >
		void forStmt( InitT & loopVar
			, InitT const & init
			, CondT const & condition
			, IncrT const & increment
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a for loop statement.
		*\param[in] init
		*	The initialisation expression.
		*\param[in] condition
		*	The loop condition.
		*\param[in] increment
		*	The increment expression.
		*\param[in] function
		*	The function writing the loop body.
		*/
		SDW_API void forStmt( expr::ExprPtr init
			, expr::ExprPtr condition
			, expr::ExprPtr increment
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a do...while loop statement.
		*\param[in] condition
		*	The loop condition.
		*\param[in] function
		*	The function writing the loop body.
		*/
		SDW_API void doWhileStmt( expr::ExprPtr condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a do...while loop statement.
		*\param[in] condition
		*	The loop condition.
		*\param[in] function
		*	The function writing the loop body.
		*/
		SDW_API void doWhileStmt( sdw::Boolean const condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a while loop statement.
		*\param[in] condition
		*	The loop condition.
		*\param[in] function
		*	The function writing the loop body.
		*/
		SDW_API void whileStmt( expr::ExprPtr condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a while loop statement.
		*\param[in] condition
		*	The loop condition.
		*\param[in] function
		*	The function writing the loop body.
		*/
		SDW_API void whileStmt( sdw::Boolean const condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes an if statement.
		*\param[in] condition
		*	The condition.
		*\param[in] function
		*	The function writing the block.
		*\return
		*	A reference to this writer, to chain elseIfStmt, elseStmt or endIf.
		*/
		SDW_API ShaderWriter & ifStmt( sdw::Boolean const condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes an if statement.
		*\param[in] condition
		*	The condition.
		*\param[in] function
		*	The function writing the block.
		*\return
		*	A reference to this writer, to chain elseIfStmt, elseStmt or endIf.
		*/
		SDW_API ShaderWriter & ifStmt( expr::ExprPtr condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes an else if statement.
		*\param[in] condition
		*	The condition.
		*\param[in] function
		*	The function writing the block.
		*\return
		*	A reference to this writer, to chain elseIfStmt, elseStmt or endIf.
		*/
		SDW_API ShaderWriter & elseIfStmt( sdw::Boolean const condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes an else if statement, following an if statement.
		*\param[in] condition
		*	The condition.
		*\param[in] function
		*	The function writing the block.
		*\return
		*	A reference to this writer, to chain elseIfStmt, elseStmt or endIf.
		*/
		SDW_API ShaderWriter & elseIfStmt( expr::ExprPtr condition
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes an else statement, following an if or else if statement.
		*\param[in] function
		*	The function writing the block.
		*\return
		*	A reference to this writer, to chain endIf.
		*/
		SDW_API ShaderWriter & elseStmt( std::function< void() > const & function );
		/**
		*\brief
		*	Ends an if statement.
		*/
		SDW_API void endIf();
		/**
		*\brief
		*	Writes a switch statement.
		*\param[in] value
		*	The tested value.
		*\param[in] function
		*	The function writing the cases.
		*\return
		*	A reference to this writer, to chain endSwitch.
		*/
		SDW_API ShaderWriter & switchStmt( expr::ExprPtr value
			, std::function< void() > const & function );
		/**
		*\brief
		*	Ends a switch statement.
		*/
		SDW_API void endSwitch();
		/**
		*\brief
		*	Writes a case statement, in a switch statement.
		*\param[in] literal
		*	The case value.
		*\param[in] function
		*	The function writing the case block.
		*/
		SDW_API void caseStmt( expr::LiteralPtr literal
			, std::function< void() > const & function );
		/**
		*\brief
		*	Writes a default case statement, in a switch statement.
		*\param[in] function
		*	The function writing the case block.
		*/
		SDW_API void defaultStmt( std::function< void() > const & function );
		/**
		*\brief
		*	Writes a break statement, ending a switch case.
		*/
		SDW_API void caseBreakStmt();
		/**
		*\brief
		*	Writes a break statement, ending a loop.
		*/
		SDW_API void loopBreakStmt();
		/**
		*\brief
		*	Writes a continue statement.
		*/
		SDW_API void loopContinueStmt();
		/**@}*/
#pragma endregion
#pragma region Constant declaration
		/**
		*\name
		*	Shader invocation and memory control.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes a control barrier.
		*\param[in] executionScope
		*	The execution scope.
		*\param[in] memoryScope
		*	The memory scope.
		*\param[in] semantics
		*	The memory semantics.
		*/
		SDW_API void controlBarrier( type::Scope executionScope
			, type::Scope memoryScope
			, type::MemorySemantics semantics );
		/**
		*\brief
		*	Writes a memory barrier.
		*\param[in] memoryScope
		*	The memory scope.
		*\param[in] semantics
		*	The memory semantics.
		*/
		SDW_API void memoryBarrier( type::Scope memoryScope
			, type::MemorySemantics semantics );

		/**
		*\brief
		*	Writes a memory barrier (see sdw::memoryBarrier).
		*/
		SDW_API void memoryBarrier();
		/**
		*\brief
		*	Writes a buffer memory barrier (see sdw::memoryBarrierBuffer).
		*/
		SDW_API void memoryBarrierBuffer();
		/**
		*\brief
		*	Writes a shared memory barrier (see sdw::memoryBarrierShared).
		*/
		SDW_API void memoryBarrierShared();
		/**
		*\brief
		*	Writes an image memory barrier (see sdw::memoryBarrierImage).
		*/
		SDW_API void memoryBarrierImage();
		/**
		*\brief
		*	Writes a group memory barrier (see sdw::groupMemoryBarrier).
		*/
		SDW_API void groupMemoryBarrier();

		/**
		*\brief
		*	Writes a subgroup barrier (see sdw::subgroupBarrier).
		*/
		SDW_API void subgroupBarrier();
		/**
		*\brief
		*	Writes a subgroup memory barrier (see sdw::subgroupMemoryBarrier).
		*/
		SDW_API void subgroupMemoryBarrier();
		/**
		*\brief
		*	Writes a subgroup buffer memory barrier (see sdw::subgroupMemoryBarrierBuffer).
		*/
		SDW_API void subgroupMemoryBarrierBuffer();
		/**
		*\brief
		*	Writes a subgroup shared memory barrier (see sdw::subgroupMemoryBarrierShared).
		*/
		SDW_API void subgroupMemoryBarrierShared();
		/**
		*\brief
		*	Writes a subgroup image memory barrier (see sdw::subgroupMemoryBarrierImage).
		*/
		SDW_API void subgroupMemoryBarrierImage();

		/**@}*/
#pragma endregion
#pragma region Constant declaration
		/**
		*\name
		*	Constant declaration (\#define name value).
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a static constant initialised with rhs.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The constant value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The constant.
		*/
		template< typename T >
		T declConstant( std::string name
			, T const & rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a static constant array initialised with rhs.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The constant values.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The constant array.
		*/
		template< typename T >
		Array< T > declConstantArray( std::string name
			, std::vector< T > const & rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a static constant initialised with rhs.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The constant value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The constant.
		*/
		template< typename T >
		T declConstant( std::string name
			, ReturnWrapperT< T > const & rhs
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Specialisation constant declaration
		/**
		*\name
		*	Specialisation constant declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a specialisation constant of type Boolean.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Boolean declSpecConstant( std::string name
			, uint32_t location
			, bool rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Int8.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Int8 declSpecConstant( std::string name
			, uint32_t location
			, int8_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Int16.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Int16 declSpecConstant( std::string name
			, uint32_t location
			, int16_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Int32.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Int32 declSpecConstant( std::string name
			, uint32_t location
			, int32_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Int64.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Int64 declSpecConstant( std::string name
			, uint32_t location
			, int64_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type UInt8.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API UInt8 declSpecConstant( std::string name
			, uint32_t location
			, uint8_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type UInt16.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API UInt16 declSpecConstant( std::string name
			, uint32_t location
			, uint16_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type UInt32.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API UInt32 declSpecConstant( std::string name
			, uint32_t location
			, uint32_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type UInt64.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API UInt64 declSpecConstant( std::string name
			, uint32_t location
			, uint64_t rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Float.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Float declSpecConstant( std::string name
			, uint32_t location
			, float rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a specialisation constant of type Double.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] rhs
		*	The default value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The specialisation constant.
		*/
		SDW_API Double declSpecConstant( std::string name
			, uint32_t location
			, double rhs
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Sampler declaration
		/**
		*\name
		*	Sampler declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a non comparison sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non comparison sampler.
		*/
		template< typename BindingT, typename SetT >
		SamplerT< false > declSampler( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler.
		*/
		template< bool ComparisonT, typename BindingT, typename SetT >
		SamplerT< ComparisonT > declSampler( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler.
		*/
		template< typename T, typename BindingT, typename SetT >
		T declSampler( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a non comparison sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non comparison sampler array.
		*/
		template< typename BindingT, typename SetT >
		Array< SamplerT< false > > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< bool ComparisonT, typename BindingT, typename SetT >
		Array< SamplerT< ComparisonT > > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a non comparison sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non comparison sampler array.
		*/
		template< typename BindingT, typename SetT >
		Array< SamplerT< false > > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< bool ComparisonT, typename BindingT, typename SetT >
		Array< SamplerT< ComparisonT > > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declSamplerArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler.
		*/
		template< bool ComparisonT = false >
		SamplerT< ComparisonT > declSampler( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler.
		*/
		template< typename T >
		T declSampler( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< bool ComparisonT = false >
		Array< SamplerT< ComparisonT > > declSamplerArray( std::string name
				, LocationHelper location
				, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< typename T >
		Array< T > declSamplerArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam ComparisonT
		*	Tells if the sampler is a comparison sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< bool ComparisonT = false >
		Array< SamplerT< ComparisonT > > declSamplerArray( std::string name
				, LocationHelper location
				, uint32_t dimension
				, bool enabled = true );
		/**
		*\brief
		*	Declares a sampler array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampler array.
		*/
		template< typename T >
		Array< T > declSamplerArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Sampled Image declaration
		/**
		*\name
		*	Combined Sampler and Image declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a sampled image uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		SampledImageT< FormatT, DimT, ArrayedT, MsT > declSampledImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image.
		*/
		template< typename T, typename BindingT, typename SetT >
		T declSampledImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< SampledImageT< FormatT, DimT, ArrayedT, MsT > > declSampledImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declSampledImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< SampledImageT< FormatT, DimT, ArrayedT, MsT > > declSampledImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declSampledImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		SampledImageT< FormatT, DimT, ArrayedT, MsT > declSampledImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image.
		*/
		template< typename T >
		T declSampledImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		Array< SampledImageT< FormatT, DimT, ArrayedT, MsT > > declSampledImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< typename T >
		Array< T > declSampledImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		Array< SampledImageT< FormatT, DimT, ArrayedT, MsT > > declSampledImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a sampled image array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The sampled image array.
		*/
		template< typename T >
		Array< T > declSampledImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Combined Sampler and Image declaration
		/**
		*\name
		*	Combined Sampler and Image declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a non depth combined image/sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non depth combined image/sampler.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		CombinedImageT< FormatT, DimT, ArrayedT, MsT, false > declCombinedImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT
			, typename BindingT, typename SetT >
		CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > declCombinedImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler.
		*/
		template< typename T, typename BindingT, typename SetT >
		T declCombinedImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a non depth combined image/sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non depth combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, false > > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT
			, typename BindingT, typename SetT >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a non depth combined image/sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The non depth combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, false > > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT
			, typename BindingT, typename SetT >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declCombinedImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT = false >
		CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > declCombinedImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler.
		*/
		template< typename T >
		T declCombinedImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT = false >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > > declCombinedImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< typename T >
		Array< T > declCombinedImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam DepthT
		*	Tells if the image is a depth image.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT = false >
		Array< CombinedImageT< FormatT, DimT, ArrayedT, MsT, DepthT > > declCombinedImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a combined image/sampler array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The combined image/sampler array.
		*/
		template< typename T >
		Array< T > declCombinedImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Storage Image declaration
		/**
		*\name
		*	Storage Image declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a storage image uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > declStorageImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image.
		*/
		template< typename T, typename BindingT, typename SetT >
		T declStorageImg( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > > declStorageImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declStorageImgArray( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename BindingT, typename SetT >
		Array< StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > > declStorageImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< typename T, typename BindingT, typename SetT >
		Array< T > declStorageImgArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > declStorageImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image.
		*/
		template< typename T >
		T declStorageImg( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		Array< StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > > declStorageImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform, of type T.
		*\remarks
		*	The array is runtime sized (unknown size).
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< typename T >
		Array< T > declStorageImgArray( std::string name
			, LocationHelper location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT >
		Array< StorageImageT< FormatT, AccessT, DimT, ArrayedT, MsT > > declStorageImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage image array uniform, of type T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage image array.
		*/
		template< typename T >
		Array< T > declStorageImgArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Shared variables declaration
		/**
		*\name
		*	Shared variables declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a workgroup shared variable.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The shared variable.
		*/
		template< typename T, typename ... ParamsT >
		T declSharedVariable( std::string name
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a workgroup shared array.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The shared array.
		*/
		template< typename T, typename ... ParamsT >
		Array< T > declSharedVariable( std::string name
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Ray tracing variables declaration
		/**
		*\name
		*	Ray tracing variables declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a ray payload variable.
		*\remarks
		*	If the type is a structure, its declaration is added to the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		RayPayloadT< T > declRayPayload( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares an incoming ray payload variable.
		*\remarks
		*	If the type is a structure, its declaration is added to the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		RayPayloadInT< T > declIncomingRayPayload( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a callable data variable.
		*\remarks
		*	If the type is a structure, its declaration is added to the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		CallableDataT< T > declCallableData( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares an incoming callable data variable.
		*\remarks
		*	If the type is a structure, its declaration is added to the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		CallableDataInT< T > declIncomingCallableData( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a hit attribute variable.
		*\remarks
		*	If the type is a structure, its declaration is added to the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		HitAttributeT< T > declHitAttribute( std::string name
			, bool enabled = true );
		/**
		*\brief
		*	Declares an acceleration structure uniform.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The acceleration structure.
		*/
		template< typename BindingT, typename SetT >
		AccelerationStructure declAccelerationStructure( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local ray query variable.
		*\param[in] name
		*	The variable name.
		*\param[in] baseFlag
		*	The base ray flags (combination of ast::type::RayFlag).
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The ray query.
		*/
		SDW_INL_API RayQuery declRayQuery( std::string name
			, ast::type::RayFlag baseFlag
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local ray query variable.
		*\param[in] name
		*	The variable name.
		*\param[in] baseFlags
		*	The base ray flags (combination of ast::type::RayFlag).
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The ray query.
		*/
		SDW_INL_API RayQuery declRayQuery( std::string name
			, uint32_t baseFlags // combination of ast::type::RayFlag
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Uniform buffer declaration
		/**
		*\name
		*	Uniform buffer declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a uniform buffer, its members being declared through the returned object.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The uniform buffer.
		*/
		template< typename BindingT, typename SetT >
		UniformBuffer declUniformBuffer( std::string name
			, BindingT binding
			, SetT set
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eStd140
			, bool enabled = true );
		/**
		*\brief
		*	Declares a uniform buffer of type T.
		*\remarks
		*	The buffer type is created by T::makeType, named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The uniform buffer.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		T declUniformBuffer( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a uniform buffer, its members being declared through the returned object.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The uniform buffer.
		*/
		SDW_INL_API UniformBuffer declUniformBuffer( std::string name
			, LocationHelper location
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eStd140
			, bool enabled = true );
		/**
		*\brief
		*	Declares a uniform buffer of type T.
		*\remarks
		*	The buffer type is created by T::makeType, named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The uniform buffer.
		*/
		template< typename T, typename ... ParamsT >
		T declUniformBuffer( std::string name
			, LocationHelper location
			, bool enabled = true
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Shader storage buffer declaration
		/**
		*\name
		*	Shader storage buffer declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a storage buffer, its members being declared through the returned object.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		template< typename BindingT, typename SetT >
		StorageBuffer declStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eStd430
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer, its members being declared through the returned object.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		SDW_INL_API StorageBuffer declStorageBuffer( std::string name
			, LocationHelper location
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eStd430
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer of type T.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		T declStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a storage buffer of type T.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename ... ParamsT >
		T declStorageBuffer( std::string name
			, LocationHelper location
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers of type T.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		Array< T > declStorageBufferArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers of type T.
		*\remarks
		*	The buffer type is named name + "Type".
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename ... ParamsT >
		Array< T > declStorageBufferArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of dataType.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dataType
		*	The array element type.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		template< typename BindingT, typename SetT >
		ArrayStorageBuffer declArrayStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, Struct const & dataType
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of dataType.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dataType
		*	The array element type.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		SDW_INL_API ArrayStorageBuffer declArrayStorageBuffer( std::string name
			, LocationHelper location
			, Struct const & dataType
			, bool enabled = true );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of dataType.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dataType
		*	The array element type.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer array.
		*/
		template< typename BindingT, typename SetT >
		Array< ArrayStorageBuffer > declArrayStorageBufferArray( std::string name
			, BindingT binding
			, SetT set
			, Struct const & dataType
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of dataType.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dataType
		*	The array element type.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer array.
		*/
		SDW_INL_API Array< ArrayStorageBuffer > declArrayStorageBufferArray( std::string name
			, LocationHelper location
			, Struct const & dataType
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of dataType.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dataType
		*	The array element type.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		template< typename BindingT, typename SetT >
		ArrayStorageBuffer declArrayStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, Struct const & dataType
			, ast::type::MemoryLayout layout
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of dataType.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dataType
		*	The array element type.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer.
		*/
		SDW_INL_API ArrayStorageBuffer declArrayStorageBuffer( std::string name
			, LocationHelper location
			, Struct const & dataType
			, ast::type::MemoryLayout layout
			, bool enabled = true );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of dataType.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dataType
		*	The array element type.
		*\param[in] dimension
		*	The array size.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer array.
		*/
		template< typename BindingT, typename SetT >
		Array< ArrayStorageBuffer > declArrayStorageBufferArray( std::string name
			, BindingT binding
			, SetT set
			, Struct const & dataType
			, uint32_t dimension
			, ast::type::MemoryLayout layout
			, bool enabled = true );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of dataType.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dataType
		*	The array element type.
		*\param[in] dimension
		*	The array size.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The storage buffer array.
		*/
		SDW_INL_API Array< ArrayStorageBuffer > declArrayStorageBufferArray( std::string name
			, LocationHelper location
			, Struct const & dataType
			, uint32_t dimension
			, ast::type::MemoryLayout layout
			, bool enabled = true );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of T.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		ArrayStorageBufferT< T > declArrayStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of T.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename ... ParamsT >
		ArrayStorageBufferT< T > declArrayStorageBuffer( std::string name
			, LocationHelper location
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of T.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		Array< ArrayStorageBufferT< T > > declArrayStorageBufferArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of T.
		*\remarks
		*	The buffer uses std430 memory layout.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename ... ParamsT >
		Array< ArrayStorageBufferT< T > > declArrayStorageBufferArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		ArrayStorageBufferT< T > declArrayStorageBuffer( std::string name
			, BindingT binding
			, SetT set
			, ast::type::MemoryLayout layout
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a storage buffer holding a runtime sized array of T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer.
		*/
		template< typename T, typename ... ParamsT >
		ArrayStorageBufferT< T > declArrayStorageBuffer( std::string name
			, LocationHelper location
			, ast::type::MemoryLayout layout
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] dimension
		*	The array size.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename BindingT, typename SetT, typename ... ParamsT >
		Array< ArrayStorageBufferT< T > > declArrayStorageBufferArray( std::string name
			, BindingT binding
			, SetT set
			, uint32_t dimension
			, ast::type::MemoryLayout layout
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array of storage buffers, each one holding a runtime sized array of T.
		*\remarks
		*	If a global variable with this name already exists, it is returned instead.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The descriptor binding and set.
		*\param[in] dimension
		*	The array size.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The storage buffer array.
		*/
		template< typename T, typename ... ParamsT >
		Array< ArrayStorageBufferT< T > > declArrayStorageBufferArray( std::string name
			, LocationHelper location
			, uint32_t dimension
			, ast::type::MemoryLayout layout
			, bool enabled = true
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Buffer reference declaration
		/**
		*\name
		*	Buffer reference declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a buffer reference.
		*\tparam BufferT
		*	The buffer type.
		*\param[in] name
		*	The variable name.
		*\param[in] layout
		*	The memory layout.
		*\param[in] storage
		*	The storage class.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to BufferReferenceT< BufferT >'s constructor.
		*\return
		*	The buffer reference helper.
		*/
		template< typename BufferT, typename ... ParamsT >
		BufferReferenceT< BufferT > declBufferReference( std::string name
			, ast::type::MemoryLayout layout
			, ast::type::Storage storage
			, bool enabled = true
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Push constants buffer declaration
		/**
		*\name
		*	Push constants buffer declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a push constants buffer.
		*\remarks
		*	T is constructed from the writer, name, layout, enabled and params.
		*\tparam T
		*	The push constants buffer type.
		*\param[in] name
		*	The variable name.
		*\param[in] layout
		*	The memory layout.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	Additional parameters forwarded to T's constructor.
		*\return
		*	The push constants buffer.
		*/
		template< typename T = PushConstantBuffer, typename ... ParamsT >
		T declPushConstantsBuffer( std::string name
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eC
			, bool enabled = true
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Struct declaration
		/**
		*\name
		*	Struct declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a structure type.
		*\remarks
		*	T is constructed from the writer, name, layout and params.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] layout
		*	The memory layout.
		*\param[in] params
		*	Additional parameters forwarded to T's constructor.
		*\return
		*	The structure.
		*/
		template< typename T = Struct, typename ... ParamsT >
		T declStruct( std::string name
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eC
			, ParamsT && ... params );
		/**@}*/
#pragma endregion
#pragma region Locale declaration
		/**
		*\name
		*	Locale variable declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a local variable of the given structure type.
		*\tparam InstanceT
		*	The instance type.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The structure type.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The instance, created by type.getInstance< InstanceT >.
		*/
		template< typename InstanceT >
		InstanceT declLocale( std::string name
			, Struct const & type
			, bool enabled = true );
		/**
		*\brief
		*	Declares an uninitialised local variable.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local variable initialised with rhs.
		*\remarks
		*	The declaration is enabled if rhs is enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, T const & rhs );
		/**
		*\brief
		*	Declares a local variable initialised with rhs.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, T const & rhs
			, bool enabled );
		/**
		*\brief
		*	Declares an uninitialised local variable, its type being created from params.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The variable.
		*/
		template< typename T, typename ... ParamsT >
		T declLocale( std::string name
			, bool enabled
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a local variable with a default value.
		*\remarks
		*	If enabled is true, the variable is declared uninitialised; otherwise it is initialised with defaultValue.
		*\remarks
		*	The returned variable is always enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, bool enabled
			, T const & defaultValue );
		/**
		*\brief
		*	Declares an uninitialised local array.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declLocaleArray( std::string name
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local array initialised with rhs.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] rhs
		*	The initial values.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if any of rhs is disabled.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declLocaleArray( std::string name
			, uint32_t dimension
			, std::vector< T > const & rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local array initialised with rhs.
		*\remarks
		*	The declaration is enabled if rhs is enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declLocale( std::string name
			, Array< T > const & rhs );
		/**
		*\brief
		*	Declares a local array initialised with rhs.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declLocale( std::string name
			, Array< T > const & rhs
			, bool enabled );
		/**
		*\brief
		*	Declares a local array with a default value.
		*\remarks
		*	If enabled is true, the array is declared uninitialised; otherwise it is initialised with defaultValue.
		*\remarks
		*	The returned array is always enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declLocaleArray( std::string name
			, uint32_t dimension
			, bool enabled
			, std::vector< T > const & defaultValue );
		/**
		*\brief
		*	Declares a local variable initialised with rhs.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, ReturnWrapperT< T > const & rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local variable initialised with rhs.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, DefaultedT< T > rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a local variable with a default value.
		*\remarks
		*	Forwards to the overload taking a T default value: if enabled is true, the variable is declared uninitialised; otherwise it is initialised with defaultValue.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declLocale( std::string name
			, bool enabled
			, ReturnWrapperT< T > const & defaultValue );
		/**
		*\brief
		*	Declares an uninitialised local variable of type DerivedT.
		*\tparam BaseT
		*	The returned base type.
		*\tparam DerivedT
		*	The actual variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable, as a BaseT pointer.
		*/
		template< typename BaseT, typename DerivedT >
		std::unique_ptr< BaseT > declDerivedLocale( std::string name
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Global variables declaration
		/**
		*\name
		*	Global variables declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a global variable of the given structure type.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam InstanceT
		*	The instance type.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The structure type.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The instance, created by type.getInstance< InstanceT >.
		*/
		template< typename InstanceT >
		InstanceT declGlobal( std::string name
			, Struct const & type
			, bool enabled = true );
		/**
		*\brief
		*	Declares an uninitialised global variable.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, bool enabled = true );
		/**
		*\brief
		*	Declares a global variable initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\remarks
		*	The declaration is enabled if rhs is enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, T const & rhs );
		/**
		*\brief
		*	Declares a global variable initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, T const & rhs
			, bool enabled );
		/**
		*\brief
		*	Declares an uninitialised global variable, its type being created from params.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The variable.
		*/
		template< typename T, typename ... ParamsT >
		T declGlobal( std::string name
			, bool enabled
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a global variable with a default value.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\remarks
		*	If enabled is true, the variable is declared uninitialised; otherwise it is initialised with defaultValue.
		*\remarks
		*	The returned variable is always enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, bool enabled
			, T const & defaultValue );
		/**
		*\brief
		*	Declares an uninitialised global array.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declGlobalArray( std::string name
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares an uninitialised global array, its type being created from params.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\param[in] params
		*	The parameters forwarded to the type creation.
		*\return
		*	The array.
		*/
		template< typename T, typename ... ParamsT >
		Array< T > declGlobalArray( std::string name
			, uint32_t dimension
			, bool enabled
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a global array initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] rhs
		*	The initial values.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if any of rhs is disabled.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declGlobalArray( std::string name
			, uint32_t dimension
			, std::vector< T > const & rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a global array initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\remarks
		*	The declaration is enabled if rhs is enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declGlobal( std::string name
			, Array< T > const & rhs );
		/**
		*\brief
		*	Declares a global array initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declGlobal( std::string name
			, Array< T > const & rhs
			, bool enabled );
		/**
		*\brief
		*	Declares a global array with a default value.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\remarks
		*	If enabled is true, the array is declared uninitialised; otherwise it is initialised with defaultValue.
		*\remarks
		*	The returned array is always enabled.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > declGlobalArray( std::string name
			, uint32_t dimension
			, bool enabled
			, std::vector< T > const & defaultValue );
		/**
		*\brief
		*	Declares a global variable initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, ReturnWrapperT< T > rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a global variable initialised with rhs.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] rhs
		*	The initial value.
		*\param[in] enabled
		*	Tells whether the declaration is enabled; it is also disabled if rhs is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, DefaultedT< T > rhs
			, bool enabled = true );
		/**
		*\brief
		*	Declares a global variable with a default value.
		*\remarks
		*	Global variables are declared with the static flag, in the global statements.
		*\remarks
		*	Forwards to the overload taking a T default value: if enabled is true, the variable is declared uninitialised; otherwise it is initialised with defaultValue.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Selects the declaration form (see remarks).
		*\param[in] defaultValue
		*	The default value.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declGlobal( std::string name
			, bool enabled
			, ReturnWrapperT< T > defaultValue );
		/**
		*\brief
		*	Declares an uninitialised global variable of type DerivedT.
		*\tparam BaseT
		*	The returned base type.
		*\tparam DerivedT
		*	The actual variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the declaration is enabled (if not, nothing is written to the shader).
		*\return
		*	The variable, as a BaseT pointer.
		*/
		template< typename BaseT, typename DerivedT >
		std::unique_ptr< BaseT > declDerivedGlobal( std::string name
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Already declared variable getters
		/**
		*\name
		*	Already declared variable getters.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves an already declared variable, searching the current scope first, then the global scope.
		*\remarks
		*	Throws ast::Exception if the variable type doesn't match the expected one.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the returned value is enabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T getVariable( std::string_view name
			, bool enabled = true );
		/**
		*\brief
		*	Retrieves an already declared array, searching the current scope first, then the global scope.
		*\remarks
		*	Throws ast::Exception if the variable type doesn't match the expected one.
		*\tparam T
		*	The declared value type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells whether the returned value is enabled.
		*\return
		*	The array.
		*/
		template< typename T >
		Array< T > getVariableArray( std::string_view name
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Getters
		/**
		*\name
		*	Getters.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the shader.
		*\return
		*	The shader.
		*/
		ast::Shader & getShader()const
		{
			return m_builder->getShader();
		}

		/**
		*\brief
		*	Retrieves the shader builder.
		*\return
		*	The builder.
		*/
		ast::ShaderBuilder & getBuilder()
		{
			return *m_builder;
		}

		/**
		*\brief
		*	Retrieves the shader builder.
		*\return
		*	The builder.
		*/
		ast::ShaderBuilder const & getBuilder()const
		{
			return *m_builder;
		}

		/**
		*\brief
		*	Retrieves the statements cache.
		*\return
		*	The cache.
		*/
		ast::stmt::StmtCache & getStmtCache()const
		{
			return m_builder->getStmtCache();
		}

		/**
		*\brief
		*	Retrieves the expressions cache.
		*\return
		*	The cache.
		*/
		ast::expr::ExprCache & getExprCache()const
		{
			return m_builder->getExprCache();
		}

		/**
		*\brief
		*	Retrieves the types cache.
		*\return
		*	The cache.
		*/
		ast::type::TypesCache & getTypesCache()const
		{
			return m_builder->getTypesCache();
		}
		/**@}*/
#pragma endregion

	protected:
		/**
		*\brief
		*	Registers a static constant.
		*\param[in] name
		*	The constant name.
		*\param[in] type
		*	The constant type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerStaticConstant( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a specialisation constant.
		*\param[in] name
		*	The constant name.
		*\param[in] location
		*	The specialisation constant ID.
		*\param[in] type
		*	The constant type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerSpecConstant( std::string name
			, uint32_t location
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an acceleration structure.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerAccelerationStructure( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a sampler.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerSampler( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a sampled image.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerSampledImage( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a texture (combined image/sampler).
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerTexture( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a storage image.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerImage( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a uniform buffer.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerUniformBuffer( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a storage buffer.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] binding
		*	The descriptor binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] flag
		*	The variable flag.
		*\param[in] enabled
		*	Tells whether the variable is enabled.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerStorageBuffer( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, var::Flag flag = var::Flag::eStorageBuffer
			, bool enabled = true );
		/**
		*\brief
		*	Registers a shader input/output variable.
		*\param[in] name
		*	The variable name.
		*\param[in] attributes
		*	The variable flags (ast::var::Flag combination).
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerInOut( std::string name
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a builtin variable.
		*\param[in] builtin
		*	The builtin.
		*\param[in] type
		*	The variable type.
		*\param[in] flag
		*	The variable flag.
		*\return
		*	The variable.
		*/
		SDW_API var::VariablePtr registerBuiltin( ast::Builtin builtin
			, type::TypePtr type
			, var::Flag flag );

	private:
		std::unique_ptr< ast::ShaderBuilder > m_ownBuilder;
		ast::ShaderBuilder * m_builder{};
	};

	/**
	*\brief
	*	RAII helper pushing a scope on construction, and popping it on destruction.
	*\tparam WriterT
	*	The writer type.
	*/
	template< typename WriterT >
	struct WriterScopeT
	{
	private:
		WriterScopeT( WriterScopeT const & rhs ) = delete;
		WriterScopeT & operator=( WriterScopeT const & rhs ) = delete;

	public:
		/**
		*\brief
		*	Move constructor.
		*\param[in] rhs
		*	The moved scope, which won't pop the scope anymore.
		*/
		WriterScopeT( WriterScopeT && rhs )noexcept
			: m_writer{ rhs.m_writer }
		{
			rhs.m_writer = nullptr;
		}

		/**
		*\brief
		*	Move assignment operator.
		*\param[in] rhs
		*	The moved scope, which won't pop the scope anymore.
		*\return
		*	A reference to this object.
		*/
		WriterScopeT & operator=( WriterScopeT && rhs )noexcept
		{
			m_writer = rhs.m_writer;
			rhs.m_writer = nullptr;
			return *this;
		}

		/**
		*\brief
		*	Constructor, pushes a scope.
		*\param[in] writer
		*	The writer.
		*/
		explicit WriterScopeT( WriterT & writer )
			: m_writer{ &writer }
		{
			m_writer->pushScope();
		}

		/**
		*\brief
		*	Destructor, pops the scope if the writer is still held.
		*/
		~WriterScopeT()
		{
			if ( m_writer )
			{
				m_writer->popScope();
			}
		}

		/**
		*\brief
		*	Tells if the writer is still held.
		*\return
		*	true if the writer is held.
		*/
		explicit operator bool()const
		{
			return m_writer != nullptr;
		}

		/**
		*\brief
		*	Accesses the writer.
		*\return
		*	The writer.
		*/
		WriterT * operator->()const
		{
			return m_writer;
		}

		/**
		*\brief
		*	Accesses the writer.
		*\return
		*	The writer.
		*/
		WriterT & operator*()const
		{
			return *m_writer;
		}

	private:
		WriterT * m_writer;
	};

	/**
	*\brief
	*	Creates a WriterScopeT for the given writer.
	*\param[in] writer
	*	The writer.
	*\return
	*	The scope object.
	*/
	template< typename WriterT >
	WriterScopeT< WriterT > makeScope( WriterT & writer )
	{
		return WriterScopeT< WriterT >{ writer };
	}
}

#if !defined( SDW_DISABLE_CTRL_MACROS )

/**
*\brief
*	Concatenates two tokens, after macro expansion.
*\param[in] x
*	The first token.
*\param[in] y
*	The second token.
*/
#define sdwConcat( x, y ) sdwConcatImpl( x, y )
/**
*\brief
*	Implementation of sdwConcat.
*\param[in] x
*	The first token.
*\param[in] y
*	The second token.
*/
#define sdwConcatImpl( x, y ) x ## y

/**
*\brief
*	Begins a for loop statement, ended with sdwROF.
*\remarks
*	The loop body follows the macro, as a lambda body.
*\param[in] Writer
*	The shader writer.
*\param[in] Type
*	The loop variable type.
*\param[in] Name
*	The loop variable name.
*\param[in] Init
*	The loop variable initial value.
*\param[in] Cond
*	The loop condition.
*\param[in] Incr
*	The increment expression.
*/
#define sdwFOR( Writer, Type, Name, Init, Cond, Incr )\
	if ( auto sdwConcat( writerScope, __LINE__ ) = makeScope( Writer ) )\
	{\
		Type Name{ Writer, sdw::makeExpr( Writer, ( Writer ).registerLoopVar( #Name, Type::makeType( ( Writer ).getTypesCache() ) ) ), true };\
		( Writer ).forStmt( Name, Type{ Init }, Cond, Incr\
			, [&]()noexcept

/**
*\brief
*	Ends a for loop statement begun with sdwFOR.
*/
#define sdwROF\
 );\
	}

/**
*\brief
*	Begins a while loop statement, ended with sdwELIHW.
*\param[in] Writer
*	The shader writer.
*\param[in] Condition
*	The loop condition.
*/
#define sdwWHILE( Writer, Condition )\
	( Writer ).whileStmt( sdw::makeCondition( Condition )\
		, [&]()noexcept

/**
*\brief
*	Ends a while loop statement begun with sdwWHILE.
*/
#define sdwELIHW\
 );

/**
*\brief
*	Begins a do...while loop statement, ended with sdwELIHWOD.
*\param[in] Writer
*	The shader writer.
*\param[in] Condition
*	The loop condition.
*/
#define sdwDOWHILE( Writer, Condition )\
	( Writer ).doWhileStmt( sdw::makeCondition( Condition )\
		, [&]()noexcept

/**
*\brief
*	Ends a do...while loop statement begun with sdwDOWHILE.
*/
#define sdwELIHWOD\
 );

/**
*\brief
*	Begins an if statement, ended with sdwFI.
*\param[in] Writer
*	The shader writer.
*\param[in] Condition
*	The condition.
*/
#define sdwIF( Writer, Condition )\
	( Writer ).ifStmt( sdw::makeCondition( Condition )\
		, [&]()noexcept

/**
*\brief
*	Begins an else block, in an if statement.
*/
#define sdwELSE\
 ).elseStmt( [&]()noexcept

/**
*\brief
*	Begins an else if block, in an if statement.
*\param[in] Condition
*	The condition.
*/
#define sdwELSEIF( Condition )\
 ).elseIfStmt( sdw::makeCondition( Condition )\
		, [&]()noexcept

/**
*\brief
*	Ends an if statement begun with sdwIF.
*/
#define sdwFI\
 ).endIf();

/**
*\brief
*	Begins a switch statement, ended with sdwHCTIWS.
*\param[in] Writer
*	The shader writer.
*\param[in] Value
*	The tested value.
*/
#define sdwSWITCH( Writer, Value )\
	if ( auto sdwConcat( writerScope, __LINE__ ) = makeScope( Writer ) )\
	{\
		( Writer ).switchStmt( sdw::makeExpr( Writer, Value )\
			, [&]()noexcept

/**
*\brief
*	Begins a case block, in a switch statement, ended with sdwESAC.
*\param[in] Writer
*	The shader writer.
*\param[in] Literal
*	The case value.
*/
#define sdwCASE( Writer, Literal )\
			( Writer ).caseStmt( sdw::makeLiteral( Writer, Literal )\
				, [&]()noexcept

/**
*\brief
*	Ends a case block begun with sdwCASE.
*/
#define sdwESAC\
 );

/**
*\brief
*	Begins a default case block, in a switch statement, ended with sdwTLUAFED.
*\param[in] Writer
*	The shader writer.
*/
#define sdwDEFAULT( Writer )\
			( Writer ).defaultStmt( [&]()noexcept

/**
*\brief
*	Ends a default case block begun with sdwDEFAULT.
*/
#define sdwTLUAFED\
 );

/**
*\brief
*	Ends a switch statement begun with sdwSWITCH.
*/
#define sdwHCTIWS\
 ).endSwitch();\
	}

#endif

#include "Writer.inl"

#endif
