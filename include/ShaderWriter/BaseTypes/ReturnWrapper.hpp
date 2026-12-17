/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ReturnWrapper_H___
#define ___SDW_ReturnWrapper_H___
#pragma once

#include "ShaderWriter/ShaderWriterPrerequisites.hpp"

namespace sdw
{
	/**
	*\brief
	*	Wraps a value returned by an operation.
	*	If the wrapped expression is not used when the wrapper is destroyed, and it may have side effects, it is written as a simple statement.
	*\tparam ValueT
	*	The wrapped value type.
	*/
	template< typename ValueT >
	struct ReturnWrapperT
		: public ValueT
	{
	private:
		ReturnWrapperT( ReturnWrapperT const & rhs ) = delete;

	public:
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
		ReturnWrapperT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
		/**
		*\brief
		*	Constructor from a value.
		*\param[in] rhs
		*	The value.
		*/
		explicit ReturnWrapperT( ValueT const & rhs );
		/**
		*\brief
		*	Move constructor.
		*\param[in] rhs
		*	The moved wrapper.
		*/
		ReturnWrapperT( ReturnWrapperT && rhs )noexcept;
		/**
		*\brief
		*	Destructor.
		*	Writes the expression as a simple statement, if it was not used and is not a side effect free expression.
		*/
		~ReturnWrapperT()noexcept override;
		/**
		*\name
		*	Assignment operators.
		*\brief
		*	Replaces the wrapped expression with the assignment of rhs to this value.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		/**@{*/
		/**
		*\brief
		*	Replaces the wrapped expression with the assignment of rhs to this value.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		ReturnWrapperT & operator=( ReturnWrapperT const & rhs );
		/**
		*\brief
		*	Replaces the wrapped expression with the assignment of rhs to this value.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		ReturnWrapperT & operator=( ReturnWrapperT && rhs )noexcept;
		/**
		*\brief
		*	Replaces the wrapped expression with the assignment of rhs to this value (T must be compatible with ValueT).
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		template< typename T >
		ReturnWrapperT & operator=( T const & rhs );
		/**@}*/

		/**
		*\brief
		*	Retrieves the value type.
		*\return
		*	The wrapped expression's type.
		*/
		type::TypePtr getType()const override;
		/**
		*\brief
		*	Retrieves the expression.
		*	The first call releases the wrapped expression and keeps it.
		*\return
		*	The expression.
		*/
		expr::Expr const * getExpr()const override;

		/**
		*\brief
		*	Releases the wrapped expression, the wrapper no longer holds it.
		*\return
		*	The expression.
		*/
		sdw::expr::ExprPtr release()const;
		/**
		*\brief
		*	Creates a condition expression from this value, by releasing the wrapped expression.
		*\return
		*	The expression.
		*/
		expr::ExprPtr makeCondition();

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	ValueT's type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );

	private:
		mutable ast::expr::ExprPtr m_remnExpr;
	};

	/**
	*\brief
	*	Creates an expression from the given wrapper.
	*\param[in] writer
	*	The shader writer.
	*\param[in] variable
	*	The wrapper.
	*\param[in] force
	*	Unused.
	*\return
	*	The expression.
	*/
	template< typename ValueT >
	expr::ExprPtr makeExpr( ShaderWriter const & writer
		, ReturnWrapperT< ValueT > const & variable
		, bool force = true );

	/**
	*\brief
	*	Tells if ValueT is a ReturnWrapperT.
	*/
	template< typename ValueT >
	struct IsReturnWrapperT
		: std::false_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a ReturnWrapperT, specialisation for ReturnWrapperT.
	*/
	template< typename ValueT >
	struct IsReturnWrapperT< ReturnWrapperT< ValueT > >
		: std::true_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a ReturnWrapperT.
	*/
	template< typename ValueT >
	static bool constexpr isReturnWrapperV = IsReturnWrapperT< ValueT >::value;

	/**
	*\name
	*	Return wrappers binary operators.
	*\brief
	*	Unwrap the operands and apply the operator to the wrapped values.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	/**@{*/
	/**
	*\brief
	*	Unwraps the operands and writes their addition.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< typename LhsT, typename RhsT >
	auto operator+( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } + RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their subtraction.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< typename LhsT, typename RhsT >
	auto operator-( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } - RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their multiplication.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< typename LhsT, typename RhsT >
	auto operator*( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } *RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their division.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< typename LhsT, typename RhsT >
	auto operator/( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } / RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their modulo.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator%( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } % RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their left shift.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator<<( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } << RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their right shift.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator>>( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } >> RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their bitwise AND.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator&( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } & RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their bitwise OR.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator|( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } | RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their bitwise XOR.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< IntegerT LhsT, IntegerT RhsT >
	auto operator^( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } ^ RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their equality comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator==( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } == RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their inequality comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator!=( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } != RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their less than comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator<( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } < RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their less than or equal comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator<=( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } <= RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their greater than comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator>( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } > RhsT{ rhs };
	}

	/**
	*\brief
	*	Unwraps the operands and writes their greater than or equal comparison.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	template< ArithmeticT LhsT, ArithmeticT RhsT >
	auto operator>=( ReturnWrapperT< LhsT > const & lhs, ReturnWrapperT< RhsT > const & rhs )
	{
		return LhsT{ lhs } >= RhsT{ rhs };
	}
	/**@}*/
}

#include "ReturnWrapper.inl"

#endif
