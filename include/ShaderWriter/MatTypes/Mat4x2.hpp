/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Mat4x2_H___
#define ___SDW_Mat4x2_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec2.hpp"

namespace sdw
{
	/**
	*\brief
	*	Matrix value, with 4 columns and 2 rows.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Mat4x2T
		: public Value
	{
		SDW_DeclValue( , Mat4x2T );

		/**
		*\name
		*	Component, column and matrix types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using my_vec = Vec2T< ValueT >; //!< The column vector type.
		using my_mat = Mat4x2T< ValueT >; //!< This matrix type.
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
		Mat4x2T( ShaderWriter & writer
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
		ReturnWrapperT< Mat4x2T< ValueT > > operator=( RhsT const & rhs );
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
		ReturnWrapperT< Vec2T< ValueT > > operator[]( IndexT const & rhs )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given signed integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator[]( int32_t offset )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given unsigned integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator[]( uint32_t offset )const;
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

#include "Mat4x2.inl"

#endif
