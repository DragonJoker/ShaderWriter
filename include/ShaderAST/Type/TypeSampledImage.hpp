/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeSampledImage_H___
#define ___AST_TypeSampledImage_H___
#pragma once

#include "TypeImage.hpp"

#include <optional>
#include <vector>

namespace ast::expr
{
	class CompositeConstruct;
}

namespace ast::type
{
	/**
	*\brief
	*	Sampled image type (Kind::eSampledImage), an image type with optional depth comparison information.
	*/
	class SampledImage
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor, retrieves the image type from the cache.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] config
		*	The image configuration.
		*\param[in] comparison
		*	Tells if the image is used with comparison (depth) samplers.
		*/
		SDAST_API SampledImage( TypesCache & typesCache
			, ImageConfiguration const & config
			, Trinary comparison = Trinary::eDontCare );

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
		*	Retrieves the image configuration.
		*\return
		*	The image type's configuration.
		*/
		ImageConfiguration const & getConfig()const
		{
			return m_imageType->getConfig();
		}

		/**
		*\brief
		*	Retrieves the depth (comparison) status.
		*\return
		*	The depth status.
		*/
		Trinary getDepth()const
		{
			return m_depth;
		}

		/**
		*\brief
		*	Updates the depth status from a sampler usage.
		*\remarks
		*	If the sampler comparison status contradicts the current depth status, the latter becomes Trinary::eDontCare.
		*\param[in] comparison
		*	The comparison status of the sampler used with this image.
		*/
		void updateComparison( bool comparison )
		{
			if ( ( Trinary::eTrue == m_depth && !comparison )
				|| ( Trinary::eFalse == m_depth && comparison ) )
			{
				m_depth = Trinary::eDontCare;
			}
		}

	private:
		ImagePtr m_imageType;
		Trinary m_depth;
	};
	using SampledImagePtr = SampledImage *;//!< Pointer to a SampledImage.
}

#endif
