/*
See LICENSE file in root folder
*/
#ifndef ___SDW_NonUniform_H___
#define ___SDW_NonUniform_H___
#pragma once

#include "ShaderWriter/BaseTypes/Boolean.hpp"

namespace sdw
{
	/**
	*\brief
	*	Wraps a value which expression is flagged as non uniform.
	*\tparam ValueT
	*	The wrapped value type.
	*/
	template< typename ValueT >
	struct NonUniformT
		: public ValueT
	{
	private:
		NonUniformT( NonUniformT const & rhs ) = delete;
		NonUniformT & operator=( NonUniformT const & rhs ) = delete;
		NonUniformT & operator=( NonUniformT && rhs )noexcept = delete;

	public:
		/**
		*\brief
		*	Move constructor.
		*\param[in] rhs
		*	The moved object.
		*/
		NonUniformT( NonUniformT && rhs )noexcept = default;
		~NonUniformT()noexcept override = default;

		/**
		*\brief
		*	Constructor, flags the expression as non uniform.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The value's expression.
		*\param[in] enabled
		*	Tells if the value is enabled.
		*/
		NonUniformT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
		/**
		*\brief
		*	Constructor from a value, copied as is.
		*\param[in] rhs
		*	The value.
		*/
		explicit NonUniformT( ValueT const & rhs );

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	ValueT's type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};

	/**
	*\brief
	*	Tells if ValueT is a NonUniformT.
	*/
	template< typename ValueT >
	struct IsNonUniformT
		: std::false_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a NonUniformT, specialisation for NonUniformT.
	*/
	template< typename ValueT >
	struct IsNonUniformT< NonUniformT< ValueT > >
		: std::true_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a NonUniformT.
	*/
	template< typename ValueT >
	static bool constexpr isNonUniformV = IsNonUniformT< ValueT >::value;
}

#include "NonUniform.inl"

#endif
