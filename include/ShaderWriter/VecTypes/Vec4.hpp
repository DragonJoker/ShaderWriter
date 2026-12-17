/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Vec4_H___
#define ___SDW_Vec4_H___
#pragma once

#include "ShaderWriter/VecTypes/Vec3.hpp"

namespace sdw
{
	/**
	*\brief
	*	4 components vector value.
	*\tparam ValueT
	*	The component type.
	*/
	template< typename ValueT >
	struct Vec4T
		: public Value
	{
		SDW_DeclValue( , Vec4T );

		/**
		*\name
		*	Component and vector types.
		*/
		/**@{*/
		using ValueType = ValueT; //!< The component type.
		using Vec2Type = Vec2T< ValueT >; //!< The 2 components vector type.
		using Vec3Type = Vec3T< ValueT >; //!< The 3 components vector type.
		using Vec4Type = Vec4T< ValueT >; //!< The 4 components vector type.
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
		Vec4T( ShaderWriter & writer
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
		ReturnWrapperT< Vec4T< ValueT > > operator+=( Vec4T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator-=( Vec4T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator*=( Vec4T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a vector to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator/=( Vec4T< ValueT > const & rhs );
		/**
		*\brief
		*	Writes the addition assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator+=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the subtraction assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator-=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the multiplication assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator*=( ValueT const & rhs );
		/**
		*\brief
		*	Writes the division assignment of a scalar to this vector.
		*\param[in] rhs
		*	The right hand operand.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator/=( ValueT const & rhs );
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
		ReturnWrapperT< Vec4T< ValueT > > operator-()const;
		/**
		*\brief
		*	Writes the unary plus of this vector.
		*\return
		*	The operation result.
		*/
		ReturnWrapperT< Vec4T< ValueT > > operator+()const;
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
		Writer_FirstSwizzle( Vec4Type, ValueType, x ) //!< The x swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, y ) //!< The y swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, z ) //!< The z swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, w ) //!< The w swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, s ) //!< The s swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, t ) //!< The t swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, p ) //!< The p swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, q ) //!< The q swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, r ) //!< The r swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, g ) //!< The g swizzle (1 component). \return The swizzle result.
		Writer_Swizzle( Vec4Type, ValueType, b ) //!< The b swizzle (1 component). \return The swizzle result.
		Writer_LastSwizzle( Vec4Type, ValueType, a ) //!< The a swizzle (1 component). \return The swizzle result.
		Writer_FirstSwizzle( Vec4Type, Vec2Type, xy ) //!< The xy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, xz ) //!< The xz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, xw ) //!< The xw swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, yx ) //!< The yx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, yz ) //!< The yz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, yw ) //!< The yw swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, zx ) //!< The zx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, zy ) //!< The zy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, zw ) //!< The zw swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, wx ) //!< The wx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, wy ) //!< The wy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, wz ) //!< The wz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, xx ) //!< The xx swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, yy ) //!< The yy swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, zz ) //!< The zz swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ww ) //!< The ww swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, st ) //!< The st swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, sp ) //!< The sp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, sq ) //!< The sq swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ts ) //!< The ts swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, tp ) //!< The tp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, tq ) //!< The tq swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ps ) //!< The ps swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, pt ) //!< The pt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, pq ) //!< The pq swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, qs ) //!< The qs swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, qt ) //!< The qt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, qp ) //!< The qp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ss ) //!< The ss swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, tt ) //!< The tt swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, pp ) //!< The pp swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, qq ) //!< The qq swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, rg ) //!< The rg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, rb ) //!< The rb swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ra ) //!< The ra swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, gr ) //!< The gr swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, gb ) //!< The gb swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ga ) //!< The ga swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, br ) //!< The br swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, bg ) //!< The bg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ba ) //!< The ba swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ar ) //!< The ar swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ag ) //!< The ag swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, ab ) //!< The ab swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, rr ) //!< The rr swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, gg ) //!< The gg swizzle (2 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec2Type, bb ) //!< The bb swizzle (2 components). \return The swizzle result.
		Writer_LastSwizzle( Vec4Type, Vec2Type, aa ) //!< The aa swizzle (2 components). \return The swizzle result.
		Writer_FirstSwizzle( Vec4Type, Vec3Type, xyz ) //!< The xyz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xyw ) //!< The xyw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xzy ) //!< The xzy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xzw ) //!< The xzw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xwy ) //!< The xwy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xwz ) //!< The xwz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, yxz ) //!< The yxz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, yxw ) //!< The yxw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, yzx ) //!< The yzx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, yzw ) //!< The yzw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, ywx ) //!< The ywx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, ywz ) //!< The ywz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zxy ) //!< The zxy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zxw ) //!< The zxw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zyx ) //!< The zyx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zyw ) //!< The zyw swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zwx ) //!< The zwx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zwy ) //!< The zwy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wxy ) //!< The wxy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wxz ) //!< The wxz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wyx ) //!< The wyx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wyz ) //!< The wyz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wzx ) //!< The wzx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, wzy ) //!< The wzy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, xxx ) //!< The xxx swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, yyy ) //!< The yyy swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, zzz ) //!< The zzz swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, www ) //!< The www swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, stp ) //!< The stp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, stq ) //!< The stq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, spt ) //!< The spt swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, spq ) //!< The spq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, sqt ) //!< The sqt swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, sqp ) //!< The sqp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tsp ) //!< The tsp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tsq ) //!< The tsq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tps ) //!< The tps swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tpq ) //!< The tpq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tqs ) //!< The tqs swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, tqp ) //!< The tqp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, pst ) //!< The pst swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, psq ) //!< The psq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, pts ) //!< The pts swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, ptq ) //!< The ptq swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, pqs ) //!< The pqs swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, pqt ) //!< The pqt swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qst ) //!< The qst swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qsp ) //!< The qsp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qts ) //!< The qts swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qtp ) //!< The qtp swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qps ) //!< The qps swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, qpt ) //!< The qpt swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rgb ) //!< The rgb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rga ) //!< The rga swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rbg ) //!< The rbg swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rba ) //!< The rba swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rag ) //!< The rag swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, rab ) //!< The rab swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, grb ) //!< The grb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, gra ) //!< The gra swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, gbr ) //!< The gbr swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, gba ) //!< The gba swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, gar ) //!< The gar swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, gab ) //!< The gab swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, brg ) //!< The brg swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, bra ) //!< The bra swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, bgr ) //!< The bgr swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, bga ) //!< The bga swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, bar ) //!< The bar swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, bag ) //!< The bag swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, arg ) //!< The arg swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, arb ) //!< The arb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, agr ) //!< The agr swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, agb ) //!< The agb swizzle (3 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec3Type, abr ) //!< The abr swizzle (3 components). \return The swizzle result.
		Writer_LastSwizzle( Vec4Type, Vec3Type, abg ) //!< The abg swizzle (3 components). \return The swizzle result.
		Writer_FirstSwizzle( Vec4Type, Vec4Type, xyzw ) //!< The xyzw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xyxy ) //!< The xyxy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xxyy ) //!< The xxyy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xxzz ) //!< The xxzz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xyww ) //!< The xyww swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xywz ) //!< The xywz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xzyw ) //!< The xzyw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xzwy ) //!< The xzwy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xwyz ) //!< The xwyz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, xwzy ) //!< The xwzy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, yxzw ) //!< The yxzw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, yxwz ) //!< The yxwz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, yzxw ) //!< The yzxw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, yzwx ) //!< The yzwx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, ywxz ) //!< The ywxz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, ywzx ) //!< The ywzx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zxyw ) //!< The zxyw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zxwy ) //!< The zxwy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zyxw ) //!< The zyxw swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zywx ) //!< The zywx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zwxy ) //!< The zwxy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, zwyx ) //!< The zwyx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wxyz ) //!< The wxyz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wxzy ) //!< The wxzy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wyxz ) //!< The wyxz swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wyzx ) //!< The wyzx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wzxy ) //!< The wzxy swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, wzyx ) //!< The wzyx swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, stpq ) //!< The stpq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, stqq ) //!< The stqq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, stqp ) //!< The stqp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, sptq ) //!< The sptq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, spqt ) //!< The spqt swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, sqtp ) //!< The sqtp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, sqpt ) //!< The sqpt swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tspq ) //!< The tspq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tsqp ) //!< The tsqp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tpsq ) //!< The tpsq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tpqs ) //!< The tpqs swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tqsp ) //!< The tqsp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, tqps ) //!< The tqps swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, pstq ) //!< The pstq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, psqt ) //!< The psqt swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, ptsq ) //!< The ptsq swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, ptqs ) //!< The ptqs swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, pqst ) //!< The pqst swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, pqts ) //!< The pqts swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qstp ) //!< The qstp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qspt ) //!< The qspt swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qtsp ) //!< The qtsp swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qtps ) //!< The qtps swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qpst ) //!< The qpst swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, qpts ) //!< The qpts swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, rgba ) //!< The rgba swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, rgab ) //!< The rgab swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, rbga ) //!< The rbga swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, rbag ) //!< The rbag swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, ragb ) //!< The ragb swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, rabg ) //!< The rabg swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, grba ) //!< The grba swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, grab ) //!< The grab swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, gbra ) //!< The gbra swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, gbar ) //!< The gbar swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, garb ) //!< The garb swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, gabr ) //!< The gabr swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, brga ) //!< The brga swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, brag ) //!< The brag swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, bgra ) //!< The bgra swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, bgar ) //!< The bgar swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, barg ) //!< The barg swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, bagr ) //!< The bagr swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, argb ) //!< The argb swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, arbg ) //!< The arbg swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, agrb ) //!< The agrb swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, agbr ) //!< The agbr swizzle (4 components). \return The swizzle result.
		Writer_Swizzle( Vec4Type, Vec4Type, abrg ) //!< The abrg swizzle (4 components). \return The swizzle result.
		Writer_LastSwizzle( Vec4Type, Vec4Type, abgr ) //!< The abgr swizzle (4 components). \return The swizzle result.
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
	ReturnWrapperT< Vec4T< Boolean > > operator==( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< Boolean > > operator!=( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< Boolean > > operator<( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< Boolean > > operator<=( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< Boolean > > operator>( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< Boolean > > operator>=( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< ValueT > > operator+( LhsT const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< ValueT > > operator+( Vec4T< ValueT > const & lhs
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
	ReturnWrapperT< Vec4T< ValueT > > operator+( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec4T< ValueT > > operator-( LhsT const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< ValueT > > operator-( Vec4T< ValueT > const & lhs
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
	ReturnWrapperT< Vec4T< ValueT > > operator-( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec4T< ValueT > > operator*( LhsT const & lhs
		, Vec4T< ValueT > const & rhs );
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
	ReturnWrapperT< Vec4T< ValueT > > operator*( Vec4T< ValueT > const & lhs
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
	ReturnWrapperT< Vec4T< ValueT > > operator*( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );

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
	ReturnWrapperT< Vec4T< ValueT > > operator/( Vec4T< ValueT > const & lhs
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
	ReturnWrapperT< Vec4T< ValueT > > operator/( Vec4T< ValueT > const & lhs
		, Vec4T< ValueT > const & rhs );
	/**@}*/
}

#include "Vec4.inl"

#endif
