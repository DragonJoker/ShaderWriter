/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Array_H___
#define ___SDW_Array_H___
#pragma once

#include "Boolean.hpp"

namespace sdw
{
	/**
	*\brief
	*	Array of shader values.
	*\tparam ValueT
	*	The element type.
	*/
	template< typename ValueT >
	struct Array
		: public Value
	{
		SDW_DeclValue( , Array );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The array's expression.
		*\param[in] enabled
		*	Tells if the array is enabled.
		*/
		Array( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\name
		*	Element access.
		*\brief
		*	Writes an array access expression.
		*\param[in] offset
		*	The element index.
		*\return
		*	The element.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes an access to the element at the given shader index.
		*\param[in] offset
		*	The element index, as a shader integer value.
		*\return
		*	The element.
		*/
		template< ast::type::Kind KindT >
		ReturnWrapperT< ValueT > operator[]( IntegerValue< KindT > const & offset )const;
		/**
		*\brief
		*	Writes an access to the element at the given constant index.
		*\param[in] offset
		*	The element index.
		*\return
		*	The element.
		*/
		ReturnWrapperT< ValueT > operator[]( int32_t offset )const;
		/**
		*\brief
		*	Writes an access to the element at the given constant index.
		*\param[in] offset
		*	The element index.
		*\return
		*	The element.
		*/
		ReturnWrapperT< ValueT > operator[]( uint32_t offset )const;
		/**@}*/

		/**
		*\brief
		*	Creates the array type.
		*\param[in] cache
		*	The types cache.
		*\param[in] arraySize
		*	The array size, ast::type::UnknownArraySize for a runtime sized array.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The array type.
		*/
		template< typename ... ParamsT >
		static ast::type::ArrayPtr makeType( ast::type::TypesCache & cache
			, uint32_t arraySize = ast::type::UnknownArraySize
			, ParamsT && ... params );
	};

	/**
	*\brief
	*	Creates an expression from the given array.
	*\param[in] value
	*	The array.
	*\return
	*	The expression.
	*/
	template< typename ValueT >
	expr::ExprPtr makeExpr( Array< ValueT > const & value );
}

#include "Array.inl"

#endif
