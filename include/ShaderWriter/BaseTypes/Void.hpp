/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Void_H___
#define ___SDW_Void_H___
#pragma once

#include "ShaderWriter/Value.hpp"
#include "ShaderWriter/BaseTypes/ReturnWrapper.hpp"

namespace sdw
{
	/**
	*\brief
	*	Void value.
	*/
	struct Void
		: public Value
	{
		/**
		*\brief
		*	Default constructor, uses the current shader writer.
		*/
		SDW_API Void();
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
		SDW_API Void( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );
		/**
		*\brief
		*	Constructor from a returned void value, written as a simple statement.
		*\param[in] rhs
		*	The returned value.
		*/
		// Intently non explicit
		SDW_API Void( ReturnWrapperT< Void > const & rhs );

		SDW_INL_API ~Void()override = default;
		/**
		*\brief
		*	Move constructor.
		*\param[in] rhs
		*	The moved object.
		*/
		SDW_INL_API Void( Void && rhs ) = default;
		/**
		*\brief
		*	Copy constructor.
		*\param[in] rhs
		*	The copied object.
		*/
		SDW_INL_API Void( Void const & rhs ) = default;

		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The void type.
		*/
		SDW_API static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
	/**
	*\brief
	*	Void value returned by a function call.
	*/
	using RetVoid = ReturnWrapperT< Void >;
}

#endif
