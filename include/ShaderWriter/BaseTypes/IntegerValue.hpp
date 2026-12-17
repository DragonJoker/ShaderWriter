/*
See LICENSE file in root folder
*/
#ifndef ___SDW_IntegerValue_H___
#define ___SDW_IntegerValue_H___
#pragma once

#include "ArithmeticValue.hpp"
#include "ReturnWrapper.hpp"

namespace sdw
{
	/**
	*\brief
	*	Integer scalar value.
	*\tparam KindT
	*	The scalar type kind.
	*/
	template< ast::type::Kind KindT >
	struct IntegerValue
		: public Value
	{
		SDW_DeclValue( , IntegerValue );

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
		IntegerValue( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
		/**
		*\brief
		*	Conversion constructor from a generic value.
		*\param[in] value
		*	The value.
		*/
		explicit IntegerValue( Value value );
		/**
		*\brief
		*	Constructor from a C++ literal value.
		*\param[in] rhs
		*	The literal value.
		*/
		explicit IntegerValue( CppTypeT< IntegerValue > rhs );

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
		ReturnWrapperT< IntegerValue > operator=( CppTypeT< IntegerValue > rhs );
		/**
		*\brief
		*	Assigns another integer value to this value.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator=( RhsT const & rhs );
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
		*	Increment and decrement operators.
		*\brief
		*	Writes the pre/post increment/decrement of this value.
		*\return
		*	The operation result.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes the pre-increment of this value.
		*\return
		*	The pre-increment expression.
		*/
		ReturnWrapperT< IntegerValue > operator++();
		/**
		*\brief
		*	Writes the post-increment of this value.
		*\return
		*	The post-increment expression.
		*/
		ReturnWrapperT< IntegerValue > operator++( int );
		/**
		*\brief
		*	Writes the pre-decrement of this value.
		*\return
		*	The pre-decrement expression.
		*/
		ReturnWrapperT< IntegerValue > operator--();
		/**
		*\brief
		*	Writes the post-decrement of this value.
		*\return
		*	The post-decrement expression.
		*/
		ReturnWrapperT< IntegerValue > operator--( int );
		/**@}*/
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
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator+=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The subtraction assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator-=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The multiplication assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator*=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the division assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The division assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator/=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the modulo assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The modulo assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator%=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the left shift assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The left shift assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator<<=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the right shift assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The right shift assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator>>=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the bitwise AND assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The bitwise AND assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator&=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the bitwise OR assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The bitwise OR assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator|=( RhsT const & rhs );
		/**
		*\brief
		*	Writes the bitwise XOR assignment of rhs to this value.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The bitwise XOR assignment expression.
		*/
		template< IntegerT RhsT >
		ReturnWrapperT< IntegerValue > operator^=( RhsT const & rhs );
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
		ReturnWrapperT< IntegerValue > operator-()const;
		/**
		*\brief
		*	Writes the unary plus of this value.
		*\return
		*	The unary plus expression.
		*/
		ReturnWrapperT< IntegerValue > operator+()const;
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
		ReturnWrapperT< Vec2T< IntegerValue > > xx()const;
		/**
		*\brief
		*	Creates a 3 components vector, with this scalar in each component.
		*\return
		*	The vector.
		*/
		ReturnWrapperT< Vec3T< IntegerValue > > xxx()const;
		/**
		*\brief
		*	Creates a 4 components vector, with this scalar in each component.
		*\return
		*	The vector.
		*/
		ReturnWrapperT< Vec4T< IntegerValue > > xxxx()const;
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
	*\brief
	*	Bitwise NOT.
	*\param[in] value
	*	The operand.
	*\return
	*	The operation result.
	*/
	template< ast::type::Kind KindT >
	ReturnWrapperT< IntegerValue< KindT > > operator~( IntegerValue< KindT > const & value );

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
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator+( LhsT const & lhs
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
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator-( LhsT const & lhs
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
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator*( LhsT const & lhs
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
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator/( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the modulo of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The modulo result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator%( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the left shift of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The left shift result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator<<( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the right shift of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The right shift result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator>>( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the bitwise AND of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The bitwise AND result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator&( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the bitwise OR of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The bitwise OR result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator|( LhsT const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the bitwise XOR of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The bitwise XOR result, of lhs's type.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< IntegerValue< typeEnumV< OperandTypeT< LhsT > > > > operator^( LhsT const & lhs
		, RhsT const & rhs );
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
	template< IntegerT LhsT, IntegerT RhsT >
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
	template< IntegerT LhsT, IntegerT RhsT >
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
	template< IntegerT LhsT, IntegerT RhsT >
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
	template< IntegerT LhsT, IntegerT RhsT >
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
	template< IntegerT LhsT, IntegerT RhsT >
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
	template< IntegerT LhsT, IntegerT RhsT >
	ReturnWrapperT< Boolean > operator>=( LhsT const & lhs
		, RhsT const & rhs );
}

#include "IntegerValue.inl"

#endif
