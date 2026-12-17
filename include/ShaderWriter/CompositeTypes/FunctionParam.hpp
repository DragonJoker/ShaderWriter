/*
See LICENSE file in root folder
*/
#ifndef ___SDW_FunctionParam_H___
#define ___SDW_FunctionParam_H___
#pragma once

#include "ShaderWriter/Value.hpp"

namespace sdw
{
	/**
	*\brief
	*	Generic function parameter.
	*\tparam ValueT
	*	The parameter type.
	*/
	template< typename ValueT >
	struct Param
		: public ValueT
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		Param( ShaderWriter & writer
			, std::string name
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		Param( ValueT const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		Param( DefaultedT< ValueT > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		Param< ValueT > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function input parameter.
	*\tparam ValueT
	*	The parameter type.
	*/
	template< typename ValueT >
	struct InParam
		: public ValueT
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		InParam( ShaderWriter & writer
			, std::string name
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		InParam( ValueT const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		InParam( DefaultedT< ValueT > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		InParam< ValueT > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function output parameter.
	*\tparam ValueT
	*	The parameter type.
	*/
	template< typename ValueT >
	struct OutParam
		: public ValueT
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		OutParam( ShaderWriter & writer
			, std::string name
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		OutParam( ValueT const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		OutParam( DefaultedT< ValueT > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		OutParam< ValueT > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function input/output parameter.
	*\tparam ValueT
	*	The parameter type.
	*/
	template< typename ValueT >
	struct InOutParam
		: public ValueT
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		InOutParam( ShaderWriter & writer
			, std::string name
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		InOutParam( ValueT const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		InOutParam( DefaultedT< ValueT > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		InOutParam< ValueT > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};
	
	/**
	*\brief
	*	Generic function parameter (array specialisation).
	*\tparam ValueT
	*	The parameter element type.
	*/
	template< typename ValueT >
	struct Param< Array< ValueT > >
		: public Array< ValueT >
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] arraySize
		*	The array size.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		Param( ShaderWriter & writer
			, std::string name
			, uint32_t arraySize
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		Param( Array< ValueT > const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		Param( DefaultedT< Array< ValueT > > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		Param< Array< ValueT > > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function input parameter (array specialisation).
	*\tparam ValueT
	*	The parameter element type.
	*/
	template< typename ValueT >
	struct InParam< Array< ValueT > >
		: public Array< ValueT >
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] arraySize
		*	The array size.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		InParam( ShaderWriter & writer
			, std::string name
			, uint32_t arraySize
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		InParam( Array< ValueT > const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		InParam( DefaultedT< Array< ValueT > > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		InParam< Array< ValueT > > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function output parameter (array specialisation).
	*\tparam ValueT
	*	The parameter element type.
	*/
	template< typename ValueT >
	struct OutParam< Array< ValueT > >
		: public Array< ValueT >
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] arraySize
		*	The array size.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		OutParam( ShaderWriter & writer
			, std::string name
			, uint32_t arraySize
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		OutParam( Array< ValueT > const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		OutParam( DefaultedT< Array< ValueT > > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		OutParam< Array< ValueT > > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\brief
	*	Function input/output parameter (array specialisation).
	*\tparam ValueT
	*	The parameter element type.
	*/
	template< typename ValueT >
	struct InOutParam< Array< ValueT > >
		: public Array< ValueT >
	{
		/**
		*\brief
		*	Constructor, creates the parameter variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The parameter name.
		*\param[in] arraySize
		*	The array size.
		*\param[in] params
		*	The parameters forwarded to the type's makeType function.
		*/
		template< typename ... ParamsT >
		InOutParam( ShaderWriter & writer
			, std::string name
			, uint32_t arraySize
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] other
		*	The value.
		*/
		InOutParam( Array< ValueT > const & other );
		/**
		*\brief
		*	Constructor from a defaulted value (uses its value).
		*\param[in] other
		*	The defaulted value.
		*/
		InOutParam( DefaultedT< Array< ValueT > > const & other );
		/**
		*\brief
		*	Assignment operator, writes an assignment expression.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A copy of this parameter.
		*/
		template< typename T >
		InOutParam< Array< ValueT > > operator=( T const & rhs );
		/**
		*\brief
		*	Updates the parameter expression to use the given variable, then advances the iterator.
		*\param[in,out] var
		*	The variable iterator.
		*/
		void setVar( var::VariableList::const_iterator & var );
	};

	/**
	*\name
	*	Parameter creation from values.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates a parameter from a value.
	*\param[in] other
	*	The value.
	*\return
	*	The parameter.
	*/
	template< typename ValueT >
	Param< ValueT > makeParam( ValueT const & other )
	{
		return Param< ValueT >( other );
	}

	/**
	*\brief
	*	Creates an input parameter from a value.
	*\param[in] other
	*	The value.
	*\return
	*	The input parameter.
	*/
	template< typename ValueT >
	InParam< ValueT > makeInParam( ValueT const & other )
	{
		return InParam< ValueT >( other );
	}

	/**
	*\brief
	*	Creates an output parameter from a value.
	*\param[in] other
	*	The value.
	*\return
	*	The output parameter.
	*/
	template< typename ValueT >
	OutParam< ValueT > makeOutParam( ValueT const & other )
	{
		return OutParam< ValueT >( other );
	}

	/**
	*\brief
	*	Creates an input/output parameter from a value.
	*\param[in] other
	*	The value.
	*\return
	*	The input/output parameter.
	*/
	template< typename ValueT >
	InOutParam< ValueT > makeInOutParam( ValueT const & other )
	{
		return InOutParam< ValueT >( other );
	}
	/**@}*/
}

#include "FunctionParam.inl"

#endif
