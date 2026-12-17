/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Double_H___
#define ___SDW_Double_H___
#pragma once

#include "ShaderWriter/BaseTypes/ArithmeticValue.hpp"

/**
*\brief
*	User defined literal creating a Double value.
*\param[in] value
*	The literal value.
*\return
*	The Double value.
*/
inline sdw::Double operator ""_d( long double value )
{
	return sdw::Double{ double( value ) };
}

#endif
