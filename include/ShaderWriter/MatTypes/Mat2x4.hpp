/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Mat2x4_H___
#define ___SDW_Mat2x4_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec4.hpp"

namespace sdw
{
	/**
	*\brief
	*	Matrix value, with 2 columns and 4 rows.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Mat2x4T
		: public Value
	{
		SDW_DeclValue( , Mat2x4T );

		/**
		*\name
		*	Component, column and matrix types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using my_vec = Vec4T< ValueT >; //!< The column vector type.
		using my_mat = Mat2x4T< ValueT >; //!< This matrix type.
		/**@}*/

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The matrix's expression.
		*\param[in] enabled
		*	Tells if the matrix is enabled.
		*/
		Mat2x4T( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\brief
		*	Assigns the given value to this one.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment result.
		*/
		template< typename RhsT >
		ReturnWrapperT< Mat2x4T< ValueT > > operator=( RhsT const & rhs );
		/**
		*\name
		*	Column access.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes an access to the matrix column at the given index.
		*\tparam IndexT
		*	The index type.
		*\param[in] rhs
		*	The index.
		*\return
		*	The column vector.
		*/
		template< typename IndexT >
		ReturnWrapperT< Vec4T< ValueT > > operator[]( IndexT const & rhs )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given signed integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator[]( int32_t offset )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given unsigned integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator[]( uint32_t offset )const;
		/**@}*/

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The matrix type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#include "Mat2x4.inl"

#endif
