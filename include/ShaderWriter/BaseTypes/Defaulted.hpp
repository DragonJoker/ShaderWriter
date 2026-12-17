/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Defaulted_H___
#define ___SDW_Defaulted_H___
#pragma once

#include "ShaderWriter/BaseTypes/ReturnWrapper.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds a value and a default value, the latter being used when the former is disabled.
	*\tparam ValueT
	*	The value type.
	*/
	template< typename ValueT >
	struct DefaultedT
		: ValueT
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] value
		*	The value.
		*\param[in] def
		*	The default value, used when value is disabled.
		*/
		DefaultedT( ValueT const & value
			, ValueT def )
			: ValueT{ findWriterMandat( value, def ), makeExpr( value ), true }
			, m_default{ std::move( def ) }
			, m_wasEnabled{ value.isEnabled() }
		{
		}

		/**
		*\name
		*	Assignment operators.
		*\brief
		*	Assigns rhs to the value, only if the value was enabled.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		/**@{*/
		/**
		*\brief
		*	Assigns rhs to the value, only if the value was enabled.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		DefaultedT & operator=( ReturnWrapperT< ValueT > const & rhs )
		{
			if ( m_wasEnabled )
			{
				ValueT::operator=( rhs );
			}

			return *this;
		}

		/**
		*\brief
		*	Assigns rhs to the value, only if the value was enabled.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	A reference to this object.
		*/
		DefaultedT & operator=( ValueT const & rhs )
		{
			if ( m_wasEnabled )
			{
				ValueT::operator=( rhs );
			}

			return *this;
		}
		/**@}*/

		/**
		*\brief
		*	Accesses the value.
		*\return
		*	The value.
		*/
		ValueT & operator*()
		{
			return value();
		}

		/**
		*\brief
		*	Conversion operator.
		*\return
		*	The value if it was enabled, the default value otherwise.
		*/
		operator ValueT()const
		{
			return value();
		}

		/**
		*\brief
		*	Tells if the value was enabled.
		*\return
		*	true if the value was enabled.
		*/
		operator bool()const
		{
			return m_wasEnabled;
		}

		/**
		*\brief
		*	Retrieves the default value.
		*\return
		*	The default value.
		*/
		ValueT const & getDefault()const
		{
			return m_default;
		}

		/**
		*\brief
		*	Retrieves the value.
		*\return
		*	The value.
		*/
		ValueT const & getValue()const
		{
			return *this;
		}

		/**
		*\brief
		*	Retrieves the expression.
		*\return
		*	The value's expression if it was enabled, the default value's expression otherwise.
		*/
		expr::Expr const * getExpr()const override
		{
			return m_wasEnabled
				? ValueT::getExpr()
				: m_default.getExpr();
		}

	private:
		ValueT const & value()const
		{
			return m_wasEnabled
				? *this
				: m_default;
		}

		ValueT & value()
		{
			return *this;
		}

	private:
		ValueT m_default;
		bool m_wasEnabled;
	};

	/**
	*\brief
	*	Tells if ValueT is a DefaultedT.
	*/
	template< typename ValueT >
	struct IsDefaultedT
		: std::false_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a DefaultedT, specialisation for DefaultedT.
	*/
	template< typename ValueT >
	struct IsDefaultedT< DefaultedT< ValueT > >
		: std::true_type
	{
	};

	/**
	*\brief
	*	Tells if ValueT is a DefaultedT.
	*/
	template< typename ValueT >
	static bool constexpr isDefaultedV = IsDefaultedT< ValueT >::value;
}

#endif
