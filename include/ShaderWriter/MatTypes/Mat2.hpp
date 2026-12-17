/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Mat2_H___
#define ___SDW_Mat2_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec2.hpp"

namespace sdw
{
	/**
	*\brief
	*	Matrix value, with 2 columns and 2 rows.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Mat2x2T
		: public Value
	{
		SDW_DeclValue( , Mat2x2T );

		/**
		*\name
		*	Component, column and matrix types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using my_vec = Vec2T< ValueT >; //!< The column vector type.
		using my_mat = Mat2x2T< ValueT >; //!< This matrix type.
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
		Mat2x2T( ShaderWriter & writer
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
		ReturnWrapperT< Mat2x2T< ValueT > > operator=( RhsT const & rhs );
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
		*	Adds the given matrix to this one.
		*\param[in] rhs
		*	The added matrix.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Mat2x2T< ValueT > > operator+=( Mat2x2T< ValueT > const & rhs );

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
	*	Writes the multiplication of a vector by a matrix.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< ValueT > > operator*( Vec2T< ValueT > const & lhs
		, Mat2x2T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec2T< ValueT > > operator*( Mat2x2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the multiplication of a matrix by a matrix.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting matrix.
	*/
	template< typename ValueT >
	ReturnWrapperT< Mat2x2T< ValueT > > operator*( Mat2x2T< ValueT > const & lhs
		, Mat2x2T< ValueT > const & rhs );

	/**
	*\brief
	*	Writes the multiplication of a scalar by a matrix.
	*\param[in] lhs
	*	The left hand operand, a scalar of the matrix component type.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting matrix.
	*/
	template< typename ValueT >
	ReturnWrapperT< Mat2x2T< ValueT > > operator*( ValueT const & lhs
		, Mat2x2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the multiplication of a matrix by a scalar.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand, a scalar of the matrix component type.
	*\return
	*	The resulting matrix.
	*/
	template< typename ValueT >
	ReturnWrapperT< Mat2x2T< ValueT > > operator*( Mat2x2T< ValueT > const & lhs
		, ValueT const & rhs );
	/**@}*/
}

#include "Mat2.inl"

#endif
