/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Mat4x3_H___
#define ___SDW_Mat4x3_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec3.hpp"

namespace sdw
{
	/**
	*\brief
	*	Matrix value, with 4 columns and 3 rows.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Mat4x3T
		: public Value
	{
		SDW_DeclValue( , Mat4x3T );

		/**
		*\name
		*	Component, column and matrix types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using my_vec = Vec3T< ValueT >; //!< The column vector type.
		using my_mat = Mat4x3T< ValueT >; //!< This matrix type.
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
		Mat4x3T( ShaderWriter & writer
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
		ReturnWrapperT< Mat4x3T< ValueT > > operator=( RhsT const & rhs );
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
		ReturnWrapperT< Vec3T< ValueT > > operator[]( IndexT const & rhs )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given signed integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator[]( int32_t offset )const;
		/**
		*\brief
		*	Writes an access to the matrix column at the given unsigned integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The column vector.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator[]( uint32_t offset )const;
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
	/**
	*\name
	*	Multiplication operators.
	*/
	/**@{*/
	/**
	*\brief
	*	Writes the multiplication of a matrix by a vector.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec3T< ValueT > > operator*( Mat4x3T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the multiplication of a vector by a matrix.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec4T< ValueT > > operator*( Vec3T< ValueT > const & lhs
		, Mat4x3T< ValueT > const & rhs );
	/**@}*/
}

#include "Mat4x3.inl"

#endif
