/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Boolean_H___
#define ___SDW_Boolean_H___
#pragma once

#include "Void.hpp"

namespace sdw
{
	/**
	*\brief
	*	Boolean value.
	*/
	struct Boolean
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, Boolean );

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
		SDW_API Boolean( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
		/**
		*\brief
		*	Constructor from a C++ boolean literal.
		*\param[in] value
		*	The literal value.
		*/
		SDW_API explicit Boolean( bool value );
		/**
		*\brief
		*	Conversion constructor from a generic value.
		*\param[in] rhs
		*	The value.
		*/
		SDW_API explicit Boolean( Value rhs );

		/**
		*\brief
		*	Assigns a literal value to this one.
		*\param[in] rhs
		*	The literal value.
		*\return
		*	The assignment result.
		*/
		SDW_API ReturnWrapperT< Boolean > operator=( bool rhs );
		/**
		*\brief
		*	Logical NOT.
		*\return
		*	The negated value.
		*/
		SDW_API ReturnWrapperT< Boolean > operator!()const;
		/**
		*\brief
		*	Creates a condition expression from this value.
		*\return
		*	The expression.
		*/
		SDW_API expr::ExprPtr makeCondition()const;

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The boolean type.
		*/
		SDW_API static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};

	/**
	*\name
	*	Boolean operators.
	*\brief
	*	Writes the comparison or logical operation between lhs and rhs.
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
	*	Writes the equality comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The comparison result.
	*/
	SDW_API ReturnWrapperT< Boolean > operator==( Boolean const & lhs
		, Boolean const & rhs );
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
	SDW_API ReturnWrapperT< Boolean > operator!=( Boolean const & lhs
		, Boolean const & rhs );
	/**
	*\brief
	*	Writes the logical OR of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	SDW_API ReturnWrapperT< Boolean > operator||( Boolean const & lhs
		, Boolean const & rhs );
	/**
	*\brief
	*	Writes the logical AND of lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The operation result.
	*/
	SDW_API ReturnWrapperT< Boolean > operator&&( Boolean const & lhs
		, Boolean const & rhs );
	/**@}*/

	/**
	*\brief
	*	Writes a comparison expression between lhs and rhs.
	*\tparam RetT
	*	The result value type.
	*\tparam CreatorT
	*	The expression creator function type.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\param[in] creator
	*	The function creating the comparison expression.
	*\return
	*	The comparison result.
	*/
	template< typename RetT, typename LhsT, typename RhsT, typename CreatorT >
	inline ReturnWrapperT< RetT > writeComparator( LhsT const & lhs
		, RhsT const & rhs
		, CreatorT creator );
}

#include "Boolean.inl"

/**
*\brief
*	User defined literal creating a Boolean value.
*\param[in] value
*	The literal value, non zero meaning true.
*\return
*	The Boolean value.
*/
inline sdw::Boolean operator ""_b( unsigned long long value )
{
	return sdw::Boolean{ value != 0u };
}

#endif
