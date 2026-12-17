/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ArithmeticValue_H___
#define ___SDW_ArithmeticValue_H___
#pragma once

#include "ShaderWriter/BaseTypes/Boolean.hpp"

namespace sdw
{
	/**
	*\brief
	*	Arithmetic scalar value.
	*\tparam KindT
	*	The scalar type kind.
	*/
	template< ast::type::Kind KindT >
	struct ArithmeticValue
		: public Value
	{
		SDW_DeclValue( , ArithmeticValue );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The value's expression.
		*\param[in] enabled
		*	Tells if the value is enabled.
		*/
		ArithmeticValue( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
		/**
		*\brief
		*	Conversion constructor from a generic value.
		*\param[in] value
		*	The value.
		*/
		explicit ArithmeticValue( Value value );
		/**
		*\brief
		*	Constructor from a C++ literal value.
		*\param[in] rhs
		*	The literal value.
		*/
		explicit ArithmeticValue( CppTypeT< ArithmeticValue > rhs );

		/**
		*\name
		*	Assignment operators.
		*\brief
		*	Assigns the given value to this one.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment result.
		*/
		/**@{*/
		/**
		*\brief
		*	Assigns a C++ literal value to this value.
		*\param[in] rhs
		*	The assigned literal value.
		*\return
		*	The assignment expression.
		*/
		ReturnWrapperT< ArithmeticValue > operator=( CppTypeT< ArithmeticValue > rhs );
		/**
		*\brief
		*	Assigns another arithmetic value to this value.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment expression.
		*/
		template< ArithmeticT RhsT >
		ReturnWrapperT< ArithmeticValue > operator=( RhsT const & rhs );
		/**@}*/
		/**
		*\brief
		*	Creates a condition expression, comparing this value to zero.
		*\return
		*	The expression (value != 0).
		*/
		expr::ExprPtr makeCondition()const;
		/**
		*\name
		*	Compound assignment operators.
		*\brief
		*	Applies the operation between this value and the given one, and assigns the result to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes the addition assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The addition assignment expression.
		*/
		template< ArithmeticT RhsT >
		ReturnWrapperT< ArithmeticValue > operator+=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The subtraction assignment expression.
		*/
		template< ArithmeticT RhsT >
		ReturnWrapperT< ArithmeticValue > operator-=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The multiplication assignment expression.
		*/
		template< ArithmeticT RhsT >
		ReturnWrapperT< ArithmeticValue > operator*=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the division assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The division assignment expression.
		*/
		template< ArithmeticT RhsT >
		ReturnWrapperT< ArithmeticValue > operator/=( RhsT const & rhs );
		/**@}*/
		/**
		*\name
		*	Unary operators.
		*\return
		*	The operation result.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes the unary minus of this value.
		*\return
		*	The negated value.
		*/
		ReturnWrapperT< ArithmeticValue > operator-()const;
		/**
		*\brief
		*	Writes the unary plus of this value.
		*\return
		*	The unary plus expression.
		*/
		ReturnWrapperT< ArithmeticValue > operator+()const;
		/**@}*/

		/**
		*\name
		*	Scalar swizzles.
		*\brief
		*	Creates a vector of the given size, using this scalar's expression.
		*\return
		*	The vector.
		*/
		/**@{*/
		/**
		*\brief
		*	Creates a 2 components vector, with this scalar in each component.
		*\return
		*	The vector.
		*/
		ReturnWrapperT< Vec2T< ArithmeticValue > > xx()const;
		/**
		*\brief
		*	Creates a 3 components vector, with this scalar in each component.
		*\return
		*	The vector.
		*/
		ReturnWrapperT< Vec3T< ArithmeticValue > > xxx()const;
		/**
		*\brief
		*	Creates a 4 components vector, with this scalar in each component.
		*\return
		*	The vector.
		*/
		ReturnWrapperT< Vec4T< ArithmeticValue > > xxxx()const;
		/**@}*/

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The basic type for KindT.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};

	/**
	*\name
	*	Arithmetic binary operators.
	*\brief
	*	Writes the binary operation between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result, of lhs's type.
	*/
	/**@{*/
	/**
	*\brief
	*	Writes the addition of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The addition result, of lhs's type.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	ReturnWrapperT< ArithmeticValue< typeEnumV< OperandTypeT< LhsT > > > > operator+( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the subtraction of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The subtraction result, of lhs's type.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< ArithmeticValue< typeEnumV< OperandTypeT< LhsT > > > > operator-( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the multiplication of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The multiplication result, of lhs's type.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< ArithmeticValue< typeEnumV< OperandTypeT< LhsT > > > > operator*( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the division of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The division result, of lhs's type.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< ArithmeticValue< typeEnumV< OperandTypeT< LhsT > > > > operator/( LhsT const & lhs
		, RhsT const & rhs );
	/**@}*/
	/**
	*\name
	*	Comparison operators.
	*\brief
	*	Writes the comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	/**@{*/
	/**
	*\brief
	*	Writes the equality comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator==( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the inequality comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator!=( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the less than comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator<( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the less than or equal comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator<=( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the greater than comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator>( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the greater than or equal comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT  >
	ReturnWrapperT< Boolean > operator>=( LhsT const & lhs
		, RhsT const & rhs );
	/**@}*/
}

#include "ArithmeticValue.inl"

#endif
