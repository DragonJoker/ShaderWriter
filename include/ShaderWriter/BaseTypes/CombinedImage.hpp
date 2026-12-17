/*
See LICENSE file in root folder
*/
#ifndef ___SDW_CombinedImage_H___
#define ___SDW_CombinedImage_H___

#include "Image.hpp"

namespace sdw
{
	/**
	*\brief
	*	Format specific traits for combined image samplers.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT, typename Enable = void >
	struct CombinedImageFormatTraitsT;

	/**
	*\brief
	*	Coordinates and parameters types for combined image sampler functions, depending on the image dimensions.
	*\tparam DimT
	*	The image dimension.
	*\tparam ArrayedT
	*	Tells if the image is arrayed.
	*/
	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	struct CombinedImageCoordsGetterT;

	/**
	*\name
	*	Combined image sampler functions parameters types.
	*\brief
	*	Shortcuts to CombinedImageCoordsGetterT member types.
	*/
	/**@{*/
	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageQueryLodT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::QueryLodType;	//!< The coordinates type for lod queries.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageSampleT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::SampleType;	//!< The coordinates type for sampling functions.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageSampleProjT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::ProjType;	//!< The coordinates type for projective sampling functions.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageOffsetT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::OffsetType;	//!< The texel offset type.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageFetchT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::FetchType;	//!< The coordinates type for fetch functions.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageDerivativeT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::DerivativeType;	//!< The derivatives type for gradient sampling functions.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageGatherT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::GatherType;	//!< The coordinates type for gather functions.

	template< ast::type::ImageDim DimT
		, bool ArrayedT >
	using CombinedImageSizeT = typename CombinedImageCoordsGetterT< DimT, ArrayedT >::SizeType;	//!< The image size type.
	/**@}*/

	/**
	*\name
	*	Combined image sampler kinds.
	*\brief
	*	Tell if an image configuration matches a specific image kind.
	*/
	/**@{*/
	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is1dV = ( !DepthT ) && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::e1D );	//!< Tells if the configuration is a non depth, non arrayed 1D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is2dV = ( !DepthT ) && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::e2D );	//!< Tells if the configuration is a non depth, non arrayed 2D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is3dV = ( !DepthT ) && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::e3D );	//!< Tells if the configuration is a non depth, non arrayed 3D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr isBufferV = ( !DepthT ) && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::eBuffer );	//!< Tells if the configuration is a non depth, non arrayed buffer image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr isCubeV = ( !DepthT ) && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::eCube );	//!< Tells if the configuration is a non depth, non arrayed cube image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is1dArrayV = ( !DepthT ) && ArrayedT && ( DimT == ast::type::ImageDim::e1D );	//!< Tells if the configuration is a non depth, arrayed 1D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is2dArrayV = ( !DepthT ) && ArrayedT && ( DimT == ast::type::ImageDim::e2D );	//!< Tells if the configuration is a non depth, arrayed 2D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr isCubeArrayV = ( !DepthT ) && ArrayedT && ( DimT == ast::type::ImageDim::eCube );	//!< Tells if the configuration is a non depth, arrayed cube image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is1dShadowV = DepthT && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::e1D );	//!< Tells if the configuration is a depth, non arrayed 1D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is2dShadowV = DepthT && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::e2D );	//!< Tells if the configuration is a depth, non arrayed 2D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr isCubeShadowV = DepthT && ( !ArrayedT ) && ( DimT == ast::type::ImageDim::eCube );	//!< Tells if the configuration is a depth, non arrayed cube image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is1dArrayShadowV = DepthT && ArrayedT && ( DimT == ast::type::ImageDim::e1D );	//!< Tells if the configuration is a depth, arrayed 1D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr is2dArrayShadowV = DepthT && ArrayedT && ( DimT == ast::type::ImageDim::e2D );	//!< Tells if the configuration is a depth, arrayed 2D image.

	template< ast::type::ImageDim DimT
		, bool ArrayedT
		, bool DepthT >
	static bool constexpr isCubeArrayShadowV = DepthT && ArrayedT && ( DimT == ast::type::ImageDim::eCube );	//!< Tells if the configuration is a depth, arrayed cube image.
	/**@}*/

	/**
	*\brief
	*	Base class for combined image sampler values.
	*/
	struct CombinedImage
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, CombinedImage );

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
		SDW_API CombinedImage( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
	};

	/**
	*\brief
	*	Combined image and sampler functions, specialised per image configuration.
	*/
	namespace combinedSmplImg
	{
		/**
		*\brief
		*	Holds the combined image sampler functions available for a given image configuration.
		*	Specialised in CombinedImage.inl.
		*\tparam FormatT
		*	The image format.
		*\tparam DimT
		*	The image dimension.
		*\tparam ArrayedT
		*	Tells if the image is arrayed.
		*\tparam MsT
		*	Tells if the image is multisampled.
		*\tparam DepthT
		*	Tells if the image is a depth (shadow) image.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, bool DepthT
			, typename EnableT = void >
		struct CombinedImageFuncsT
			: public CombinedImage
		{
			SDW_DeclValue( , CombinedImageFuncsT );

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
			CombinedImageFuncsT( ShaderWriter & writer
				, expr::ExprPtr expr
				, bool enabled );
		};
	}

	/**
	*\brief
	*	Combined image sampler value.
	*\tparam FormatT
	*	The image format.
	*\tparam DimT
	*	The image dimension.
	*\tparam ArrayedT
	*	Tells if the image is arrayed.
	*\tparam MsT
	*	Tells if the image is multisampled.
	*\tparam DepthT
	*	Tells if the image is a depth (shadow) image.
	*/
	template< ast::type::ImageFormat FormatT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT
		, bool DepthT >
	struct CombinedImageT
		: public combinedSmplImg::CombinedImageFuncsT< FormatT, DimT, ArrayedT, MsT, DepthT >
	{
		SDW_DeclValue( , CombinedImageT );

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
		static constexpr bool Depth = DepthT;	//!< Tells if the image is a depth image.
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
		CombinedImageT( ShaderWriter & writer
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
		ReturnWrapperT< CombinedImageT > operator=( T const & rhs );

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
		*	The combined image sampler type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#include "CombinedImage.inl"

#endif
