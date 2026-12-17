/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeCombinedImage_H___
#define ___AST_TypeCombinedImage_H___
#pragma once

#include "TypeImage.hpp"
#include "TypeSampler.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Combined image and sampler type (Kind::eCombinedImage).
	*/
	class CombinedImage
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor, retrieves the image and sampler types from the cache.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] config
		*	The image configuration.
		*\param[in] isComparison
		*	Tells if the sampler is a comparison (depth) sampler.
		*/
		SDAST_API CombinedImage( TypesCache & typesCache
			, ImageConfiguration const & config
			, bool isComparison );

		/**
		*\brief
		*	Retrieves the image type.
		*\return
		*	The image type.
		*/
		ImagePtr getImageType()const
		{
			return m_imageType;
		}

		/**
		*\brief
		*	Retrieves the sampler type.
		*\return
		*	The sampler type.
		*/
		SamplerPtr getSamplerType()const
		{
			return m_samplerType;
		}

		/**
		*\brief
		*	Retrieves the image configuration.
		*\return
		*	The image type's configuration.
		*/
		ImageConfiguration getConfig()const
		{
			return m_imageType->getConfig();
		}

		/**
		*\brief
		*	Tells if the sampler is a comparison sampler.
		*\return
		*	\p true if the sampler type is a comparison one.
		*/
		bool isComparison()const
		{
			return m_samplerType->isComparison();
		}

	private:
		ImagePtr m_imageType;
		SamplerPtr m_samplerType;
	};
	using CombinedImagePtr = CombinedImage *;
}

#endif
