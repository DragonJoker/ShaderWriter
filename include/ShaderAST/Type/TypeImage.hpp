/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeImage_H___
#define ___AST_TypeImage_H___
#pragma once

#include "Type.hpp"
#include "ImageConfiguration.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Image type (Kind::eImage), described by an ImageConfiguration.
	*/
	class Image
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] config
		*	The image configuration.
		*/
		SDAST_API Image( TypesCache & typesCache
			, ImageConfiguration config );

		/**
		*\brief
		*	Retrieves the image configuration.
		*\return
		*	The configuration.
		*/
		ImageConfiguration const & getConfig()const
		{
			return m_config;
		}

	private:
		ImageConfiguration m_config;
	};
	using ImagePtr = Image *;
}

#endif
