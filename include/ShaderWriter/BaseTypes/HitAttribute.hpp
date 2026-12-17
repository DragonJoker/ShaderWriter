/*
See LICENSE file in root folder
*/
#ifndef ___SDW_HitAttribute_H___
#define ___SDW_HitAttribute_H___
#pragma once

#include "ShaderWriter/BaseTypes/Boolean.hpp"
#include "ShaderWriter/BaseTypes/Float.hpp"
#include "ShaderWriter/BaseTypes/UInt.hpp"
#include "ShaderWriter/BaseTypes/ReturnWrapper.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds the hit attribute informations, used to report intersections.
	*/
	struct HitAttribute
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The hit attribute expression.
		*\param[in] enabled
		*	Tells if the hit attribute is enabled.
		*/
		SDW_API HitAttribute( ShaderWriter & writer
			, expr::Expr const * expr
			, bool enabled );

		/**
		*\brief
		*	Reports an intersection, using this hit attribute.
		*\param[in] tHit
		*	The intersection distance.
		*\param[in] hitKind
		*	The hit kind.
		*\return
		*	The reportIntersection result.
		*/
		SDW_API ReturnWrapperT< Boolean > reportIntersection( Float const tHit
			, UInt32 const hitKind )const;

		/**
		*\name
		*	Accessors.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the shader writer.
		*\return
		*	The shader writer this hit attribute was created with.
		*/
		ShaderWriter * getWriter()const
		{
			return m_plWriter;
		}

		/**
		*\brief
		*	Retrieves the hit attribute expression.
		*\return
		*	The expression this hit attribute was created with.
		*/
		ast::expr::Expr const * getExpr()const
		{
			return m_plExpr;
		}

		/**
		*\brief
		*	Tells if the hit attribute is enabled.
		*\return
		*	The enabled status this hit attribute was created with.
		*/
		bool isEnabled()const
		{
			return m_plEnabled;
		}
		/**@}*/

	private:
		ShaderWriter * m_plWriter;
		expr::Expr const * m_plExpr;
		bool m_plEnabled;
	};

	/**
	*\brief
	*	Hit attribute value.
	*\tparam ValueT
	*	The data type.
	*/
	template< typename ValueT >
	struct HitAttributeT
		: public ValueT
	{
		SDW_DeclValue( , HitAttributeT );

		/**
		*\brief
		*	Constructor, registers the hit attribute variable, and declares its structure type, if any.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*/
		template< typename ... ParamsT >
		explicit HitAttributeT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The hit attribute's expression.
		*\param[in] enabled
		*	Tells if the hit attribute is enabled.
		*/
		HitAttributeT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Assigns the given value to this one.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment result.
		*/
		ReturnWrapperT< HitAttributeT > operator=( ValueT const & rhs );

		/**
		*\brief
		*	Creates the hit attribute type.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The hit attribute type.
		*/
		template< typename ... ParamsT >
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		/**
		*\brief
		*	Reports an intersection, using this hit attribute.
		*\param[in] tHit
		*	The intersection distance.
		*\param[in] hitKind
		*	The hit kind.
		*\return
		*	The reportIntersection result.
		*/
		ReturnWrapperT< Boolean > reportIntersection( Float tHit
			, UInt32 const & hitKind );

	private:
		HitAttribute m_internal;
	};

	/**
	*\brief
	*	Creates an expression from the given hit attribute.
	*\param[in] value
	*	The hit attribute.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( HitAttribute const & value );

	/**
	*\brief
	*	Creates an expression from the given hit attribute.
	*\param[in] value
	*	The hit attribute.
	*\return
	*	The expression.
	*/
	template< typename ValueT >
	expr::ExprPtr makeExpr( HitAttributeT< ValueT > const & value );
}

#include "HitAttribute.inl"

#endif
