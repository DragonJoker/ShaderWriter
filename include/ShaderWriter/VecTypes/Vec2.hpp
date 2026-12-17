/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Vec2_H___
#define ___SDW_Vec2_H___
#pragma once

#include "ShaderWriter/BaseTypes/Boolean.hpp"
#include "Swizzle.hpp"

namespace sdw
{
	/**
	*\brief
	*	2 components vector value.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Vec2T
		: public Value
	{
		SDW_DeclValue( , Vec2T );

		/**
		*\name
		*	Component and vector types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using Vec2Type = Vec2T< ValueT >; //!< The 2 components vector type.
		/**@}*/

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The vector's expression.
		*\param[in] enabled
		*	Tells if the vector is enabled.
		*/
		Vec2T( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\name
		*	Component access.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes an access to the vector component at the given index.
		*\tparam IndexT
		*	The index type.
		*\param[in] rhs
		*	The index.
		*\return
		*	The component.
		*/
		template< typename IndexT >
		ReturnWrapperT< ValueT > operator[]( IndexT const & rhs )const;
		/**
		*\brief
		*	Writes an access to the vector component at the given signed integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The component.
		*/
		ReturnWrapperT< ValueT > operator[]( int32_t offset )const;
		/**
		*\brief
		*	Writes an access to the vector component at the given unsigned integer index.
		*\param[in] offset
		*	The index.
		*\return
		*	The component.
		*/
		ReturnWrapperT< ValueT > operator[]( uint32_t offset )const;
		/**@}*/

		/**
		*\name
		*	Compound assignment operators.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes the addition assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator+=( Vec2T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator-=( Vec2T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator*=( Vec2T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator/=( Vec2T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the addition assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator+=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator-=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator*=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator/=( ValueT const & rhs );
		/**@}*/
		/**
		*\name
		*	Unary operators.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes the negation of this vector.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator-()const;
		/**
		*\brief
		*	Writes the unary plus of this vector.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec2T< ValueT > > operator+()const;
		/**@}*/

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The vector type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );

		/**
		*\name
		*	Swizzles.
		*/
		/**@{*/
		Writer_FirstSwizzle( Vec2Type, ValueType, x ) //!< The x swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec2Type, ValueType, y ) //!< The y swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec2Type, ValueType, s ) //!< The s swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec2Type, ValueType, t ) //!< The t swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec2Type, ValueType, r ) //!< The r swizzle (1 component). \return The swizzle result.
		Writer_LastSwizzle( Vec2Type, ValueType, g ) //!< The g swizzle (1 component). \return The swizzle result.
		Writer_FirstSwizzle( Vec2Type, Vec2Type, xy ) //!< The xy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, yx ) //!< The yx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, xx ) //!< The xx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, yy ) //!< The yy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, st ) //!< The st swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, ts ) //!< The ts swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, ss ) //!< The ss swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, tt ) //!< The tt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, rg ) //!< The rg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, gr ) //!< The gr swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec2Type, Vec2Type, rr ) //!< The rr swizzle (2 components). \return The swizzle result.
		Writer_LastSwizzle( Vec2Type, Vec2Type, gg ) //!< The gg swizzle (2 components). \return The swizzle result.
		/**@}*/
	};

	/**
	*\name
	*	Comparison operators.
	*/
	/**@{*/
	/**
	*\brief
	*	Writes the component wise equality comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator==( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the component wise inequality comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator!=( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the component wise less than comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator<( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the component wise less than or equal comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator<=( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the component wise greater than comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator>( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the component wise greater than or equal comparison between lhs and rhs.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The boolean vector holding the comparison results.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< Boolean > > operator>=( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**@}*/

	/**
	*\name
	*	Arithmetic operators.
	*/
	/**@{*/
	/**
	*\brief
	*	Writes the addition of a scalar and a vector.
	*\param[in] lhs
	*	The left hand operand, a scalar of the vector component type.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > LhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator+( LhsT const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the addition of a vector and a scalar.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand, a scalar of the vector component type.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > RhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator+( Vec2T< ValueT > const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the addition of a vector and a vector.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< ValueT > > operator+( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );

	/**
	*\brief
	*	Writes the subtraction of a scalar and a vector.
	*\param[in] lhs
	*	The left hand operand, a scalar of the vector component type.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > LhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator-( LhsT const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the subtraction of a vector and a scalar.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand, a scalar of the vector component type.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > RhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator-( Vec2T< ValueT > const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the subtraction of a vector and a vector.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< ValueT > > operator-( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );

	/**
	*\brief
	*	Writes the multiplication of a scalar by a vector.
	*\param[in] lhs
	*	The left hand operand, a scalar of the vector component type.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > LhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator*( LhsT const & lhs
		, Vec2T< ValueT > const & rhs );
	/**
	*\brief
	*	Writes the multiplication of a vector by a scalar.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand, a scalar of the vector component type.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > RhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator*( Vec2T< ValueT > const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the multiplication of a vector by a vector.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< ValueT > > operator*( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );

	/**
	*\brief
	*	Writes the division of a vector by a scalar.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand, a scalar of the vector component type.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT, VecCompatibleT< ValueT > RhsT >
	ReturnWrapperT< Vec2T< ValueT > > operator/( Vec2T< ValueT > const & lhs
		, RhsT const & rhs );
	/**
	*\brief
	*	Writes the division of a vector by a vector.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting vector.
	*/
	template< typename ValueT >
	ReturnWrapperT< Vec2T< ValueT > > operator/( Vec2T< ValueT > const & lhs
		, Vec2T< ValueT > const & rhs );
	/**@}*/
}

#include "Vec2.inl"

#endif
