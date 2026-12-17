/*
See LICENSE file in root folder
*/
#ifndef ___AST_ShaderBuilder_H___
#define ___AST_ShaderBuilder_H___
#pragma once

#include "Shader.hpp"

namespace ast
{
	/**
	*\brief
	*	Helper to build a Shader: handles scopes, control statements, functions and variables registration.
	*/
	class ShaderBuilder
	{
	public:
		/**
		*\brief
		*	Constructor, creates the shader and pushes its root container as the global scope.
		*\param[in] type
		*	The shader stage.
		*\param[in] allocator
		*	The allocator to use, if \p nullptr the shader creates its own.
		*/
		SDAST_API explicit ShaderBuilder( ast::ShaderStage type
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Tells the builder that the next simple statement added must be saved instead of being added to the current container.
		*/
		SDAST_API void saveNextExpr();
		/**
		*\brief
		*	Retrieves the expression saved through saveNextExpr, if any.
		*\param[in] expr
		*	The expression returned when no statement was saved.
		*\return
		*	A clone of the saved statement's expression if any, \p expr otherwise.
		*/
		SDAST_API expr::ExprPtr loadExpr( expr::ExprPtr expr );
		/**
		*\name
		*	Scope handling.
		*/
		/**@{*/
		/**
		*\brief
		*	Pushes a new scope.
		*\param[in] container
		*	The scope container.
		*\param[in] vars
		*	Variables moved from the previous scope into the new one.
		*/
		SDAST_API void push( stmt::Container * container
			, var::VariableList const & vars );
		/**
		*\brief
		*	Pops the current scope.
		*/
		SDAST_API void pop();
		/**
		*\brief
		*	Takes ownership of a container and pushes it as a new scope.
		*\param[in] container
		*	The scope container.
		*/
		SDAST_API void pushScope( ast::stmt::ContainerPtr container );
		/**
		*\brief
		*	Pops the current scope, and adds its container (pushed through pushScope) to the parent scope.
		*/
		SDAST_API void popScope();
		/**@}*/
		/**
		*\name
		*	Control statements.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a for statement.
		*\param[in] init
		*	The initialisation expression.
		*\param[in] cond
		*	The loop condition.
		*\param[in] incr
		*	The increment expression.
		*\return
		*	The statement.
		*/
		SDAST_API stmt::ContainerPtr beginFor( expr::ExprPtr init
			, expr::ExprPtr cond
			, expr::ExprPtr incr )const;
		/**
		*\brief
		*	Creates a do while statement.
		*\param[in] condition
		*	The loop condition.
		*\return
		*	The statement.
		*/
		SDAST_API stmt::ContainerPtr beginDoWhile( expr::ExprPtr condition )const;
		/**
		*\brief
		*	Creates a while statement.
		*\param[in] condition
		*	The loop condition.
		*\return
		*	The statement.
		*/
		SDAST_API stmt::ContainerPtr beginWhile( expr::ExprPtr condition )const;
		/**
		*\brief
		*	Creates an if statement, and makes it the current one.
		*\param[in] condition
		*	The condition.
		*\return
		*	The statement.
		*/
		SDAST_API stmt::ContainerPtr beginIf( expr::ExprPtr condition );
		/**
		*\brief
		*	Creates an else if statement in the current if statement (throws if there is none).
		*\param[in] condition
		*	The condition.
		*\return
		*	The else if statement.
		*/
		SDAST_API stmt::Container * beginElseIf( expr::ExprPtr condition )const;
		/**
		*\brief
		*	Creates the else statement of the current if statement (throws if there is none).
		*\return
		*	The else statement.
		*/
		SDAST_API stmt::Container * beginElse()const;
		/**
		*\brief
		*	Ends the current if statement (throws if there is none).
		*/
		SDAST_API void endIf();
		/**
		*\brief
		*	Creates a switch statement, and makes it the current one.
		*\param[in] value
		*	The tested value.
		*\return
		*	The statement.
		*/
		SDAST_API stmt::ContainerPtr beginSwitch( expr::ExprPtr value );
		/**
		*\brief
		*	Creates a case statement in the current switch statement (throws if there is none).
		*\param[in] literal
		*	The case value.
		*\return
		*	The case statement.
		*/
		SDAST_API stmt::Container * beginCase( expr::LiteralPtr literal )const;
		/**
		*\brief
		*	Creates the default case statement in the current switch statement (throws if there is none).
		*\return
		*	The default case statement.
		*/
		SDAST_API stmt::Container * beginDefault()const;
		/**
		*\brief
		*	Ends the current switch statement (throws if there is none).
		*/
		SDAST_API void endSwitch();
		/**@}*/
		/**
		*\name
		*	Functions registration.
		*/
		/**@{*/
		/**
		*\brief
		*	Tells if a function is registered with the given name and flag.
		*\param[in] name
		*	The function name.
		*\param[in] flag
		*	The function flag.
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasFunction( std::string_view name
			, ast::stmt::FunctionFlag flag )const;
		/**
		*\brief
		*	Tells if a function is registered with the given name and flags.
		*\param[in] name
		*	The function name.
		*\param[in] flags
		*	The function flags (combination of ast::stmt::FunctionFlag).
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasFunction( std::string_view name
			, uint32_t flags )const;
		/**
		*\brief
		*	Retrieves a function registered with the given name and flag (throws if not found).
		*\param[in] name
		*	The function name.
		*\param[in] flag
		*	The function flag.
		*\return
		*	The function variable.
		*/
		SDAST_API var::VariablePtr getFunction( std::string const & name
			, ast::stmt::FunctionFlag flag );
		/**
		*\brief
		*	Retrieves a function registered with the given name and flags (throws if not found).
		*\param[in] name
		*	The function name.
		*\param[in] flags
		*	The function flags (combination of ast::stmt::FunctionFlag).
		*\return
		*	The function variable.
		*/
		SDAST_API var::VariablePtr getFunction( std::string const & name
			, uint32_t flags );
		/**
		*\brief
		*	Registers a function, as a global variable.
		*	Throws if a function with the same name and flag is registered with a different type.
		*\param[in] name
		*	The function name.
		*\param[in] type
		*	The function type.
		*\param[in] flag
		*	The function flag.
		*\return
		*	The function variable.
		*/
		SDAST_API var::VariablePtr registerFunction( std::string name
			, type::FunctionPtr type
			, ast::stmt::FunctionFlag flag );
		/**
		*\brief
		*	Registers a function, as a global variable.
		*	Throws if a function with the same name and flags is registered with a different type.
		*\param[in] name
		*	The function name.
		*\param[in] type
		*	The function type.
		*\param[in] flags
		*	The function flags (combination of ast::stmt::FunctionFlag).
		*\return
		*	The function variable.
		*/
		SDAST_API var::VariablePtr registerFunction( std::string name
			, type::FunctionPtr type
			, uint32_t flags );
		/**@}*/
		/**
		*\name
		*	Variables registration.
		*/
		/**@{*/
		/**
		*\brief
		*	Generates a new variable ID, through the shader.
		*\return
		*	The new ID.
		*/
		SDAST_API uint32_t getNextVarId()const;
		/**
		*\brief
		*	Tells if a global variable is registered in the shader.
		*\param[in] name
		*	The variable name.
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasGlobalVariable( std::string_view name )const;
		/**
		*\brief
		*	Tells if a variable is registered, looking up from the current scope to the global one.
		*	From a function scope, the lookup jumps directly to the global scope.
		*\param[in] name
		*	The variable name.
		*\param[in] isLocale
		*	\p true to stop the lookup at the function scope.
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasVariable( std::string_view name
			, bool isLocale )const;
		/**
		*\brief
		*	Retrieves a variable, looking up from the current scope to the global one (throws if not found).
		*	From a function scope, the lookup jumps directly to the global scope.
		*\param[in] name
		*	The variable name.
		*\param[in] isLocale
		*	\p true to stop the lookup at the function scope.
		*\return
		*	The variable, \p nullptr if \p isLocale is \p true and the current scope is the global one.
		*/
		SDAST_API var::VariablePtr getVariable( std::string_view name
			, bool isLocale )const;
		/**
		*\brief
		*	Tells if a member variable is registered, looking up from the current scope to the global one.
		*\param[in] outer
		*	The outer variable.
		*\param[in] name
		*	The member name.
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasMemberVariable( var::VariablePtr outer
			, std::string_view name )const;
		/**
		*\brief
		*	Retrieves a member variable, looking up from the current scope to the global one (throws if not found).
		*\param[in] outer
		*	The outer variable.
		*\param[in] name
		*	The member name.
		*\return
		*	The member variable.
		*/
		SDAST_API var::VariablePtr getMemberVariable( var::VariablePtr outer
			, std::string_view name )const;
		/**
		*\brief
		*	Registers a variable in the current scope (and in the shader's global variables if the scope is the global one).
		*	Also sets the shader's tessellation control points if the variable is a tessellation control input.
		*\param[in] var
		*	The variable.
		*/
		SDAST_API void registerVariable( var::VariablePtr var );
		/**
		*\brief
		*	Creates and registers a variable, or retrieves the existing one with the same name.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] flags
		*	The variable flags (combination of var::Flag).
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerName( std::string name
			, type::TypePtr type
			, uint64_t flags );
		/**
		*\brief
		*	Creates and registers a variable, or retrieves the existing one with the same name.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\param[in] flag
		*	The variable flag.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerName( std::string name
			, type::TypePtr type
			, var::Flag flag );
		/**
		*\brief
		*	Creates and registers a variable without flags, or retrieves the existing one with the same name.
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerName( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Creates and registers a member variable (adds var::Flag::eMember), or retrieves the existing one.
		*\param[in] outer
		*	The outer variable.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] flags
		*	The member flags (combination of var::Flag).
		*\return
		*	The member variable.
		*/
		SDAST_API var::VariablePtr registerMember( var::VariablePtr outer
			, std::string name
			, type::TypePtr type
			, uint64_t flags );
		/**
		*\brief
		*	Creates and registers a member variable (adds var::Flag::eMember), or retrieves the existing one.
		*\param[in] outer
		*	The outer variable.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] flag
		*	The member flag.
		*\return
		*	The member variable.
		*/
		SDAST_API var::VariablePtr registerMember( var::VariablePtr outer
			, std::string name
			, type::TypePtr type
			, var::Flag flag );
		/**
		*\brief
		*	Creates and registers a member variable, or retrieves the existing one. The member is flagged uniform if the outer variable is a uniform or storage buffer.
		*\param[in] outer
		*	The outer variable.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\return
		*	The member variable.
		*/
		SDAST_API var::VariablePtr registerMember( var::VariablePtr outer
			, std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a static constant in the global scope, and in the shader constants.
		*	Throws if a variable with the same name is registered with a different type.
		*\param[in] name
		*	The constant name.
		*\param[in] type
		*	The constant type.
		*\return
		*	The constant variable.
		*/
		SDAST_API var::VariablePtr registerStaticConstant( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a specialisation constant variable, and in the shader specialisation constants.
		*\param[in] name
		*	The constant name.
		*\param[in] location
		*	The constant ID.
		*\param[in] type
		*	The constant type.
		*\return
		*	The constant variable.
		*/
		SDAST_API var::VariablePtr registerSpecConstant( std::string name
			, uint32_t location
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an acceleration structure variable, and sets it as the shader acceleration structure if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerAccelerationStructure( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a sampler variable, and in the shader samplers if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerSampler( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a sampled image variable, and in the shader sampled images (or uniform texel buffers for buffer images) if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerSampledImage( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a combined image variable, and in the shader combined images (or uniform texel buffers for buffer images) if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerTexture( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a storage image variable, and in the shader storage images (or storage texel buffers for buffer images) if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerImage( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a uniform buffer variable, and in the shader uniform buffers if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerUniformBuffer( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, bool enabled = true );
		/**
		*\brief
		*	Registers a storage buffer variable, and in the shader storage buffers if enabled.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type (may be an array).
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*\param[in] flag
		*	The variable flag.
		*\param[in] enabled
		*	Tells if the descriptor is registered in the shader resources.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerStorageBuffer( std::string name
			, type::TypePtr type
			, uint32_t binding
			, uint32_t set
			, var::Flag flag = var::Flag::eStorageBuffer
			, bool enabled = true );
		/**
		*\brief
		*	Registers an input in the shader, and registers its variable (or retrieves the existing one).
		*	Integer inputs are flagged flat, except for vertex, compute, mesh and ray tracing stages.
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The input name.
		*\param[in] location
		*	The input location.
		*\param[in] attributes
		*	The variable flags (combination of var::Flag).
		*\param[in] type
		*	The input type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerInput( EntryPoint entryPoint
			, std::string name
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an output in the shader, and registers its variable (or retrieves the existing one).
		*	Integer outputs are flagged flat, except for fragment, compute, mesh and ray tracing stages.
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The output name.
		*\param[in] location
		*	The output location.
		*\param[in] attributes
		*	The variable flags (combination of var::Flag).
		*\param[in] type
		*	The output type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerOutput( EntryPoint entryPoint
			, std::string name
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Registers the input/output in the shader, and registers its variable (or retrieves the existing one).
		*\param[in] name
		*	The input/output name.
		*\param[in] attributes
		*	The variable flags (combination of var::Flag).
		*\param[in] type
		*	The input/output type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerInOut( std::string name
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Creates and registers a built-in variable.
		*\param[in] builtin
		*	The built-in.
		*\param[in] type
		*	The variable type.
		*\param[in] flag
		*	The variable flag.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerBuiltin( Builtin builtin
			, type::TypePtr type
			, var::Flag flag );
		/**
		*\brief
		*	Registers a block variable (as a local variable).
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerBlockVariable( std::string name
			, type::TypePtr type );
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
		SDAST_API var::VariablePtr registerLocale( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a loop variable (local).
		*\param[in] name
		*	The variable name.
		*\param[in] type
		*	The variable type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerLoopVar( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a function parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a function input parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerInParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a function output parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerOutParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Registers a function input/output parameter.
		*\param[in] name
		*	The parameter name.
		*\param[in] type
		*	The parameter type.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr registerInOutParam( std::string name
			, type::TypePtr type );
		/**
		*\brief
		*	Adds a statement to the current container (or saves it, if saveNextExpr was called and it is a simple statement).
		*\param[in] stmt
		*	The statement.
		*/
		SDAST_API void addStmt( stmt::StmtPtr stmt );
		/**
		*\brief
		*	Adds a statement to the global container (or saves it, if saveNextExpr was called and it is a simple statement).
		*\param[in] stmt
		*	The statement.
		*/
		SDAST_API void addGlobalStmt( stmt::StmtPtr stmt );
		/**
		*\brief
		*	Registers a storage buffer in the shader.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerSsbo( std::string name
			, SsboInfo const & info )const;
		/**
		*\brief
		*	Registers a uniform buffer in the shader.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerUbo( std::string name
			, UboInfo const & info )const;
		/**
		*\brief
		*	Registers a push constants buffer in the shader.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerPcb( std::string name
			, PcbInfo const & info )const;
		/**
		*\brief
		*	Registers a shader record buffer in the shader.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerShaderRecord( std::string name
			, ShaderRecordInfo const & info )const;
		/**
		*\brief
		*	Creates a dummy expression.
		*\param[in] type
		*	The expression type.
		*\return
		*	The expression.
		*/
		SDAST_API expr::ExprPtr getDummyExpr( type::TypePtr type )const;
		/**@}*/

		/**
		*\brief
		*	Retrieves the built shader.
		*\return
		*	The shader.
		*/
		ast::Shader & getShader()const
		{
			return *m_shader;
		}

		/**
		*\brief
		*	Releases the ownership of the built shader.
		*\return
		*	The shader.
		*/
		ast::ShaderPtr releaseShader()
		{
			return std::move( m_shader );
		}

		/**
		*\brief
		*	Retrieves the current scope container.
		*\return
		*	The container.
		*/
		stmt::Container * getContainer()const
		{
			return m_blocks.back().container;
		}

		/**
		*\brief
		*	Retrieves the global scope container.
		*\return
		*	The container.
		*/
		stmt::Container * getGlobalContainer()const
		{
			return m_blocks.front().container;
		}

		/**
		*\brief
		*	Retrieves the shader stage.
		*\return
		*	The stage.
		*/
		ShaderStage getType()const
		{
			return m_shader->getType();
		}

		/**
		*\brief
		*	Retrieves the shader's types cache.
		*\return
		*	The cache.
		*/
		type::TypesCache & getTypesCache()const
		{
			return m_shader->getTypesCache();
		}

		/**
		*\brief
		*	Retrieves the shader's expressions cache.
		*\return
		*	The cache.
		*/
		expr::ExprCache & getExprCache()const
		{
			return m_shader->getExprCache();
		}

		/**
		*\brief
		*	Retrieves the shader's statements cache.
		*\return
		*	The cache.
		*/
		stmt::StmtCache & getStmtCache()const
		{
			return m_shader->getStmtCache();
		}

		/**
		*\brief
		*	Retrieves the shader's allocation block.
		*\return
		*	The allocation block.
		*/
		ShaderAllocatorBlock & getAllocator()const
		{
			return m_shader->getAllocator();
		}

	public:
		/**
		*\brief
		*	A scope: its container and the variables registered in it.
		*/
		struct Block
		{
			std::set< var::VariablePtr > registered;//!< The variables registered in this scope.
			stmt::Container * container;//!< The statements container of this scope.
		};

	private:
		ShaderPtr m_shader;
		std::vector< Block > m_blocks;
		bool m_ignore{ false };
		stmt::StmtPtr m_savedStmt;
		std::vector< stmt::If * > m_ifStmt;
		std::vector< stmt::Switch * > m_switchStmt;
		std::vector< ast::stmt::ContainerPtr > m_currentStmts;
		struct Function
		{
			var::VariablePtr variable;
			uint32_t flags;

			Function( var::VariablePtr v
				, uint32_t f )
				: variable{ std::move( v ) }
				, flags{ f }
			{
			}

			Function( var::VariablePtr v
				, ast::stmt::FunctionFlag f )
				: Function{ std::move( v ), uint32_t( f ) }
			{
			}
		};
		std::vector< Function > m_functions;
	};
}

#endif
