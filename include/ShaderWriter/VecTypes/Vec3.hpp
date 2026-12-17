/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Vec3_H___
#define ___SDW_Vec3_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec2.hpp"

namespace sdw
{
	/**
	*\brief
	*	3 components vector value.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Vec3T
		: public Value
	{
		SDW_DeclValue( , Vec3T );

		/**
		*\name
		*	Component and vector types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using Vec2Type = Vec2T< ValueT >; //!< The 2 components vector type.
		using Vec3Type = Vec3T< ValueT >; //!< The 3 components vector type.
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
		Vec3T( ShaderWriter & writer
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
		ReturnWrapperT< Vec3T< ValueT > > operator+=( Vec3T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator-=( Vec3T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator*=( Vec3T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator/=( Vec3T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the addition assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator+=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator-=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator*=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator/=( ValueT const & rhs );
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
		ReturnWrapperT< Vec3T< ValueT > > operator-()const;
		/**
		*\brief
		*	Writes the unary plus of this vector.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec3T< ValueT > > operator+()const;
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
		Writer_FirstSwizzle( Vec3Type, ValueType, x ) //!< The x swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, y ) //!< The y swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, z ) //!< The z swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, s ) //!< The s swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, t ) //!< The t swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, p ) //!< The p swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, r ) //!< The r swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec3Type, ValueType, g ) //!< The g swizzle (1 component). \return The swizzle result.
		Writer_LastSwizzle( Vec3Type, ValueType, b ) //!< The b swizzle (1 component). \return The swizzle result.
		Writer_FirstSwizzle( Vec3Type, Vec2Type, xy ) //!< The xy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, xz ) //!< The xz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, yx ) //!< The yx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, yz ) //!< The yz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, zx ) //!< The zx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, zy ) //!< The zy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, xx ) //!< The xx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, yy ) //!< The yy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, zz ) //!< The zz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, st ) //!< The st swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, sp ) //!< The sp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, ts ) //!< The ts swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, tp ) //!< The tp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, ps ) //!< The ps swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, pt ) //!< The pt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, ss ) //!< The ss swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, tt ) //!< The tt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, pp ) //!< The pp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, rg ) //!< The rg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, rb ) //!< The rb swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, gr ) //!< The gr swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, gb ) //!< The gb swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, br ) //!< The br swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, bg ) //!< The bg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, rr ) //!< The rr swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec2Type, gg ) //!< The gg swizzle (2 components). \return The swizzle result.
		Writer_LastSwizzle( Vec3Type, Vec2Type, bb ) //!< The bb swizzle (2 components). \return The swizzle result.
		Writer_FirstSwizzle( Vec3Type, Vec3Type, xyz ) //!< The xyz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, xzy ) //!< The xzy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, yxz ) //!< The yxz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, yzx ) //!< The yzx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, zxy ) //!< The zxy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, zyx ) //!< The zyx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, stp ) //!< The stp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, spt ) //!< The spt swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, tsp ) //!< The tsp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, tps ) //!< The tps swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, pst ) //!< The pst swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, pts ) //!< The pts swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, rgb ) //!< The rgb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, rbg ) //!< The rbg swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, grb ) //!< The grb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, gbr ) //!< The gbr swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec3Type, Vec3Type, brg ) //!< The brg swizzle (3 components). \return The swizzle result.
		Writer_LastSwizzle( Vec3Type, Vec3Type, bgr ) //!< The bgr swizzle (3 components). \return The swizzle result.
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
	ReturnWrapperT< Vec3T< Boolean > > operator==( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< Boolean > > operator!=( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< Boolean > > operator<( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< Boolean > > operator<=( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< Boolean > > operator>( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< Boolean > > operator>=( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< ValueT > > operator+( LhsT const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< ValueT > > operator+( Vec3T< ValueT > const & lhs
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
	ReturnWrapperT< Vec3T< ValueT > > operator+( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec3T< ValueT > > operator-( LhsT const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< ValueT > > operator-( Vec3T< ValueT > const & lhs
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
	ReturnWrapperT< Vec3T< ValueT > > operator-( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec3T< ValueT > > operator*( LhsT const & lhs
		, Vec3T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec3T< ValueT > > operator*( Vec3T< ValueT > const & lhs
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
	ReturnWrapperT< Vec3T< ValueT > > operator*( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec3T< ValueT > > operator/( Vec3T< ValueT > const & lhs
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
	ReturnWrapperT< Vec3T< ValueT > > operator/( Vec3T< ValueT > const & lhs
		, Vec3T< ValueT > const & rhs );
	/**@}*/
}

#include "Vec3.inl"

#endif
