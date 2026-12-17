/*
See LICENSE file in root folder
*/
#ifndef ___SDW_SampledImage_H___
#define ___SDW_SampledImage_H___

#include "Image.hpp"

namespace sdw
{
	/**
	*\brief
	*	Base class for sampled image values (images used with separate samplers).
	*/
	struct SampledImage
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, SampledImage );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The image's expression.
		*\param[in] enabled
		*	Tells if the image is enabled.
		*/
		SDW_API SampledImage( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
	};

	/**
	*\brief
	*	Sampled image value.
	*\tparam FormatT
	*	The image format.
	*\tparam DimT
	*	The image dimension.
	*\tparam ArrayedT
	*	Tells if the image is arrayed.
	*\tparam MsT
	*	Tells if the image is multisampled.
	*/
	template< ast::type::ImageFormat FormatT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT >
	struct SampledImageT
		: public SampledImage
	{
		SDW_DeclValue( , SampledImageT );

		/**
		*\name
		*	Image configuration.
		*\brief
		*	The template parameters values.
		*/
		/**@{*/
		static constexpr ast::type::ImageFormat Format = FormatT;	//!< The image format.
		static constexpr ast::type::ImageDim Dim = DimT;	//!< The image dimension.
		static constexpr bool Arrayed = ArrayedT;	//!< Tells if the image is arrayed.
		static constexpr bool Ms = MsT;	//!< Tells if the image is multisampled.
		/**@}*/

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The image's expression.
		*\param[in] enabled
		*	Tells if the image is enabled.
		*/
		SampledImageT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\brief
		*	Assigns the given value to this one.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment result.
		*/
		template< typename T >
		ReturnWrapperT< SampledImageT > operator=( T const & rhs );

		/**
		*\brief
		*	Creates the image configuration from the template parameters.
		*\return
		*	The image configuration.
		*/
		static ast::type::ImageConfiguration makeConfig();
		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The sampled image type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#include "SampledImage.inl"

#endif
