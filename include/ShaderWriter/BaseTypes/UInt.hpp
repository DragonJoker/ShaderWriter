/*
See LICENSE file in root folder
*/
#ifndef ___SDW_UInt_H___
#define ___SDW_UInt_H___
#pragma once

#include "ShaderWriter/BaseTypes/IntegerValue.hpp"

/**
*\name
*	Unsigned integer literals.
*\brief
*	User defined literals creating unsigned integer values.
*\param[in] value
*	The literal value.
*\return
*	The integer value.
*/
/**@{*/
/**
*\brief
*	Creates a 8 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 8 bits unsigned integer value.
*/
inline sdw::UInt8 operator ""_u8( unsigned long long value )
{
	return sdw::UInt8{ uint8_t( value ) };
}

/**
*\brief
*	Creates a 16 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 16 bits unsigned integer value.
*/
inline sdw::UInt16 operator ""_u16( unsigned long long value )
{
	return sdw::UInt16{ uint16_t( value ) };
}

/**
*\brief
*	Creates a 32 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 32 bits unsigned integer value.
*/
inline sdw::UInt32 operator ""_u32( unsigned long long value )
{
	return sdw::UInt32{ uint32_t( value ) };
}

/**
*\brief
*	Creates a 64 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 64 bits unsigned integer value.
*/
inline sdw::UInt64 operator ""_u64( unsigned long long value )
{
	return sdw::UInt64{ uint64_t( value ) };
}

/**
*\brief
*	Creates a 32 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 32 bits unsigned integer value.
*/
inline sdw::UInt32 operator ""_u( unsigned long long value )
{
	return sdw::UInt32{ uint32_t( value ) };
}

/**
*\brief
*	Creates a 64 bits unsigned integer value from a literal.
*\param[in] value
*	The literal value.
*\return
*	The 64 bits unsigned integer value.
*/
inline sdw::UInt64 operator ""_ull( unsigned long long value )
{
	return sdw::UInt64{ uint64_t( value ) };
}
/**@}*/

#endif
