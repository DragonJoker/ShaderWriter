/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Function_H___
#define ___SDW_Function_H___
#pragma once

#include "ShaderWriter/BaseTypes/Array.hpp"
#include "FunctionParam.hpp"

#include <functional>

namespace sdw
{
	//***********************************************************************************************

	/**
	*\brief
	*	Translates a function parameter type (Param, InParam, OutParam, InOutParam)
	*	to the type used to pass the argument when calling the function.
	*\remarks
	*	InParam< T > translates to T const &, OutParam< T > and InOutParam< T > translate to T,
	*	other types are left unchanged.
	*/
	template< typename T >
	struct ParamTranslater
	{
		using Type = T;//!< The type used for the parameter in the function implementation.
	};

	/**
	*\brief
	*	ParamTranslater specialisation for input parameters.
	*/
	template< typename T >
	struct ParamTranslater< InParam< T > >
	{
		using Type = T const &;//!< The type used for the parameter in the function implementation.
	};

	/**
	*\brief
	*	ParamTranslater specialisation for output parameters.
	*/
	template< typename T >
	struct ParamTranslater< OutParam< T > >
	{
		using Type = T;//!< The type used for the parameter in the function implementation.
	};

	/**
	*\brief
	*	ParamTranslater specialisation for input/output parameters.
	*/
	template< typename T >
	struct ParamTranslater< InOutParam< T > >
	{
		using Type = T;//!< The type used for the parameter in the function implementation.
	};

	/**
	*\brief
	*	Helper alias to ParamTranslater< T >::Type.
	*/
	template< typename T >
	using ParamTranslaterT = typename ParamTranslater< T >::Type;

	//***********************************************************************************************

	/**
	*\brief
	*	Creates a composite constructor call (e.g. vec4( x, y, z, w )) for the given type.
	*\param[in] writer
	*	The shader writer.
	*\param[in] params
	*	The constructor arguments.
	*\return
	*	The constructed value, enabled if all arguments are enabled.
	*/
	template< typename ReturnT, typename ... ParamsT >
	inline ReturnWrapperT< ReturnT > getCtorCall( ShaderWriter & writer
		, ParamsT && ... params );

	/**
	*\brief
	*	Creates a call to a user defined function.
	*\param[in] writer
	*	The shader writer.
	*\param[in] funcVar
	*	The function variable.
	*\param[in] params
	*	The call arguments.
	*\return
	*	The call result, enabled if all arguments are enabled.
	*/
	template< typename ReturnT, typename ... ParamsT >
	inline ReturnWrapperT< ReturnT > getFunctionCall( ShaderWriter & writer
		, ast::var::VariablePtr funcVar
		, ParamsT const & ... params );

	/**
	*\brief
	*	Registers a function and creates its declaration statement.
	*\param[in] writer
	*	The shader writer.
	*\param[out] args
	*	Receives the parameters variables.
	*\param[in] name
	*	The function name.
	*\param[in] flags
	*	The function flags (ast::stmt::FunctionFlag combination).
	*\param[in] params
	*	The function parameters.
	*\return
	*	The function declaration statement.
	*/
	template< typename ReturnT, typename ... ParamsT >
	inline stmt::FunctionDeclPtr getFunctionHeader( ShaderWriter & writer
		, ast::var::VariableList & args
		, std::string name
		, uint32_t flags
		, ParamsT && ... params );

	//***********************************************************************************************

	/**
	*\brief
	*	Callable handle to a shader function.
	*\tparam ReturnT
	*	The function return type.
	*\tparam ParamsT
	*	The function parameters types.
	*/
	template< typename ReturnT, typename ... ParamsT >
	struct Function
	{
	public:
		/**
		*\brief
		*	Default constructor, creates an invalid function.
		*/
		Function() = default;
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] funcVar
		*	The function variable.
		*/
		Function( ShaderWriter & writer
			, ast::var::VariablePtr funcVar );
		/**
		*\brief
		*	Calls the function.
		*\param[in] params
		*	The call arguments.
		*\return
		*	The call result.
		*/
		ReturnWrapperT< ReturnT > operator()( ParamsT && ... params )const;
		/**
		*\return
		*	\p true if the function variable is set.
		*/
		explicit operator bool()const;

	private:
		mutable ShaderWriter * m_writer{ nullptr };
		mutable ShaderBuilder * m_builder{ nullptr };
		ast::var::VariablePtr m_funcVar;
		ast::type::FunctionPtr m_type;
	};

	//***********************************************************************************************
}

#include "Function.inl"

#endif
