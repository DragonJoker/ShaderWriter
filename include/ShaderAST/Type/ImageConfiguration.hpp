/*
See LICENSE file in root folder
*/
#ifndef ___AST_ImageConfiguration_H___
#define ___AST_ImageConfiguration_H___
#pragma once

#include "Type.hpp"

/**
*\file
*	Image configuration types, traits and the image type macros.
*/

namespace ast::type
{
	/**
	*\brief
	*	Three states boolean.
	*/
	enum class Trinary
		: uint8_t
	{
		eFalse,
		eTrue,
		eDontCare,//!< Undetermined, or doesn't matter.
		eCount,
		eMin = eFalse,
		eMax = eDontCare,
	};

	/**
	*\brief
	*	Image access mode.
	*/
	enum class AccessKind
		: uint8_t
	{
		eRead,
		eWrite,
		eReadWrite,
		eCount,
		eMin = eRead,
		eMax = eReadWrite,
	};

	/**
	*\brief
	*	Image dimensionality.
	*/
	enum class ImageDim
		: uint8_t
	{
		e1D,
		e2D,
		e3D,
		eCube,
		eBuffer,
		eCount,
		eMin = e1D,
		eMax = eBuffer,
	};

	/**
	*\brief
	*	Image texel formats.
	*\remarks
	*	The typeless formats are float formats without a specified texel size.
	*/
	enum class ImageFormat
		: uint8_t
	{
		eRgbaTypeless,
		eRgTypeless,
		eRTypeless,
		eRgba32f,
		eRgba16f,
		eRg32f,
		eRg16f,
		eR32f,
		eR16f,
		eR11fG11fB10f,
		eRgba32i,
		eRgba16i,
		eRgba8i,
		eRg32i,
		eRg16i,
		eRg8i,
		eR32i,
		eR16i,
		eR8i,
		eRgba32u,
		eRgba16u,
		eRgba8u,
		eRg32u,
		eRg16u,
		eRg8u,
		eR32u,
		eR16u,
		eR8u,
		eRgb10A2u,
		eRgba16Snorm,
		eRgba8Snorm,
		eRg16Snorm,
		eRg8Snorm,
		eR16Snorm,
		eR8Snorm,
		eRgba16Unorm,
		eRgba8Unorm,
		eRg16Unorm,
		eRg8Unorm,
		eR16Unorm,
		eR8Unorm,
		eRgb10A2Unorm,
		eCount,
		eMin = eRgbaTypeless,
		eMax = eR8u,
	};

	/**
	*\brief
	*	Traits giving the types associated to an image format, specialised for each format in ImageConfiguration.inl.
	*\remarks
	*	Specialisations define SampledBaseType (the scalar sampled kind), SampledType (the kind returned when sampling) and TexelType (the texel kind).
	*\tparam FormatT
	*	The image format.
	*/
	template< ImageFormat FormatT >
	struct ImageFormatTraits;

	/**
	*\brief
	*	The scalar sampled kind of an image format.
	*\tparam FormatT
	*	The image format.
	*/
	template< ImageFormat FormatT >
	static Kind constexpr sampledBaseTypeT = ImageFormatTraits< FormatT >::SampledBaseType;
	/**
	*\brief
	*	The kind returned when sampling an image of the given format.
	*\tparam FormatT
	*	The image format.
	*/
	template< ImageFormat FormatT >
	static Kind constexpr sampledTypeT = ImageFormatTraits< FormatT >::SampledType;
	/**
	*\brief
	*	The texel kind of an image format.
	*\tparam FormatT
	*	The image format.
	*/
	template< ImageFormat FormatT >
	static Kind constexpr texelTypeT = ImageFormatTraits< FormatT >::TexelType;

	/**
	*\brief
	*	Tells if an image format is a floating point format (including normalised and typeless formats).
	*\param[in] format
	*	The image format.
	*\return
	*	\p true for a floating point format.
	*/
	constexpr bool isFloatFormat( ImageFormat format )noexcept
	{
		return format == ImageFormat::eRgbaTypeless
			|| format == ImageFormat::eRgTypeless
			|| format == ImageFormat::eRTypeless
			|| format == ImageFormat::eRgba32f
			|| format == ImageFormat::eRgba16f
			|| format == ImageFormat::eRg32f
			|| format == ImageFormat::eRg16f
			|| format == ImageFormat::eR32f
			|| format == ImageFormat::eR16f
			|| format == ImageFormat::eR11fG11fB10f
			|| format == ImageFormat::eRgba16Snorm
			|| format == ImageFormat::eRgba8Snorm
			|| format == ImageFormat::eRg16Snorm
			|| format == ImageFormat::eRg8Snorm
			|| format == ImageFormat::eR16Snorm
			|| format == ImageFormat::eR8Snorm
			|| format == ImageFormat::eRgba16Unorm
			|| format == ImageFormat::eRgba8Unorm
			|| format == ImageFormat::eRg16Unorm
			|| format == ImageFormat::eRg8Unorm
			|| format == ImageFormat::eR16Unorm
			|| format == ImageFormat::eR8Unorm
			|| format == ImageFormat::eRgb10A2Unorm;
	}

	/**
	*\brief
	*	Tells if an image format is a signed integer format.
	*\param[in] format
	*	The image format.
	*\return
	*	\p true for a signed integer format.
	*/
	constexpr bool isSIntFormat( ImageFormat format )noexcept
	{
		return format == ImageFormat::eRgba32i
			|| format == ImageFormat::eRgba16i
			|| format == ImageFormat::eRgba8i
			|| format == ImageFormat::eRg32i
			|| format == ImageFormat::eRg16i
			|| format == ImageFormat::eRg8i
			|| format == ImageFormat::eR32i
			|| format == ImageFormat::eR16i
			|| format == ImageFormat::eR8i;
	}

	/**
	*\brief
	*	Tells if an image format is an unsigned integer format.
	*\param[in] format
	*	The image format.
	*\return
	*	\p true for an unsigned integer format.
	*/
	constexpr bool isUIntFormat( ImageFormat format )noexcept
	{
		return format == ImageFormat::eRgba32u
			|| format == ImageFormat::eRgba16u
			|| format == ImageFormat::eRgba8u
			|| format == ImageFormat::eRg32u
			|| format == ImageFormat::eRg16u
			|| format == ImageFormat::eRg8u
			|| format == ImageFormat::eR32u
			|| format == ImageFormat::eR16u
			|| format == ImageFormat::eR8u
			|| format == ImageFormat::eRgb10A2u;
	}

	/**
	*\brief
	*	Tells if an image format supports float atomic operations.
	*\param[in] format
	*	The image format.
	*\return
	*	\p true for ImageFormat::eR32f.
	*/
	constexpr bool isAtomicFloatFormat( ImageFormat format )noexcept
	{
		return format == ImageFormat::eR32f;
	}

	/**
	*\brief
	*	Tells if an image format is a single component 32 bits integer format.
	*\param[in] format
	*	The image format.
	*\return
	*	\p true for ImageFormat::eR32i and ImageFormat::eR32u.
	*/
	constexpr bool isSingleInt32Format( ImageFormat format )noexcept
	{
		return format == ImageFormat::eR32i
			|| format == ImageFormat::eR32u;
	}

	/**
	*\brief
	*	Describes an image type.
	*/
	struct ImageConfiguration
	{
		/**
		*\brief
		*	Constructor.
		*\remarks
		*	Asserts that \p sampledType is compatible with \p format.
		*\param[in] sampledType
		*	The sampled kind.
		*\param[in] dimension
		*	The image dimensionality.
		*\param[in] format
		*	The image format.
		*\param[in] isSampled
		*	Tells if the image is used with a sampler.
		*\param[in] isArrayed
		*	Tells if the image is an array image.
		*\param[in] isMS
		*	Tells if the image is multisampled.
		*\param[in] accessKind
		*	The image access mode.
		*/
		SDAST_API explicit ImageConfiguration( type::Kind sampledType = type::Kind::eFloat
			, ImageDim dimension = ImageDim::e1D
			, ImageFormat format = ImageFormat::eRgbaTypeless
			, Trinary isSampled = Trinary::eFalse
			, bool isArrayed = false
			, bool isMS = false
			, AccessKind accessKind = AccessKind::eRead )noexcept;

		type::Kind sampledType;//!< The sampled kind.
		ImageDim dimension;//!< The image dimensionality.
		ImageFormat format;//!< The image format.
		Trinary isSampled;//!< Tells if the image is used with a sampler.
		bool isArrayed;//!< Tells if the image is an array image.
		bool isMS;//!< Tells if the image is multisampled.
		AccessKind accessKind;//!< The image access mode.
	};

	/**
	*\brief
	*	Computes the hash of an image configuration.
	*\remarks
	*	The sampled kind is not part of the hash.
	*\param[in] config
	*	The image configuration.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( type::ImageConfiguration const & config )noexcept;
	/**
	*\brief
	*	Computes the hash of an image configuration and a comparison status.
	*\param[in] config
	*	The image configuration.
	*\param[in] isComparison
	*	The comparison status.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( type::ImageConfiguration const & config
		, bool isComparison )noexcept;

	/**
	*\brief
	*	Builds an image configuration from compile time parameters.
	*\remarks
	*	The sampled kind is ImageFormatTraits< FormatT >::SampledBaseType.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access mode.
	*\tparam DimT
	*	The image dimensionality.
	*\tparam ArrayedT
	*	Tells if the image is an array image.
	*\tparam MsT
	*	Tells if the image is multisampled.
	*\param[in] sampled
	*	Tells if the image is used with a sampler.
	*\return
	*	The image configuration.
	*/
	template< ImageFormat FormatT
		, AccessKind AccessT
		, ImageDim DimT
		, bool ArrayedT
		, bool MsT >
	inline ImageConfiguration makeConfig( bool sampled )noexcept;
}

/**
*\name
*	Image configuration template arguments shortcuts.
*\remarks
*	These macros expand to template argument lists describing an image (as used with makeConfig, or the ShaderWriter image declaration functions).
*	<br>Naming scheme: [access][component]Img[dimension][format].
*	<ul>
*	<li>access: none (no access argument, used for sampled/combined images), R (read), W (write), RW (read/write); when present, an ast::type::AccessKind argument is inserted after the format.</li>
*	<li>component: none (typeless float formats), F (float), I (signed integer), U (unsigned integer).</li>
*	<li>dimension: 1D, 2D, 3D, Cube, Buffer, 1DArray, 2DArray, CubeArray, 2DMS, 2DMSArray, expanding to the ast::type::ImageDim, arrayed and multisampled arguments.</li>
*	<li>format: the components and their size (e.g. Rgba32, Rg16Snorm), expanding to the ast::type::ImageFormat argument.</li>
*	</ul>
*	The *Base macros only hold the dimension, arrayed and multisampled arguments.
*	The F*Shadow* macros append a \p true argument, for depth comparison images.
*/
/**@{*/
#define Img1DBase ast::type::ImageDim::e1D, false, false	//!< 1D image: dimension, arrayed and multisampled arguments.
#define Img2DBase ast::type::ImageDim::e2D, false, false	//!< 2D image: dimension, arrayed and multisampled arguments.
#define Img3DBase ast::type::ImageDim::e3D, false, false	//!< 3D image: dimension, arrayed and multisampled arguments.
#define ImgCubeBase ast::type::ImageDim::eCube, false, false	//!< Cube image: dimension, arrayed and multisampled arguments.
#define ImgBufferBase ast::type::ImageDim::eBuffer, false, false	//!< Buffer image: dimension, arrayed and multisampled arguments.
#define Img1DArrayBase ast::type::ImageDim::e1D, true, false	//!< 1D array image: dimension, arrayed and multisampled arguments.
#define Img2DArrayBase ast::type::ImageDim::e2D, true, false	//!< 2D array image: dimension, arrayed and multisampled arguments.
#define ImgCubeArrayBase ast::type::ImageDim::eCube, true, false	//!< Cube array image: dimension, arrayed and multisampled arguments.
#define Img2DMSBase ast::type::ImageDim::e2D, false, true	//!< 2D multisampled image: dimension, arrayed and multisampled arguments.
#define Img2DMSArrayBase ast::type::ImageDim::e2D, true, true	//!< 2D multisampled array image: dimension, arrayed and multisampled arguments.

#define Img1D Img1DBase	//!< 1D image: dimension, arrayed and multisampled arguments.
#define Img2D Img2DBase	//!< 2D image: dimension, arrayed and multisampled arguments.
#define Img3D Img3DBase	//!< 3D image: dimension, arrayed and multisampled arguments.
#define ImgCube ImgCubeBase	//!< Cube image: dimension, arrayed and multisampled arguments.
#define ImgBuffer ImgBufferBase	//!< Buffer image: dimension, arrayed and multisampled arguments.
#define Img1DArray Img1DArrayBase	//!< 1D array image: dimension, arrayed and multisampled arguments.
#define Img2DArray Img2DArrayBase	//!< 2D array image: dimension, arrayed and multisampled arguments.
#define ImgCubeArray ImgCubeArrayBase	//!< Cube array image: dimension, arrayed and multisampled arguments.
#define Img2DMS Img2DMSBase	//!< 2D multisampled image: dimension, arrayed and multisampled arguments.
#define Img2DMSArray Img2DMSArrayBase	//!< 2D multisampled array image: dimension, arrayed and multisampled arguments.

#define Img1DRgba ast::type::ImageFormat::eRgbaTypeless, Img1D	//!< 1D image, RgbaTypeless format.
#define Img2DRgba ast::type::ImageFormat::eRgbaTypeless, Img2D	//!< 2D image, RgbaTypeless format.
#define Img3DRgba ast::type::ImageFormat::eRgbaTypeless, Img3D	//!< 3D image, RgbaTypeless format.
#define ImgCubeRgba ast::type::ImageFormat::eRgbaTypeless, ImgCube	//!< Cube image, RgbaTypeless format.
#define ImgBufferRgba ast::type::ImageFormat::eRgbaTypeless, ImgBuffer	//!< Buffer image, RgbaTypeless format.
#define Img1DArrayRgba ast::type::ImageFormat::eRgbaTypeless, Img1DArray	//!< 1D array image, RgbaTypeless format.
#define Img2DArrayRgba ast::type::ImageFormat::eRgbaTypeless, Img2DArray	//!< 2D array image, RgbaTypeless format.
#define ImgCubeArrayRgba ast::type::ImageFormat::eRgbaTypeless, ImgCubeArray	//!< Cube array image, RgbaTypeless format.
#define Img2DMSRgba ast::type::ImageFormat::eRgbaTypeless, Img2DMS	//!< 2D multisampled image, RgbaTypeless format.
#define Img2DMSArrayRgba ast::type::ImageFormat::eRgbaTypeless, Img2DMSArray	//!< 2D multisampled array image, RgbaTypeless format.

#define FImg1DRgba16 ast::type::ImageFormat::eRgba16f, Img1D	//!< 1D image, Rgba16f format.
#define FImg2DRgba16 ast::type::ImageFormat::eRgba16f, Img2D	//!< 2D image, Rgba16f format.
#define FImg3DRgba16 ast::type::ImageFormat::eRgba16f, Img3D	//!< 3D image, Rgba16f format.
#define FImgCubeRgba16 ast::type::ImageFormat::eRgba16f, ImgCube	//!< Cube image, Rgba16f format.
#define FImgBufferRgba16 ast::type::ImageFormat::eRgba16f, ImgBuffer	//!< Buffer image, Rgba16f format.
#define FImg1DArrayRgba16 ast::type::ImageFormat::eRgba16f, Img1DArray	//!< 1D array image, Rgba16f format.
#define FImg2DArrayRgba16 ast::type::ImageFormat::eRgba16f, Img2DArray	//!< 2D array image, Rgba16f format.
#define FImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16f, ImgCubeArray	//!< Cube array image, Rgba16f format.
#define FImg2DMSRgba16 ast::type::ImageFormat::eRgba16f, Img2DMS	//!< 2D multisampled image, Rgba16f format.
#define FImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16f, Img2DMSArray	//!< 2D multisampled array image, Rgba16f format.
#define FImg1DRgba32 ast::type::ImageFormat::eRgba32f, Img1D	//!< 1D image, Rgba32f format.
#define FImg2DRgba32 ast::type::ImageFormat::eRgba32f, Img2D	//!< 2D image, Rgba32f format.
#define FImg3DRgba32 ast::type::ImageFormat::eRgba32f, Img3D	//!< 3D image, Rgba32f format.
#define FImgCubeRgba32 ast::type::ImageFormat::eRgba32f, ImgCube	//!< Cube image, Rgba32f format.
#define FImgBufferRgba32 ast::type::ImageFormat::eRgba32f, ImgBuffer	//!< Buffer image, Rgba32f format.
#define FImg1DArrayRgba32 ast::type::ImageFormat::eRgba32f, Img1DArray	//!< 1D array image, Rgba32f format.
#define FImg2DArrayRgba32 ast::type::ImageFormat::eRgba32f, Img2DArray	//!< 2D array image, Rgba32f format.
#define FImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32f, ImgCubeArray	//!< Cube array image, Rgba32f format.
#define FImg2DMSRgba32 ast::type::ImageFormat::eRgba32f, Img2DMS	//!< 2D multisampled image, Rgba32f format.
#define FImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32f, Img2DMSArray	//!< 2D multisampled array image, Rgba32f format.
#define FImg1DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img1D	//!< 1D image, Rgba16Snorm format.
#define FImg2DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img2D	//!< 2D image, Rgba16Snorm format.
#define FImg3DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img3D	//!< 3D image, Rgba16Snorm format.
#define FImgCubeRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, ImgCube	//!< Cube image, Rgba16Snorm format.
#define FImgBufferRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, ImgBuffer	//!< Buffer image, Rgba16Snorm format.
#define FImg1DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img1DArray	//!< 1D array image, Rgba16Snorm format.
#define FImg2DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img2DArray	//!< 2D array image, Rgba16Snorm format.
#define FImgCubeArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, ImgCubeArray	//!< Cube array image, Rgba16Snorm format.
#define FImg2DMSRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img2DMS	//!< 2D multisampled image, Rgba16Snorm format.
#define FImg2DMSArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, Img2DMSArray	//!< 2D multisampled array image, Rgba16Snorm format.
#define FImg1DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img1D	//!< 1D image, Rgba8Snorm format.
#define FImg2DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img2D	//!< 2D image, Rgba8Snorm format.
#define FImg3DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img3D	//!< 3D image, Rgba8Snorm format.
#define FImgCubeRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, ImgCube	//!< Cube image, Rgba8Snorm format.
#define FImgBufferRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, ImgBuffer	//!< Buffer image, Rgba8Snorm format.
#define FImg1DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img1DArray	//!< 1D array image, Rgba8Snorm format.
#define FImg2DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img2DArray	//!< 2D array image, Rgba8Snorm format.
#define FImgCubeArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, ImgCubeArray	//!< Cube array image, Rgba8Snorm format.
#define FImg2DMSRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img2DMS	//!< 2D multisampled image, Rgba8Snorm format.
#define FImg2DMSArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, Img2DMSArray	//!< 2D multisampled array image, Rgba8Snorm format.
#define FImg1DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img1D	//!< 1D image, Rgba16Unorm format.
#define FImg2DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img2D	//!< 2D image, Rgba16Unorm format.
#define FImg3DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img3D	//!< 3D image, Rgba16Unorm format.
#define FImgCubeRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, ImgCube	//!< Cube image, Rgba16Unorm format.
#define FImgBufferRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, ImgBuffer	//!< Buffer image, Rgba16Unorm format.
#define FImg1DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img1DArray	//!< 1D array image, Rgba16Unorm format.
#define FImg2DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img2DArray	//!< 2D array image, Rgba16Unorm format.
#define FImgCubeArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, ImgCubeArray	//!< Cube array image, Rgba16Unorm format.
#define FImg2DMSRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img2DMS	//!< 2D multisampled image, Rgba16Unorm format.
#define FImg2DMSArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, Img2DMSArray	//!< 2D multisampled array image, Rgba16Unorm format.
#define FImg1DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img1D	//!< 1D image, Rgba8Unorm format.
#define FImg2DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img2D	//!< 2D image, Rgba8Unorm format.
#define FImg3DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img3D	//!< 3D image, Rgba8Unorm format.
#define FImgCubeRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, ImgCube	//!< Cube image, Rgba8Unorm format.
#define FImgBufferRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, ImgBuffer	//!< Buffer image, Rgba8Unorm format.
#define FImg1DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img1DArray	//!< 1D array image, Rgba8Unorm format.
#define FImg2DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img2DArray	//!< 2D array image, Rgba8Unorm format.
#define FImgCubeArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, ImgCubeArray	//!< Cube array image, Rgba8Unorm format.
#define FImg2DMSRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img2DMS	//!< 2D multisampled image, Rgba8Unorm format.
#define FImg2DMSArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, Img2DMSArray	//!< 2D multisampled array image, Rgba8Unorm format.
#define FImg1DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img1D	//!< 1D image, Rgb10A2Unorm format.
#define FImg2DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img2D	//!< 2D image, Rgb10A2Unorm format.
#define FImg3DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img3D	//!< 3D image, Rgb10A2Unorm format.
#define FImgCubeRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, ImgCube	//!< Cube image, Rgb10A2Unorm format.
#define FImgBufferRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, ImgBuffer	//!< Buffer image, Rgb10A2Unorm format.
#define FImg1DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img1DArray	//!< 1D array image, Rgb10A2Unorm format.
#define FImg2DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img2DArray	//!< 2D array image, Rgb10A2Unorm format.
#define FImgCubeArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, ImgCubeArray	//!< Cube array image, Rgb10A2Unorm format.
#define FImg2DMSRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img2DMS	//!< 2D multisampled image, Rgb10A2Unorm format.
#define FImg2DMSArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, Img2DMSArray	//!< 2D multisampled array image, Rgb10A2Unorm format.
#define FImg1DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img1D	//!< 1D image, R11fG11fB10f format.
#define FImg2DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img2D	//!< 2D image, R11fG11fB10f format.
#define FImg3DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img3D	//!< 3D image, R11fG11fB10f format.
#define FImgCubeR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, ImgCube	//!< Cube image, R11fG11fB10f format.
#define FImgBufferR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, ImgBuffer	//!< Buffer image, R11fG11fB10f format.
#define FImg1DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img1DArray	//!< 1D array image, R11fG11fB10f format.
#define FImg2DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img2DArray	//!< 2D array image, R11fG11fB10f format.
#define FImgCubeArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, ImgCubeArray	//!< Cube array image, R11fG11fB10f format.
#define FImg2DMSR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img2DMS	//!< 2D multisampled image, R11fG11fB10f format.
#define FImg2DMSArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, Img2DMSArray	//!< 2D multisampled array image, R11fG11fB10f format.

#define IImg1DRgba8 ast::type::ImageFormat::eRgba8i, Img1D	//!< 1D image, Rgba8i format.
#define IImg2DRgba8 ast::type::ImageFormat::eRgba8i, Img2D	//!< 2D image, Rgba8i format.
#define IImg3DRgba8 ast::type::ImageFormat::eRgba8i, Img3D	//!< 3D image, Rgba8i format.
#define IImgCubeRgba8 ast::type::ImageFormat::eRgba8i, ImgCube	//!< Cube image, Rgba8i format.
#define IImgBufferRgba8 ast::type::ImageFormat::eRgba8i, ImgBuffer	//!< Buffer image, Rgba8i format.
#define IImg1DArrayRgba8 ast::type::ImageFormat::eRgba8i, Img1DArray	//!< 1D array image, Rgba8i format.
#define IImg2DArrayRgba8 ast::type::ImageFormat::eRgba8i, Img2DArray	//!< 2D array image, Rgba8i format.
#define IImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8i, ImgCubeArray	//!< Cube array image, Rgba8i format.
#define IImg2DMSRgba8 ast::type::ImageFormat::eRgba8i, Img2DMS	//!< 2D multisampled image, Rgba8i format.
#define IImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8i, Img2DMSArray	//!< 2D multisampled array image, Rgba8i format.
#define IImg1DRgba16 ast::type::ImageFormat::eRgba16i, Img1D	//!< 1D image, Rgba16i format.
#define IImg2DRgba16 ast::type::ImageFormat::eRgba16i, Img2D	//!< 2D image, Rgba16i format.
#define IImg3DRgba16 ast::type::ImageFormat::eRgba16i, Img3D	//!< 3D image, Rgba16i format.
#define IImgCubeRgba16 ast::type::ImageFormat::eRgba16i, ImgCube	//!< Cube image, Rgba16i format.
#define IImgBufferRgba16 ast::type::ImageFormat::eRgba16i, ImgBuffer	//!< Buffer image, Rgba16i format.
#define IImg1DArrayRgba16 ast::type::ImageFormat::eRgba16i, Img1DArray	//!< 1D array image, Rgba16i format.
#define IImg2DArrayRgba16 ast::type::ImageFormat::eRgba16i, Img2DArray	//!< 2D array image, Rgba16i format.
#define IImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16i, ImgCubeArray	//!< Cube array image, Rgba16i format.
#define IImg2DMSRgba16 ast::type::ImageFormat::eRgba16i, Img2DMS	//!< 2D multisampled image, Rgba16i format.
#define IImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16i, Img2DMSArray	//!< 2D multisampled array image, Rgba16i format.
#define IImg1DRgba32 ast::type::ImageFormat::eRgba32i, Img1D	//!< 1D image, Rgba32i format.
#define IImg2DRgba32 ast::type::ImageFormat::eRgba32i, Img2D	//!< 2D image, Rgba32i format.
#define IImg3DRgba32 ast::type::ImageFormat::eRgba32i, Img3D	//!< 3D image, Rgba32i format.
#define IImgCubeRgba32 ast::type::ImageFormat::eRgba32i, ImgCube	//!< Cube image, Rgba32i format.
#define IImgBufferRgba32 ast::type::ImageFormat::eRgba32i, ImgBuffer	//!< Buffer image, Rgba32i format.
#define IImg1DArrayRgba32 ast::type::ImageFormat::eRgba32i, Img1DArray	//!< 1D array image, Rgba32i format.
#define IImg2DArrayRgba32 ast::type::ImageFormat::eRgba32i, Img2DArray	//!< 2D array image, Rgba32i format.
#define IImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32i, ImgCubeArray	//!< Cube array image, Rgba32i format.
#define IImg2DMSRgba32 ast::type::ImageFormat::eRgba32i, Img2DMS	//!< 2D multisampled image, Rgba32i format.
#define IImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32i, Img2DMSArray	//!< 2D multisampled array image, Rgba32i format.

#define UImg1DRgba8 ast::type::ImageFormat::eRgba8u, Img1D	//!< 1D image, Rgba8u format.
#define UImg2DRgba8 ast::type::ImageFormat::eRgba8u, Img2D	//!< 2D image, Rgba8u format.
#define UImg3DRgba8 ast::type::ImageFormat::eRgba8u, Img3D	//!< 3D image, Rgba8u format.
#define UImgCubeRgba8 ast::type::ImageFormat::eRgba8u, ImgCube	//!< Cube image, Rgba8u format.
#define UImgBufferRgba8 ast::type::ImageFormat::eRgba8u, ImgBuffer	//!< Buffer image, Rgba8u format.
#define UImg1DArrayRgba8 ast::type::ImageFormat::eRgba8u, Img1DArray	//!< 1D array image, Rgba8u format.
#define UImg2DArrayRgba8 ast::type::ImageFormat::eRgba8u, Img2DArray	//!< 2D array image, Rgba8u format.
#define UImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8u, ImgCubeArray	//!< Cube array image, Rgba8u format.
#define UImg2DMSRgba8 ast::type::ImageFormat::eRgba8u, Img2DMS	//!< 2D multisampled image, Rgba8u format.
#define UImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8u, Img2DMSArray	//!< 2D multisampled array image, Rgba8u format.
#define UImg1DRgba16 ast::type::ImageFormat::eRgba16u, Img1D	//!< 1D image, Rgba16u format.
#define UImg2DRgba16 ast::type::ImageFormat::eRgba16u, Img2D	//!< 2D image, Rgba16u format.
#define UImg3DRgba16 ast::type::ImageFormat::eRgba16u, Img3D	//!< 3D image, Rgba16u format.
#define UImgCubeRgba16 ast::type::ImageFormat::eRgba16u, ImgCube	//!< Cube image, Rgba16u format.
#define UImgBufferRgba16 ast::type::ImageFormat::eRgba16u, ImgBuffer	//!< Buffer image, Rgba16u format.
#define UImg1DArrayRgba16 ast::type::ImageFormat::eRgba16u, Img1DArray	//!< 1D array image, Rgba16u format.
#define UImg2DArrayRgba16 ast::type::ImageFormat::eRgba16u, Img2DArray	//!< 2D array image, Rgba16u format.
#define UImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16u, ImgCubeArray	//!< Cube array image, Rgba16u format.
#define UImg2DMSRgba16 ast::type::ImageFormat::eRgba16u, Img2DMS	//!< 2D multisampled image, Rgba16u format.
#define UImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16u, Img2DMSArray	//!< 2D multisampled array image, Rgba16u format.
#define UImg1DRgba32 ast::type::ImageFormat::eRgba32u, Img1D	//!< 1D image, Rgba32u format.
#define UImg2DRgba32 ast::type::ImageFormat::eRgba32u, Img2D	//!< 2D image, Rgba32u format.
#define UImg3DRgba32 ast::type::ImageFormat::eRgba32u, Img3D	//!< 3D image, Rgba32u format.
#define UImgCubeRgba32 ast::type::ImageFormat::eRgba32u, ImgCube	//!< Cube image, Rgba32u format.
#define UImgBufferRgba32 ast::type::ImageFormat::eRgba32u, ImgBuffer	//!< Buffer image, Rgba32u format.
#define UImg1DArrayRgba32 ast::type::ImageFormat::eRgba32u, Img1DArray	//!< 1D array image, Rgba32u format.
#define UImg2DArrayRgba32 ast::type::ImageFormat::eRgba32u, Img2DArray	//!< 2D array image, Rgba32u format.
#define UImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32u, ImgCubeArray	//!< Cube array image, Rgba32u format.
#define UImg2DMSRgba32 ast::type::ImageFormat::eRgba32u, Img2DMS	//!< 2D multisampled image, Rgba32u format.
#define UImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32u, Img2DMSArray	//!< 2D multisampled array image, Rgba32u format.
#define UImg1DRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img1D	//!< 1D image, Rgb10A2u format.
#define UImg2DRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img2D	//!< 2D image, Rgb10A2u format.
#define UImg3DRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img3D	//!< 3D image, Rgb10A2u format.
#define UImgCubeRgb10A2 ast::type::ImageFormat::eRgb10A2u, ImgCube	//!< Cube image, Rgb10A2u format.
#define UImgBufferRgb10A2 ast::type::ImageFormat::eRgb10A2u, ImgBuffer	//!< Buffer image, Rgb10A2u format.
#define UImg1DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img1DArray	//!< 1D array image, Rgb10A2u format.
#define UImg2DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img2DArray	//!< 2D array image, Rgb10A2u format.
#define UImgCubeArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, ImgCubeArray	//!< Cube array image, Rgb10A2u format.
#define UImg2DMSRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img2DMS	//!< 2D multisampled image, Rgb10A2u format.
#define UImg2DMSArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, Img2DMSArray	//!< 2D multisampled array image, Rgb10A2u format.

#define Img1DRg ast::type::ImageFormat::eRgTypeless, Img1D	//!< 1D image, RgTypeless format.
#define Img2DRg ast::type::ImageFormat::eRgTypeless, Img2D	//!< 2D image, RgTypeless format.
#define Img3DRg ast::type::ImageFormat::eRgTypeless, Img3D	//!< 3D image, RgTypeless format.
#define ImgCubeRg ast::type::ImageFormat::eRgTypeless, ImgCube	//!< Cube image, RgTypeless format.
#define ImgBufferRg ast::type::ImageFormat::eRgTypeless, ImgBuffer	//!< Buffer image, RgTypeless format.
#define Img1DArrayRg ast::type::ImageFormat::eRgTypeless, Img1DArray	//!< 1D array image, RgTypeless format.
#define Img2DArrayRg ast::type::ImageFormat::eRgTypeless, Img2DArray	//!< 2D array image, RgTypeless format.
#define ImgCubeArrayRg ast::type::ImageFormat::eRgTypeless, ImgCubeArray	//!< Cube array image, RgTypeless format.
#define Img2DMSRg ast::type::ImageFormat::eRgTypeless, Img2DMS	//!< 2D multisampled image, RgTypeless format.
#define Img2DMSArrayRg ast::type::ImageFormat::eRgTypeless, Img2DMSArray	//!< 2D multisampled array image, RgTypeless format.

#define FImg1DRg16 ast::type::ImageFormat::eRg16f, Img1D	//!< 1D image, Rg16f format.
#define FImg2DRg16 ast::type::ImageFormat::eRg16f, Img2D	//!< 2D image, Rg16f format.
#define FImg3DRg16 ast::type::ImageFormat::eRg16f, Img3D	//!< 3D image, Rg16f format.
#define FImgCubeRg16 ast::type::ImageFormat::eRg16f, ImgCube	//!< Cube image, Rg16f format.
#define FImgBufferRg16 ast::type::ImageFormat::eRg16f, ImgBuffer	//!< Buffer image, Rg16f format.
#define FImg1DArrayRg16 ast::type::ImageFormat::eRg16f, Img1DArray	//!< 1D array image, Rg16f format.
#define FImg2DArrayRg16 ast::type::ImageFormat::eRg16f, Img2DArray	//!< 2D array image, Rg16f format.
#define FImgCubeArrayRg16 ast::type::ImageFormat::eRg16f, ImgCubeArray	//!< Cube array image, Rg16f format.
#define FImg2DMSRg16 ast::type::ImageFormat::eRg16f, Img2DMS	//!< 2D multisampled image, Rg16f format.
#define FImg2DMSArrayRg16 ast::type::ImageFormat::eRg16f, Img2DMSArray	//!< 2D multisampled array image, Rg16f format.
#define FImg1DRg32 ast::type::ImageFormat::eRg32f, Img1D	//!< 1D image, Rg32f format.
#define FImg2DRg32 ast::type::ImageFormat::eRg32f, Img2D	//!< 2D image, Rg32f format.
#define FImg3DRg32 ast::type::ImageFormat::eRg32f, Img3D	//!< 3D image, Rg32f format.
#define FImgCubeRg32 ast::type::ImageFormat::eRg32f, ImgCube	//!< Cube image, Rg32f format.
#define FImgBufferRg32 ast::type::ImageFormat::eRg32f, ImgBuffer	//!< Buffer image, Rg32f format.
#define FImg1DArrayRg32 ast::type::ImageFormat::eRg32f, Img1DArray	//!< 1D array image, Rg32f format.
#define FImg2DArrayRg32 ast::type::ImageFormat::eRg32f, Img2DArray	//!< 2D array image, Rg32f format.
#define FImgCubeArrayRg32 ast::type::ImageFormat::eRg32f, ImgCubeArray	//!< Cube array image, Rg32f format.
#define FImg2DMSRg32 ast::type::ImageFormat::eRg32f, Img2DMS	//!< 2D multisampled image, Rg32f format.
#define FImg2DMSArrayRg32 ast::type::ImageFormat::eRg32f, Img2DMSArray	//!< 2D multisampled array image, Rg32f format.
#define FImg1DRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img1D	//!< 1D image, Rg16Snorm format.
#define FImg2DRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img2D	//!< 2D image, Rg16Snorm format.
#define FImg3DRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img3D	//!< 3D image, Rg16Snorm format.
#define FImgCubeRg16Snorm ast::type::ImageFormat::eRg16Snorm, ImgCube	//!< Cube image, Rg16Snorm format.
#define FImgBufferRg16Snorm ast::type::ImageFormat::eRg16Snorm, ImgBuffer	//!< Buffer image, Rg16Snorm format.
#define FImg1DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img1DArray	//!< 1D array image, Rg16Snorm format.
#define FImg2DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img2DArray	//!< 2D array image, Rg16Snorm format.
#define FImgCubeArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, ImgCubeArray	//!< Cube array image, Rg16Snorm format.
#define FImg2DMSRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img2DMS	//!< 2D multisampled image, Rg16Snorm format.
#define FImg2DMSArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, Img2DMSArray	//!< 2D multisampled array image, Rg16Snorm format.
#define FImg1DRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img1D	//!< 1D image, Rg8Snorm format.
#define FImg2DRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img2D	//!< 2D image, Rg8Snorm format.
#define FImg3DRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img3D	//!< 3D image, Rg8Snorm format.
#define FImgCubeRg8Snorm ast::type::ImageFormat::eRg8Snorm, ImgCube	//!< Cube image, Rg8Snorm format.
#define FImgBufferRg8Snorm ast::type::ImageFormat::eRg8Snorm, ImgBuffer	//!< Buffer image, Rg8Snorm format.
#define FImg1DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img1DArray	//!< 1D array image, Rg8Snorm format.
#define FImg2DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img2DArray	//!< 2D array image, Rg8Snorm format.
#define FImgCubeArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, ImgCubeArray	//!< Cube array image, Rg8Snorm format.
#define FImg2DMSRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img2DMS	//!< 2D multisampled image, Rg8Snorm format.
#define FImg2DMSArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, Img2DMSArray	//!< 2D multisampled array image, Rg8Snorm format.
#define FImg1DRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img1D	//!< 1D image, Rg16Unorm format.
#define FImg2DRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img2D	//!< 2D image, Rg16Unorm format.
#define FImg3DRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img3D	//!< 3D image, Rg16Unorm format.
#define FImgCubeRg16Unorm ast::type::ImageFormat::eRg16Unorm, ImgCube	//!< Cube image, Rg16Unorm format.
#define FImgBufferRg16Unorm ast::type::ImageFormat::eRg16Unorm, ImgBuffer	//!< Buffer image, Rg16Unorm format.
#define FImg1DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img1DArray	//!< 1D array image, Rg16Unorm format.
#define FImg2DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img2DArray	//!< 2D array image, Rg16Unorm format.
#define FImgCubeArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, ImgCubeArray	//!< Cube array image, Rg16Unorm format.
#define FImg2DMSRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img2DMS	//!< 2D multisampled image, Rg16Unorm format.
#define FImg2DMSArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, Img2DMSArray	//!< 2D multisampled array image, Rg16Unorm format.
#define FImg1DRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img1D	//!< 1D image, Rg8Unorm format.
#define FImg2DRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img2D	//!< 2D image, Rg8Unorm format.
#define FImg3DRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img3D	//!< 3D image, Rg8Unorm format.
#define FImgCubeRg8Unorm ast::type::ImageFormat::eRg8Unorm, ImgCube	//!< Cube image, Rg8Unorm format.
#define FImgBufferRg8Unorm ast::type::ImageFormat::eRg8Unorm, ImgBuffer	//!< Buffer image, Rg8Unorm format.
#define FImg1DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img1DArray	//!< 1D array image, Rg8Unorm format.
#define FImg2DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img2DArray	//!< 2D array image, Rg8Unorm format.
#define FImgCubeArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, ImgCubeArray	//!< Cube array image, Rg8Unorm format.
#define FImg2DMSRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img2DMS	//!< 2D multisampled image, Rg8Unorm format.
#define FImg2DMSArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, Img2DMSArray	//!< 2D multisampled array image, Rg8Unorm format.

#define IImg1DRg8 ast::type::ImageFormat::eRg8i, Img1D	//!< 1D image, Rg8i format.
#define IImg2DRg8 ast::type::ImageFormat::eRg8i, Img2D	//!< 2D image, Rg8i format.
#define IImg3DRg8 ast::type::ImageFormat::eRg8i, Img3D	//!< 3D image, Rg8i format.
#define IImgCubeRg8 ast::type::ImageFormat::eRg8i, ImgCube	//!< Cube image, Rg8i format.
#define IImgBufferRg8 ast::type::ImageFormat::eRg8i, ImgBuffer	//!< Buffer image, Rg8i format.
#define IImg1DArrayRg8 ast::type::ImageFormat::eRg8i, Img1DArray	//!< 1D array image, Rg8i format.
#define IImg2DArrayRg8 ast::type::ImageFormat::eRg8i, Img2DArray	//!< 2D array image, Rg8i format.
#define IImgCubeArrayRg8 ast::type::ImageFormat::eRg8i, ImgCubeArray	//!< Cube array image, Rg8i format.
#define IImg2DMSRg8 ast::type::ImageFormat::eRg8i, Img2DMS	//!< 2D multisampled image, Rg8i format.
#define IImg2DMSArrayRg8 ast::type::ImageFormat::eRg8i, Img2DMSArray	//!< 2D multisampled array image, Rg8i format.
#define IImg1DRg16 ast::type::ImageFormat::eRg16i, Img1D	//!< 1D image, Rg16i format.
#define IImg2DRg16 ast::type::ImageFormat::eRg16i, Img2D	//!< 2D image, Rg16i format.
#define IImg3DRg16 ast::type::ImageFormat::eRg16i, Img3D	//!< 3D image, Rg16i format.
#define IImgCubeRg16 ast::type::ImageFormat::eRg16i, ImgCube	//!< Cube image, Rg16i format.
#define IImgBufferRg16 ast::type::ImageFormat::eRg16i, ImgBuffer	//!< Buffer image, Rg16i format.
#define IImg1DArrayRg16 ast::type::ImageFormat::eRg16i, Img1DArray	//!< 1D array image, Rg16i format.
#define IImg2DArrayRg16 ast::type::ImageFormat::eRg16i, Img2DArray	//!< 2D array image, Rg16i format.
#define IImgCubeArrayRg16 ast::type::ImageFormat::eRg16i, ImgCubeArray	//!< Cube array image, Rg16i format.
#define IImg2DMSRg16 ast::type::ImageFormat::eRg16i, Img2DMS	//!< 2D multisampled image, Rg16i format.
#define IImg2DMSArrayRg16 ast::type::ImageFormat::eRg16i, Img2DMSArray	//!< 2D multisampled array image, Rg16i format.
#define IImg1DRg32 ast::type::ImageFormat::eRg32i, Img1D	//!< 1D image, Rg32i format.
#define IImg2DRg32 ast::type::ImageFormat::eRg32i, Img2D	//!< 2D image, Rg32i format.
#define IImg3DRg32 ast::type::ImageFormat::eRg32i, Img3D	//!< 3D image, Rg32i format.
#define IImgCubeRg32 ast::type::ImageFormat::eRg32i, ImgCube	//!< Cube image, Rg32i format.
#define IImgBufferRg32 ast::type::ImageFormat::eRg32i, ImgBuffer	//!< Buffer image, Rg32i format.
#define IImg1DArrayRg32 ast::type::ImageFormat::eRg32i, Img1DArray	//!< 1D array image, Rg32i format.
#define IImg2DArrayRg32 ast::type::ImageFormat::eRg32i, Img2DArray	//!< 2D array image, Rg32i format.
#define IImgCubeArrayRg32 ast::type::ImageFormat::eRg32i, ImgCubeArray	//!< Cube array image, Rg32i format.
#define IImg2DMSRg32 ast::type::ImageFormat::eRg32i, Img2DMS	//!< 2D multisampled image, Rg32i format.
#define IImg2DMSArrayRg32 ast::type::ImageFormat::eRg32i, Img2DMSArray	//!< 2D multisampled array image, Rg32i format.

#define UImg1DRg8 ast::type::ImageFormat::eRg8u, Img1D	//!< 1D image, Rg8u format.
#define UImg2DRg8 ast::type::ImageFormat::eRg8u, Img2D	//!< 2D image, Rg8u format.
#define UImg3DRg8 ast::type::ImageFormat::eRg8u, Img3D	//!< 3D image, Rg8u format.
#define UImgCubeRg8 ast::type::ImageFormat::eRg8u, ImgCube	//!< Cube image, Rg8u format.
#define UImgBufferRg8 ast::type::ImageFormat::eRg8u, ImgBuffer	//!< Buffer image, Rg8u format.
#define UImg1DArrayRg8 ast::type::ImageFormat::eRg8u, Img1DArray	//!< 1D array image, Rg8u format.
#define UImg2DArrayRg8 ast::type::ImageFormat::eRg8u, Img2DArray	//!< 2D array image, Rg8u format.
#define UImgCubeArrayRg8 ast::type::ImageFormat::eRg8u, ImgCubeArray	//!< Cube array image, Rg8u format.
#define UImg2DMSRg8 ast::type::ImageFormat::eRg8u, Img2DMS	//!< 2D multisampled image, Rg8u format.
#define UImg2DMSArrayRg8 ast::type::ImageFormat::eRg8u, Img2DMSArray	//!< 2D multisampled array image, Rg8u format.
#define UImg1DRg16 ast::type::ImageFormat::eRg16u, Img1D	//!< 1D image, Rg16u format.
#define UImg2DRg16 ast::type::ImageFormat::eRg16u, Img2D	//!< 2D image, Rg16u format.
#define UImg3DRg16 ast::type::ImageFormat::eRg16u, Img3D	//!< 3D image, Rg16u format.
#define UImgCubeRg16 ast::type::ImageFormat::eRg16u, ImgCube	//!< Cube image, Rg16u format.
#define UImgBufferRg16 ast::type::ImageFormat::eRg16u, ImgBuffer	//!< Buffer image, Rg16u format.
#define UImg1DArrayRg16 ast::type::ImageFormat::eRg16u, Img1DArray	//!< 1D array image, Rg16u format.
#define UImg2DArrayRg16 ast::type::ImageFormat::eRg16u, Img2DArray	//!< 2D array image, Rg16u format.
#define UImgCubeArrayRg16 ast::type::ImageFormat::eRg16u, ImgCubeArray	//!< Cube array image, Rg16u format.
#define UImg2DMSRg16 ast::type::ImageFormat::eRg16u, Img2DMS	//!< 2D multisampled image, Rg16u format.
#define UImg2DMSArrayRg16 ast::type::ImageFormat::eRg16u, Img2DMSArray	//!< 2D multisampled array image, Rg16u format.
#define UImg1DRg32 ast::type::ImageFormat::eRg32u, Img1D	//!< 1D image, Rg32u format.
#define UImg2DRg32 ast::type::ImageFormat::eRg32u, Img2D	//!< 2D image, Rg32u format.
#define UImg3DRg32 ast::type::ImageFormat::eRg32u, Img3D	//!< 3D image, Rg32u format.
#define UImgCubeRg32 ast::type::ImageFormat::eRg32u, ImgCube	//!< Cube image, Rg32u format.
#define UImgBufferRg32 ast::type::ImageFormat::eRg32u, ImgBuffer	//!< Buffer image, Rg32u format.
#define UImg1DArrayRg32 ast::type::ImageFormat::eRg32u, Img1DArray	//!< 1D array image, Rg32u format.
#define UImg2DArrayRg32 ast::type::ImageFormat::eRg32u, Img2DArray	//!< 2D array image, Rg32u format.
#define UImgCubeArrayRg32 ast::type::ImageFormat::eRg32u, ImgCubeArray	//!< Cube array image, Rg32u format.
#define UImg2DMSRg32 ast::type::ImageFormat::eRg32u, Img2DMS	//!< 2D multisampled image, Rg32u format.
#define UImg2DMSArrayRg32 ast::type::ImageFormat::eRg32u, Img2DMSArray	//!< 2D multisampled array image, Rg32u format.

#define Img1DR ast::type::ImageFormat::eRTypeless, Img1D	//!< 1D image, RTypeless format.
#define Img2DR ast::type::ImageFormat::eRTypeless, Img2D	//!< 2D image, RTypeless format.
#define Img3DR ast::type::ImageFormat::eRTypeless, Img3D	//!< 3D image, RTypeless format.
#define ImgCubeR ast::type::ImageFormat::eRTypeless, ImgCube	//!< Cube image, RTypeless format.
#define ImgBufferR ast::type::ImageFormat::eRTypeless, ImgBuffer	//!< Buffer image, RTypeless format.
#define Img1DArrayR ast::type::ImageFormat::eRTypeless, Img1DArray	//!< 1D array image, RTypeless format.
#define Img2DArrayR ast::type::ImageFormat::eRTypeless, Img2DArray	//!< 2D array image, RTypeless format.
#define ImgCubeArrayR ast::type::ImageFormat::eRTypeless, ImgCubeArray	//!< Cube array image, RTypeless format.
#define Img2DMSR ast::type::ImageFormat::eRTypeless, Img2DMS	//!< 2D multisampled image, RTypeless format.
#define Img2DMSArrayR ast::type::ImageFormat::eRTypeless, Img2DMSArray	//!< 2D multisampled array image, RTypeless format.

#define FImg1DR16 ast::type::ImageFormat::eR16f, Img1D	//!< 1D image, R16f format.
#define FImg2DR16 ast::type::ImageFormat::eR16f, Img2D	//!< 2D image, R16f format.
#define FImg3DR16 ast::type::ImageFormat::eR16f, Img3D	//!< 3D image, R16f format.
#define FImgCubeR16 ast::type::ImageFormat::eR16f, ImgCube	//!< Cube image, R16f format.
#define FImgBufferR16 ast::type::ImageFormat::eR16f, ImgBuffer	//!< Buffer image, R16f format.
#define FImg1DArrayR16 ast::type::ImageFormat::eR16f, Img1DArray	//!< 1D array image, R16f format.
#define FImg2DArrayR16 ast::type::ImageFormat::eR16f, Img2DArray	//!< 2D array image, R16f format.
#define FImgCubeArrayR16 ast::type::ImageFormat::eR16f, ImgCubeArray	//!< Cube array image, R16f format.
#define FImg2DMSR16 ast::type::ImageFormat::eR16f, Img2DMS	//!< 2D multisampled image, R16f format.
#define FImg2DMSArrayR16 ast::type::ImageFormat::eR16f, Img2DMSArray	//!< 2D multisampled array image, R16f format.
#define FImg1DShadowR16 ast::type::ImageFormat::eR16f, Img1DBase, true	//!< 1D shadow (depth comparison) image, R16f format.
#define FImg2DShadowR16 ast::type::ImageFormat::eR16f, Img2DBase, true	//!< 2D shadow (depth comparison) image, R16f format.
#define FImgCubeShadowR16 ast::type::ImageFormat::eR16f, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R16f format.
#define FImg1DArrayShadowR16 ast::type::ImageFormat::eR16f, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R16f format.
#define FImg2DArrayShadowR16 ast::type::ImageFormat::eR16f, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R16f format.
#define FImgCubeArrayShadowR16 ast::type::ImageFormat::eR16f, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R16f format.
#define FImg1DR32 ast::type::ImageFormat::eR32f, Img1D	//!< 1D image, R32f format.
#define FImg2DR32 ast::type::ImageFormat::eR32f, Img2D	//!< 2D image, R32f format.
#define FImg3DR32 ast::type::ImageFormat::eR32f, Img3D	//!< 3D image, R32f format.
#define FImgCubeR32 ast::type::ImageFormat::eR32f, ImgCube	//!< Cube image, R32f format.
#define FImgBufferR32 ast::type::ImageFormat::eR32f, ImgBuffer	//!< Buffer image, R32f format.
#define FImg1DArrayR32 ast::type::ImageFormat::eR32f, Img1DArray	//!< 1D array image, R32f format.
#define FImg2DArrayR32 ast::type::ImageFormat::eR32f, Img2DArray	//!< 2D array image, R32f format.
#define FImgCubeArrayR32 ast::type::ImageFormat::eR32f, ImgCubeArray	//!< Cube array image, R32f format.
#define FImg2DMSR32 ast::type::ImageFormat::eR32f, Img2DMS	//!< 2D multisampled image, R32f format.
#define FImg2DMSArrayR32 ast::type::ImageFormat::eR32f, Img2DMSArray	//!< 2D multisampled array image, R32f format.
#define FImg1DShadowR32 ast::type::ImageFormat::eR32f, Img1DBase, true	//!< 1D shadow (depth comparison) image, R32f format.
#define FImg2DShadowR32 ast::type::ImageFormat::eR32f, Img2DBase, true	//!< 2D shadow (depth comparison) image, R32f format.
#define FImgCubeShadowR32 ast::type::ImageFormat::eR32f, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R32f format.
#define FImg1DArrayShadowR32 ast::type::ImageFormat::eR32f, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R32f format.
#define FImg2DArrayShadowR32 ast::type::ImageFormat::eR32f, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R32f format.
#define FImgCubeArrayShadowR32 ast::type::ImageFormat::eR32f, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R32f format.
#define FImg1DR16Snorm ast::type::ImageFormat::eR16Snorm, Img1D	//!< 1D image, R16Snorm format.
#define FImg2DR16Snorm ast::type::ImageFormat::eR16Snorm, Img2D	//!< 2D image, R16Snorm format.
#define FImg3DR16Snorm ast::type::ImageFormat::eR16Snorm, Img3D	//!< 3D image, R16Snorm format.
#define FImgCubeR16Snorm ast::type::ImageFormat::eR16Snorm, ImgCube	//!< Cube image, R16Snorm format.
#define FImgBufferR16Snorm ast::type::ImageFormat::eR16Snorm, ImgBuffer	//!< Buffer image, R16Snorm format.
#define FImg1DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, Img1DArray	//!< 1D array image, R16Snorm format.
#define FImg2DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, Img2DArray	//!< 2D array image, R16Snorm format.
#define FImgCubeArrayR16Snorm ast::type::ImageFormat::eR16Snorm, ImgCubeArray	//!< Cube array image, R16Snorm format.
#define FImg2DMSR16Snorm ast::type::ImageFormat::eR16Snorm, Img2DMS	//!< 2D multisampled image, R16Snorm format.
#define FImg2DMSArrayR16Snorm ast::type::ImageFormat::eR16Snorm, Img2DMSArray	//!< 2D multisampled array image, R16Snorm format.
#define FImg1DShadowR16Snorm ast::type::ImageFormat::eR16Snorm, Img1DBase, true	//!< 1D shadow (depth comparison) image, R16Snorm format.
#define FImg2DShadowR16Snorm ast::type::ImageFormat::eR16Snorm, Img2DBase, true	//!< 2D shadow (depth comparison) image, R16Snorm format.
#define FImgCubeShadowR16Snorm ast::type::ImageFormat::eR16Snorm, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R16Snorm format.
#define FImg1DArrayShadowR16Snorm ast::type::ImageFormat::eR16Snorm, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R16Snorm format.
#define FImg2DArrayShadowR16Snorm ast::type::ImageFormat::eR16Snorm, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R16Snorm format.
#define FImgCubeArrayShadowR16Snorm ast::type::ImageFormat::eR16Snorm, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R16Snorm format.
#define FImg1DR8Snorm ast::type::ImageFormat::eR8Snorm, Img1D	//!< 1D image, R8Snorm format.
#define FImg2DR8Snorm ast::type::ImageFormat::eR8Snorm, Img2D	//!< 2D image, R8Snorm format.
#define FImg3DR8Snorm ast::type::ImageFormat::eR8Snorm, Img3D	//!< 3D image, R8Snorm format.
#define FImgCubeR8Snorm ast::type::ImageFormat::eR8Snorm, ImgCube	//!< Cube image, R8Snorm format.
#define FImgBufferR8Snorm ast::type::ImageFormat::eR8Snorm, ImgBuffer	//!< Buffer image, R8Snorm format.
#define FImg1DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, Img1DArray	//!< 1D array image, R8Snorm format.
#define FImg2DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, Img2DArray	//!< 2D array image, R8Snorm format.
#define FImgCubeArrayR8Snorm ast::type::ImageFormat::eR8Snorm, ImgCubeArray	//!< Cube array image, R8Snorm format.
#define FImg2DMSR8Snorm ast::type::ImageFormat::eR8Snorm, Img2DMS	//!< 2D multisampled image, R8Snorm format.
#define FImg2DMSArrayR8Snorm ast::type::ImageFormat::eR8Snorm, Img2DMSArray	//!< 2D multisampled array image, R8Snorm format.
#define FImg1DShadowR8Snorm ast::type::ImageFormat::eR8Snorm, Img1DBase, true	//!< 1D shadow (depth comparison) image, R8Snorm format.
#define FImg2DShadowR8Snorm ast::type::ImageFormat::eR8Snorm, Img2DBase, true	//!< 2D shadow (depth comparison) image, R8Snorm format.
#define FImgCubeShadowR8Snorm ast::type::ImageFormat::eR8Snorm, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R8Snorm format.
#define FImg1DArrayShadowR8Snorm ast::type::ImageFormat::eR8Snorm, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R8Snorm format.
#define FImg2DArrayShadowR8Snorm ast::type::ImageFormat::eR8Snorm, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R8Snorm format.
#define FImgCubeArrayShadowR8Snorm ast::type::ImageFormat::eR8Snorm, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R8Snorm format.
#define FImg1DR16Unorm ast::type::ImageFormat::eR16Unorm, Img1D	//!< 1D image, R16Unorm format.
#define FImg2DR16Unorm ast::type::ImageFormat::eR16Unorm, Img2D	//!< 2D image, R16Unorm format.
#define FImg3DR16Unorm ast::type::ImageFormat::eR16Unorm, Img3D	//!< 3D image, R16Unorm format.
#define FImgCubeR16Unorm ast::type::ImageFormat::eR16Unorm, ImgCube	//!< Cube image, R16Unorm format.
#define FImgBufferR16Unorm ast::type::ImageFormat::eR16Unorm, ImgBuffer	//!< Buffer image, R16Unorm format.
#define FImg1DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, Img1DArray	//!< 1D array image, R16Unorm format.
#define FImg2DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, Img2DArray	//!< 2D array image, R16Unorm format.
#define FImgCubeArrayR16Unorm ast::type::ImageFormat::eR16Unorm, ImgCubeArray	//!< Cube array image, R16Unorm format.
#define FImg2DMSR16Unorm ast::type::ImageFormat::eR16Unorm, Img2DMS	//!< 2D multisampled image, R16Unorm format.
#define FImg2DMSArrayR16Unorm ast::type::ImageFormat::eR16Unorm, Img2DMSArray	//!< 2D multisampled array image, R16Unorm format.
#define FImg1DShadowR16Unorm ast::type::ImageFormat::eR16Unorm, Img1DBase, true	//!< 1D shadow (depth comparison) image, R16Unorm format.
#define FImg2DShadowR16Unorm ast::type::ImageFormat::eR16Unorm, Img2DBase, true	//!< 2D shadow (depth comparison) image, R16Unorm format.
#define FImgCubeShadowR16Unorm ast::type::ImageFormat::eR16Unorm, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R16Unorm format.
#define FImg1DArrayShadowR16Unorm ast::type::ImageFormat::eR16Unorm, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R16Unorm format.
#define FImg2DArrayShadowR16Unorm ast::type::ImageFormat::eR16Unorm, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R16Unorm format.
#define FImgCubeArrayShadowR16Unorm ast::type::ImageFormat::eR16Unorm, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R16Unorm format.
#define FImg1DR8Unorm ast::type::ImageFormat::eR8Unorm, Img1D	//!< 1D image, R8Unorm format.
#define FImg2DR8Unorm ast::type::ImageFormat::eR8Unorm, Img2D	//!< 2D image, R8Unorm format.
#define FImg3DR8Unorm ast::type::ImageFormat::eR8Unorm, Img3D	//!< 3D image, R8Unorm format.
#define FImgCubeR8Unorm ast::type::ImageFormat::eR8Unorm, ImgCube	//!< Cube image, R8Unorm format.
#define FImgBufferR8Unorm ast::type::ImageFormat::eR8Unorm, ImgBuffer	//!< Buffer image, R8Unorm format.
#define FImg1DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, Img1DArray	//!< 1D array image, R8Unorm format.
#define FImg2DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, Img2DArray	//!< 2D array image, R8Unorm format.
#define FImgCubeArrayR8Unorm ast::type::ImageFormat::eR8Unorm, ImgCubeArray	//!< Cube array image, R8Unorm format.
#define FImg2DMSR8Unorm ast::type::ImageFormat::eR8Unorm, Img2DMS	//!< 2D multisampled image, R8Unorm format.
#define FImg2DMSArrayR8Unorm ast::type::ImageFormat::eR8Unorm, Img2DMSArray	//!< 2D multisampled array image, R8Unorm format.
#define FImg1DShadowR8Unorm ast::type::ImageFormat::eR8Unorm, Img1DBase, true	//!< 1D shadow (depth comparison) image, R8Unorm format.
#define FImg2DShadowR8Unorm ast::type::ImageFormat::eR8Unorm, Img2DBase, true	//!< 2D shadow (depth comparison) image, R8Unorm format.
#define FImgCubeShadowR8Unorm ast::type::ImageFormat::eR8Unorm, ImgCubeBase, true	//!< Cube shadow (depth comparison) image, R8Unorm format.
#define FImg1DArrayShadowR8Unorm ast::type::ImageFormat::eR8Unorm, Img1DArrayBase, true	//!< 1D array shadow (depth comparison) image, R8Unorm format.
#define FImg2DArrayShadowR8Unorm ast::type::ImageFormat::eR8Unorm, Img2DArrayBase, true	//!< 2D array shadow (depth comparison) image, R8Unorm format.
#define FImgCubeArrayShadowR8Unorm ast::type::ImageFormat::eR8Unorm, ImgCubeArrayBase, true	//!< Cube array shadow (depth comparison) image, R8Unorm format.

#define IImg1DR8 ast::type::ImageFormat::eR8i, Img1D	//!< 1D image, R8i format.
#define IImg2DR8 ast::type::ImageFormat::eR8i, Img2D	//!< 2D image, R8i format.
#define IImg3DR8 ast::type::ImageFormat::eR8i, Img3D	//!< 3D image, R8i format.
#define IImgCubeR8 ast::type::ImageFormat::eR8i, ImgCube	//!< Cube image, R8i format.
#define IImgBufferR8 ast::type::ImageFormat::eR8i, ImgBuffer	//!< Buffer image, R8i format.
#define IImg1DArrayR8 ast::type::ImageFormat::eR8i, Img1DArray	//!< 1D array image, R8i format.
#define IImg2DArrayR8 ast::type::ImageFormat::eR8i, Img2DArray	//!< 2D array image, R8i format.
#define IImgCubeArrayR8 ast::type::ImageFormat::eR8i, ImgCubeArray	//!< Cube array image, R8i format.
#define IImg2DMSR8 ast::type::ImageFormat::eR8i, Img2DMS	//!< 2D multisampled image, R8i format.
#define IImg2DMSArrayR8 ast::type::ImageFormat::eR8i, Img2DMSArray	//!< 2D multisampled array image, R8i format.
#define IImg1DR16 ast::type::ImageFormat::eR16i, Img1D	//!< 1D image, R16i format.
#define IImg2DR16 ast::type::ImageFormat::eR16i, Img2D	//!< 2D image, R16i format.
#define IImg3DR16 ast::type::ImageFormat::eR16i, Img3D	//!< 3D image, R16i format.
#define IImgCubeR16 ast::type::ImageFormat::eR16i, ImgCube	//!< Cube image, R16i format.
#define IImgBufferR16 ast::type::ImageFormat::eR16i, ImgBuffer	//!< Buffer image, R16i format.
#define IImg1DArrayR16 ast::type::ImageFormat::eR16i, Img1DArray	//!< 1D array image, R16i format.
#define IImg2DArrayR16 ast::type::ImageFormat::eR16i, Img2DArray	//!< 2D array image, R16i format.
#define IImgCubeArrayR16 ast::type::ImageFormat::eR16i, ImgCubeArray	//!< Cube array image, R16i format.
#define IImg2DMSR16 ast::type::ImageFormat::eR16i, Img2DMS	//!< 2D multisampled image, R16i format.
#define IImg2DMSArrayR16 ast::type::ImageFormat::eR16i, Img2DMSArray	//!< 2D multisampled array image, R16i format.
#define IImg1DR32 ast::type::ImageFormat::eR32i, Img1D	//!< 1D image, R32i format.
#define IImg2DR32 ast::type::ImageFormat::eR32i, Img2D	//!< 2D image, R32i format.
#define IImg3DR32 ast::type::ImageFormat::eR32i, Img3D	//!< 3D image, R32i format.
#define IImgCubeR32 ast::type::ImageFormat::eR32i, ImgCube	//!< Cube image, R32i format.
#define IImgBufferR32 ast::type::ImageFormat::eR32i, ImgBuffer	//!< Buffer image, R32i format.
#define IImg1DArrayR32 ast::type::ImageFormat::eR32i, Img1DArray	//!< 1D array image, R32i format.
#define IImg2DArrayR32 ast::type::ImageFormat::eR32i, Img2DArray	//!< 2D array image, R32i format.
#define IImgCubeArrayR32 ast::type::ImageFormat::eR32i, ImgCubeArray	//!< Cube array image, R32i format.
#define IImg2DMSR32 ast::type::ImageFormat::eR32i, Img2DMS	//!< 2D multisampled image, R32i format.
#define IImg2DMSArrayR32 ast::type::ImageFormat::eR32i, Img2DMSArray	//!< 2D multisampled array image, R32i format.

#define UImg1DR8 ast::type::ImageFormat::eR8u, Img1D	//!< 1D image, R8u format.
#define UImg2DR8 ast::type::ImageFormat::eR8u, Img2D	//!< 2D image, R8u format.
#define UImg3DR8 ast::type::ImageFormat::eR8u, Img3D	//!< 3D image, R8u format.
#define UImgCubeR8 ast::type::ImageFormat::eR8u, ImgCube	//!< Cube image, R8u format.
#define UImgBufferR8 ast::type::ImageFormat::eR8u, ImgBuffer	//!< Buffer image, R8u format.
#define UImg1DArrayR8 ast::type::ImageFormat::eR8u, Img1DArray	//!< 1D array image, R8u format.
#define UImg2DArrayR8 ast::type::ImageFormat::eR8u, Img2DArray	//!< 2D array image, R8u format.
#define UImgCubeArrayR8 ast::type::ImageFormat::eR8u, ImgCubeArray	//!< Cube array image, R8u format.
#define UImg2DMSR8 ast::type::ImageFormat::eR8u, Img2DMS	//!< 2D multisampled image, R8u format.
#define UImg2DMSArrayR8 ast::type::ImageFormat::eR8u, Img2DMSArray	//!< 2D multisampled array image, R8u format.
#define UImg1DR16 ast::type::ImageFormat::eR16u, Img1D	//!< 1D image, R16u format.
#define UImg2DR16 ast::type::ImageFormat::eR16u, Img2D	//!< 2D image, R16u format.
#define UImg3DR16 ast::type::ImageFormat::eR16u, Img3D	//!< 3D image, R16u format.
#define UImgCubeR16 ast::type::ImageFormat::eR16u, ImgCube	//!< Cube image, R16u format.
#define UImgBufferR16 ast::type::ImageFormat::eR16u, ImgBuffer	//!< Buffer image, R16u format.
#define UImg1DArrayR16 ast::type::ImageFormat::eR16u, Img1DArray	//!< 1D array image, R16u format.
#define UImg2DArrayR16 ast::type::ImageFormat::eR16u, Img2DArray	//!< 2D array image, R16u format.
#define UImgCubeArrayR16 ast::type::ImageFormat::eR16u, ImgCubeArray	//!< Cube array image, R16u format.
#define UImg2DMSR16 ast::type::ImageFormat::eR16u, Img2DMS	//!< 2D multisampled image, R16u format.
#define UImg2DMSArrayR16 ast::type::ImageFormat::eR16u, Img2DMSArray	//!< 2D multisampled array image, R16u format.
#define UImg1DR32 ast::type::ImageFormat::eR32u, Img1D	//!< 1D image, R32u format.
#define UImg2DR32 ast::type::ImageFormat::eR32u, Img2D	//!< 2D image, R32u format.
#define UImg3DR32 ast::type::ImageFormat::eR32u, Img3D	//!< 3D image, R32u format.
#define UImgCubeR32 ast::type::ImageFormat::eR32u, ImgCube	//!< Cube image, R32u format.
#define UImgBufferR32 ast::type::ImageFormat::eR32u, ImgBuffer	//!< Buffer image, R32u format.
#define UImg1DArrayR32 ast::type::ImageFormat::eR32u, Img1DArray	//!< 1D array image, R32u format.
#define UImg2DArrayR32 ast::type::ImageFormat::eR32u, Img2DArray	//!< 2D array image, R32u format.
#define UImgCubeArrayR32 ast::type::ImageFormat::eR32u, ImgCubeArray	//!< Cube array image, R32u format.
#define UImg2DMSR32 ast::type::ImageFormat::eR32u, Img2DMS	//!< 2D multisampled image, R32u format.
#define UImg2DMSArrayR32 ast::type::ImageFormat::eR32u, Img2DMSArray	//!< 2D multisampled array image, R32u format.

#define RImg1D ast::type::AccessKind::eRead, Img1DBase	//!< 1D image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg2D ast::type::AccessKind::eRead, Img2DBase	//!< 2D image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg3D ast::type::AccessKind::eRead, Img3DBase	//!< 3D image, read only: access, dimension, arrayed and multisampled arguments.
#define RImgCube ast::type::AccessKind::eRead, ImgCubeBase	//!< Cube image, read only: access, dimension, arrayed and multisampled arguments.
#define RImgBuffer ast::type::AccessKind::eRead, ImgBufferBase	//!< Buffer image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg1DArray ast::type::AccessKind::eRead, Img1DArrayBase	//!< 1D array image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg2DArray ast::type::AccessKind::eRead, Img2DArrayBase	//!< 2D array image, read only: access, dimension, arrayed and multisampled arguments.
#define RImgCubeArray ast::type::AccessKind::eRead, ImgCubeArrayBase	//!< Cube array image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg2DMS ast::type::AccessKind::eRead, Img2DMSBase	//!< 2D multisampled image, read only: access, dimension, arrayed and multisampled arguments.
#define RImg2DMSArray ast::type::AccessKind::eRead, Img2DMSArrayBase	//!< 2D multisampled array image, read only: access, dimension, arrayed and multisampled arguments.

#define RFImg1DRgba16 ast::type::ImageFormat::eRgba16f, RImg1D	//!< 1D storage image, Rgba16f format, read only.
#define RFImg2DRgba16 ast::type::ImageFormat::eRgba16f, RImg2D	//!< 2D storage image, Rgba16f format, read only.
#define RFImg3DRgba16 ast::type::ImageFormat::eRgba16f, RImg3D	//!< 3D storage image, Rgba16f format, read only.
#define RFImgCubeRgba16 ast::type::ImageFormat::eRgba16f, RImgCube	//!< Cube storage image, Rgba16f format, read only.
#define RFImgBufferRgba16 ast::type::ImageFormat::eRgba16f, RImgBuffer	//!< Buffer storage image, Rgba16f format, read only.
#define RFImg1DArrayRgba16 ast::type::ImageFormat::eRgba16f, RImg1DArray	//!< 1D array storage image, Rgba16f format, read only.
#define RFImg2DArrayRgba16 ast::type::ImageFormat::eRgba16f, RImg2DArray	//!< 2D array storage image, Rgba16f format, read only.
#define RFImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16f, RImgCubeArray	//!< Cube array storage image, Rgba16f format, read only.
#define RFImg2DMSRgba16 ast::type::ImageFormat::eRgba16f, RImg2DMS	//!< 2D multisampled storage image, Rgba16f format, read only.
#define RFImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16f, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba16f format, read only.
#define RFImg1DRgba32 ast::type::ImageFormat::eRgba32f, RImg1D	//!< 1D storage image, Rgba32f format, read only.
#define RFImg2DRgba32 ast::type::ImageFormat::eRgba32f, RImg2D	//!< 2D storage image, Rgba32f format, read only.
#define RFImg3DRgba32 ast::type::ImageFormat::eRgba32f, RImg3D	//!< 3D storage image, Rgba32f format, read only.
#define RFImgCubeRgba32 ast::type::ImageFormat::eRgba32f, RImgCube	//!< Cube storage image, Rgba32f format, read only.
#define RFImgBufferRgba32 ast::type::ImageFormat::eRgba32f, RImgBuffer	//!< Buffer storage image, Rgba32f format, read only.
#define RFImg1DArrayRgba32 ast::type::ImageFormat::eRgba32f, RImg1DArray	//!< 1D array storage image, Rgba32f format, read only.
#define RFImg2DArrayRgba32 ast::type::ImageFormat::eRgba32f, RImg2DArray	//!< 2D array storage image, Rgba32f format, read only.
#define RFImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32f, RImgCubeArray	//!< Cube array storage image, Rgba32f format, read only.
#define RFImg2DMSRgba32 ast::type::ImageFormat::eRgba32f, RImg2DMS	//!< 2D multisampled storage image, Rgba32f format, read only.
#define RFImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32f, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba32f format, read only.
#define RFImg1DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg1D	//!< 1D storage image, Rgba16Snorm format, read only.
#define RFImg2DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg2D	//!< 2D storage image, Rgba16Snorm format, read only.
#define RFImg3DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg3D	//!< 3D storage image, Rgba16Snorm format, read only.
#define RFImgCubeRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImgCube	//!< Cube storage image, Rgba16Snorm format, read only.
#define RFImgBufferRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImgBuffer	//!< Buffer storage image, Rgba16Snorm format, read only.
#define RFImg1DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg1DArray	//!< 1D array storage image, Rgba16Snorm format, read only.
#define RFImg2DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg2DArray	//!< 2D array storage image, Rgba16Snorm format, read only.
#define RFImgCubeArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImgCubeArray	//!< Cube array storage image, Rgba16Snorm format, read only.
#define RFImg2DMSRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg2DMS	//!< 2D multisampled storage image, Rgba16Snorm format, read only.
#define RFImg2DMSArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Snorm format, read only.
#define RFImg1DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg1D	//!< 1D storage image, Rgba8Snorm format, read only.
#define RFImg2DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg2D	//!< 2D storage image, Rgba8Snorm format, read only.
#define RFImg3DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg3D	//!< 3D storage image, Rgba8Snorm format, read only.
#define RFImgCubeRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImgCube	//!< Cube storage image, Rgba8Snorm format, read only.
#define RFImgBufferRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImgBuffer	//!< Buffer storage image, Rgba8Snorm format, read only.
#define RFImg1DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg1DArray	//!< 1D array storage image, Rgba8Snorm format, read only.
#define RFImg2DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg2DArray	//!< 2D array storage image, Rgba8Snorm format, read only.
#define RFImgCubeArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImgCubeArray	//!< Cube array storage image, Rgba8Snorm format, read only.
#define RFImg2DMSRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg2DMS	//!< 2D multisampled storage image, Rgba8Snorm format, read only.
#define RFImg2DMSArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Snorm format, read only.
#define RFImg1DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg1D	//!< 1D storage image, Rgba16Unorm format, read only.
#define RFImg2DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg2D	//!< 2D storage image, Rgba16Unorm format, read only.
#define RFImg3DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg3D	//!< 3D storage image, Rgba16Unorm format, read only.
#define RFImgCubeRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImgCube	//!< Cube storage image, Rgba16Unorm format, read only.
#define RFImgBufferRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImgBuffer	//!< Buffer storage image, Rgba16Unorm format, read only.
#define RFImg1DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg1DArray	//!< 1D array storage image, Rgba16Unorm format, read only.
#define RFImg2DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg2DArray	//!< 2D array storage image, Rgba16Unorm format, read only.
#define RFImgCubeArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImgCubeArray	//!< Cube array storage image, Rgba16Unorm format, read only.
#define RFImg2DMSRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg2DMS	//!< 2D multisampled storage image, Rgba16Unorm format, read only.
#define RFImg2DMSArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Unorm format, read only.
#define RFImg1DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg1D	//!< 1D storage image, Rgba8Unorm format, read only.
#define RFImg2DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg2D	//!< 2D storage image, Rgba8Unorm format, read only.
#define RFImg3DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg3D	//!< 3D storage image, Rgba8Unorm format, read only.
#define RFImgCubeRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImgCube	//!< Cube storage image, Rgba8Unorm format, read only.
#define RFImgBufferRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImgBuffer	//!< Buffer storage image, Rgba8Unorm format, read only.
#define RFImg1DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg1DArray	//!< 1D array storage image, Rgba8Unorm format, read only.
#define RFImg2DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg2DArray	//!< 2D array storage image, Rgba8Unorm format, read only.
#define RFImgCubeArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImgCubeArray	//!< Cube array storage image, Rgba8Unorm format, read only.
#define RFImg2DMSRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg2DMS	//!< 2D multisampled storage image, Rgba8Unorm format, read only.
#define RFImg2DMSArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Unorm format, read only.
#define RFImg1DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg1D	//!< 1D storage image, R11fG11fB10f format, read only.
#define RFImg2DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg2D	//!< 2D storage image, R11fG11fB10f format, read only.
#define RFImg3DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg3D	//!< 3D storage image, R11fG11fB10f format, read only.
#define RFImgCubeR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImgCube	//!< Cube storage image, R11fG11fB10f format, read only.
#define RFImgBufferR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImgBuffer	//!< Buffer storage image, R11fG11fB10f format, read only.
#define RFImg1DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg1DArray	//!< 1D array storage image, R11fG11fB10f format, read only.
#define RFImg2DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg2DArray	//!< 2D array storage image, R11fG11fB10f format, read only.
#define RFImgCubeArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImgCubeArray	//!< Cube array storage image, R11fG11fB10f format, read only.
#define RFImg2DMSR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg2DMS	//!< 2D multisampled storage image, R11fG11fB10f format, read only.
#define RFImg2DMSArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RImg2DMSArray	//!< 2D multisampled array storage image, R11fG11fB10f format, read only.
#define RFImg1DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg1D	//!< 1D storage image, Rgb10A2Unorm format, read only.
#define RFImg2DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg2D	//!< 2D storage image, Rgb10A2Unorm format, read only.
#define RFImg3DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg3D	//!< 3D storage image, Rgb10A2Unorm format, read only.
#define RFImgCubeRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImgCube	//!< Cube storage image, Rgb10A2Unorm format, read only.
#define RFImgBufferRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImgBuffer	//!< Buffer storage image, Rgb10A2Unorm format, read only.
#define RFImg1DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg1DArray	//!< 1D array storage image, Rgb10A2Unorm format, read only.
#define RFImg2DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg2DArray	//!< 2D array storage image, Rgb10A2Unorm format, read only.
#define RFImgCubeArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImgCubeArray	//!< Cube array storage image, Rgb10A2Unorm format, read only.
#define RFImg2DMSRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg2DMS	//!< 2D multisampled storage image, Rgb10A2Unorm format, read only.
#define RFImg2DMSArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2Unorm format, read only.

#define RIImg1DRgba8 ast::type::ImageFormat::eRgba8i, RImg1D	//!< 1D storage image, Rgba8i format, read only.
#define RIImg2DRgba8 ast::type::ImageFormat::eRgba8i, RImg2D	//!< 2D storage image, Rgba8i format, read only.
#define RIImg3DRgba8 ast::type::ImageFormat::eRgba8i, RImg3D	//!< 3D storage image, Rgba8i format, read only.
#define RIImgCubeRgba8 ast::type::ImageFormat::eRgba8i, RImgCube	//!< Cube storage image, Rgba8i format, read only.
#define RIImgBufferRgba8 ast::type::ImageFormat::eRgba8i, RImgBuffer	//!< Buffer storage image, Rgba8i format, read only.
#define RIImg1DArrayRgba8 ast::type::ImageFormat::eRgba8i, RImg1DArray	//!< 1D array storage image, Rgba8i format, read only.
#define RIImg2DArrayRgba8 ast::type::ImageFormat::eRgba8i, RImg2DArray	//!< 2D array storage image, Rgba8i format, read only.
#define RIImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8i, RImgCubeArray	//!< Cube array storage image, Rgba8i format, read only.
#define RIImg2DMSRgba8 ast::type::ImageFormat::eRgba8i, RImg2DMS	//!< 2D multisampled storage image, Rgba8i format, read only.
#define RIImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8i, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba8i format, read only.
#define RIImg1DRgba16 ast::type::ImageFormat::eRgba16i, RImg1D	//!< 1D storage image, Rgba16i format, read only.
#define RIImg2DRgba16 ast::type::ImageFormat::eRgba16i, RImg2D	//!< 2D storage image, Rgba16i format, read only.
#define RIImg3DRgba16 ast::type::ImageFormat::eRgba16i, RImg3D	//!< 3D storage image, Rgba16i format, read only.
#define RIImgCubeRgba16 ast::type::ImageFormat::eRgba16i, RImgCube	//!< Cube storage image, Rgba16i format, read only.
#define RIImgBufferRgba16 ast::type::ImageFormat::eRgba16i, RImgBuffer	//!< Buffer storage image, Rgba16i format, read only.
#define RIImg1DArrayRgba16 ast::type::ImageFormat::eRgba16i, RImg1DArray	//!< 1D array storage image, Rgba16i format, read only.
#define RIImg2DArrayRgba16 ast::type::ImageFormat::eRgba16i, RImg2DArray	//!< 2D array storage image, Rgba16i format, read only.
#define RIImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16i, RImgCubeArray	//!< Cube array storage image, Rgba16i format, read only.
#define RIImg2DMSRgba16 ast::type::ImageFormat::eRgba16i, RImg2DMS	//!< 2D multisampled storage image, Rgba16i format, read only.
#define RIImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16i, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba16i format, read only.
#define RIImg1DRgba32 ast::type::ImageFormat::eRgba32i, RImg1D	//!< 1D storage image, Rgba32i format, read only.
#define RIImg2DRgba32 ast::type::ImageFormat::eRgba32i, RImg2D	//!< 2D storage image, Rgba32i format, read only.
#define RIImg3DRgba32 ast::type::ImageFormat::eRgba32i, RImg3D	//!< 3D storage image, Rgba32i format, read only.
#define RIImgCubeRgba32 ast::type::ImageFormat::eRgba32i, RImgCube	//!< Cube storage image, Rgba32i format, read only.
#define RIImgBufferRgba32 ast::type::ImageFormat::eRgba32i, RImgBuffer	//!< Buffer storage image, Rgba32i format, read only.
#define RIImg1DArrayRgba32 ast::type::ImageFormat::eRgba32i, RImg1DArray	//!< 1D array storage image, Rgba32i format, read only.
#define RIImg2DArrayRgba32 ast::type::ImageFormat::eRgba32i, RImg2DArray	//!< 2D array storage image, Rgba32i format, read only.
#define RIImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32i, RImgCubeArray	//!< Cube array storage image, Rgba32i format, read only.
#define RIImg2DMSRgba32 ast::type::ImageFormat::eRgba32i, RImg2DMS	//!< 2D multisampled storage image, Rgba32i format, read only.
#define RIImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32i, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba32i format, read only.

#define RUImg1DRgba8 ast::type::ImageFormat::eRgba8u, RImg1D	//!< 1D storage image, Rgba8u format, read only.
#define RUImg2DRgba8 ast::type::ImageFormat::eRgba8u, RImg2D	//!< 2D storage image, Rgba8u format, read only.
#define RUImg3DRgba8 ast::type::ImageFormat::eRgba8u, RImg3D	//!< 3D storage image, Rgba8u format, read only.
#define RUImgCubeRgba8 ast::type::ImageFormat::eRgba8u, RImgCube	//!< Cube storage image, Rgba8u format, read only.
#define RUImgBufferRgba8 ast::type::ImageFormat::eRgba8u, RImgBuffer	//!< Buffer storage image, Rgba8u format, read only.
#define RUImg1DArrayRgba8 ast::type::ImageFormat::eRgba8u, RImg1DArray	//!< 1D array storage image, Rgba8u format, read only.
#define RUImg2DArrayRgba8 ast::type::ImageFormat::eRgba8u, RImg2DArray	//!< 2D array storage image, Rgba8u format, read only.
#define RUImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8u, RImgCubeArray	//!< Cube array storage image, Rgba8u format, read only.
#define RUImg2DMSRgba8 ast::type::ImageFormat::eRgba8u, RImg2DMS	//!< 2D multisampled storage image, Rgba8u format, read only.
#define RUImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8u, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba8u format, read only.
#define RUImg1DRgba16 ast::type::ImageFormat::eRgba16u, RImg1D	//!< 1D storage image, Rgba16u format, read only.
#define RUImg2DRgba16 ast::type::ImageFormat::eRgba16u, RImg2D	//!< 2D storage image, Rgba16u format, read only.
#define RUImg3DRgba16 ast::type::ImageFormat::eRgba16u, RImg3D	//!< 3D storage image, Rgba16u format, read only.
#define RUImgCubeRgba16 ast::type::ImageFormat::eRgba16u, RImgCube	//!< Cube storage image, Rgba16u format, read only.
#define RUImgBufferRgba16 ast::type::ImageFormat::eRgba16u, RImgBuffer	//!< Buffer storage image, Rgba16u format, read only.
#define RUImg1DArrayRgba16 ast::type::ImageFormat::eRgba16u, RImg1DArray	//!< 1D array storage image, Rgba16u format, read only.
#define RUImg2DArrayRgba16 ast::type::ImageFormat::eRgba16u, RImg2DArray	//!< 2D array storage image, Rgba16u format, read only.
#define RUImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16u, RImgCubeArray	//!< Cube array storage image, Rgba16u format, read only.
#define RUImg2DMSRgba16 ast::type::ImageFormat::eRgba16u, RImg2DMS	//!< 2D multisampled storage image, Rgba16u format, read only.
#define RUImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16u, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba16u format, read only.
#define RUImg1DRgba32 ast::type::ImageFormat::eRgba32u, RImg1D	//!< 1D storage image, Rgba32u format, read only.
#define RUImg2DRgba32 ast::type::ImageFormat::eRgba32u, RImg2D	//!< 2D storage image, Rgba32u format, read only.
#define RUImg3DRgba32 ast::type::ImageFormat::eRgba32u, RImg3D	//!< 3D storage image, Rgba32u format, read only.
#define RUImgCubeRgba32 ast::type::ImageFormat::eRgba32u, RImgCube	//!< Cube storage image, Rgba32u format, read only.
#define RUImgBufferRgba32 ast::type::ImageFormat::eRgba32u, RImgBuffer	//!< Buffer storage image, Rgba32u format, read only.
#define RUImg1DArrayRgba32 ast::type::ImageFormat::eRgba32u, RImg1DArray	//!< 1D array storage image, Rgba32u format, read only.
#define RUImg2DArrayRgba32 ast::type::ImageFormat::eRgba32u, RImg2DArray	//!< 2D array storage image, Rgba32u format, read only.
#define RUImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32u, RImgCubeArray	//!< Cube array storage image, Rgba32u format, read only.
#define RUImg2DMSRgba32 ast::type::ImageFormat::eRgba32u, RImg2DMS	//!< 2D multisampled storage image, Rgba32u format, read only.
#define RUImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32u, RImg2DMSArray	//!< 2D multisampled array storage image, Rgba32u format, read only.
#define RUImg1DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg1D	//!< 1D storage image, Rgb10A2u format, read only.
#define RUImg2DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg2D	//!< 2D storage image, Rgb10A2u format, read only.
#define RUImg3DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg3D	//!< 3D storage image, Rgb10A2u format, read only.
#define RUImgCubeRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImgCube	//!< Cube storage image, Rgb10A2u format, read only.
#define RUImgBufferRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImgBuffer	//!< Buffer storage image, Rgb10A2u format, read only.
#define RUImg1DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg1DArray	//!< 1D array storage image, Rgb10A2u format, read only.
#define RUImg2DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg2DArray	//!< 2D array storage image, Rgb10A2u format, read only.
#define RUImgCubeArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImgCubeArray	//!< Cube array storage image, Rgb10A2u format, read only.
#define RUImg2DMSRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg2DMS	//!< 2D multisampled storage image, Rgb10A2u format, read only.
#define RUImg2DMSArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2u format, read only.

#define RFImg1DRg16 ast::type::ImageFormat::eRg16f, RImg1D	//!< 1D storage image, Rg16f format, read only.
#define RFImg2DRg16 ast::type::ImageFormat::eRg16f, RImg2D	//!< 2D storage image, Rg16f format, read only.
#define RFImg3DRg16 ast::type::ImageFormat::eRg16f, RImg3D	//!< 3D storage image, Rg16f format, read only.
#define RFImgCubeRg16 ast::type::ImageFormat::eRg16f, RImgCube	//!< Cube storage image, Rg16f format, read only.
#define RFImgBufferRg16 ast::type::ImageFormat::eRg16f, RImgBuffer	//!< Buffer storage image, Rg16f format, read only.
#define RFImg1DArrayRg16 ast::type::ImageFormat::eRg16f, RImg1DArray	//!< 1D array storage image, Rg16f format, read only.
#define RFImg2DArrayRg16 ast::type::ImageFormat::eRg16f, RImg2DArray	//!< 2D array storage image, Rg16f format, read only.
#define RFImgCubeArrayRg16 ast::type::ImageFormat::eRg16f, RImgCubeArray	//!< Cube array storage image, Rg16f format, read only.
#define RFImg2DMSRg16 ast::type::ImageFormat::eRg16f, RImg2DMS	//!< 2D multisampled storage image, Rg16f format, read only.
#define RFImg2DMSArrayRg16 ast::type::ImageFormat::eRg16f, RImg2DMSArray	//!< 2D multisampled array storage image, Rg16f format, read only.
#define RFImg1DRg32 ast::type::ImageFormat::eRg32f, RImg1D	//!< 1D storage image, Rg32f format, read only.
#define RFImg2DRg32 ast::type::ImageFormat::eRg32f, RImg2D	//!< 2D storage image, Rg32f format, read only.
#define RFImg3DRg32 ast::type::ImageFormat::eRg32f, RImg3D	//!< 3D storage image, Rg32f format, read only.
#define RFImgCubeRg32 ast::type::ImageFormat::eRg32f, RImgCube	//!< Cube storage image, Rg32f format, read only.
#define RFImgBufferRg32 ast::type::ImageFormat::eRg32f, RImgBuffer	//!< Buffer storage image, Rg32f format, read only.
#define RFImg1DArrayRg32 ast::type::ImageFormat::eRg32f, RImg1DArray	//!< 1D array storage image, Rg32f format, read only.
#define RFImg2DArrayRg32 ast::type::ImageFormat::eRg32f, RImg2DArray	//!< 2D array storage image, Rg32f format, read only.
#define RFImgCubeArrayRg32 ast::type::ImageFormat::eRg32f, RImgCubeArray	//!< Cube array storage image, Rg32f format, read only.
#define RFImg2DMSRg32 ast::type::ImageFormat::eRg32f, RImg2DMS	//!< 2D multisampled storage image, Rg32f format, read only.
#define RFImg2DMSArrayRg32 ast::type::ImageFormat::eRg32f, RImg2DMSArray	//!< 2D multisampled array storage image, Rg32f format, read only.
#define RFImg1DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg1D	//!< 1D storage image, Rg16Snorm format, read only.
#define RFImg2DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg2D	//!< 2D storage image, Rg16Snorm format, read only.
#define RFImg3DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg3D	//!< 3D storage image, Rg16Snorm format, read only.
#define RFImgCubeRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImgCube	//!< Cube storage image, Rg16Snorm format, read only.
#define RFImgBufferRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImgBuffer	//!< Buffer storage image, Rg16Snorm format, read only.
#define RFImg1DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg1DArray	//!< 1D array storage image, Rg16Snorm format, read only.
#define RFImg2DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg2DArray	//!< 2D array storage image, Rg16Snorm format, read only.
#define RFImgCubeArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImgCubeArray	//!< Cube array storage image, Rg16Snorm format, read only.
#define RFImg2DMSRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg2DMS	//!< 2D multisampled storage image, Rg16Snorm format, read only.
#define RFImg2DMSArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rg16Snorm format, read only.
#define RFImg1DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg1D	//!< 1D storage image, Rg8Snorm format, read only.
#define RFImg2DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg2D	//!< 2D storage image, Rg8Snorm format, read only.
#define RFImg3DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg3D	//!< 3D storage image, Rg8Snorm format, read only.
#define RFImgCubeRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImgCube	//!< Cube storage image, Rg8Snorm format, read only.
#define RFImgBufferRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImgBuffer	//!< Buffer storage image, Rg8Snorm format, read only.
#define RFImg1DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg1DArray	//!< 1D array storage image, Rg8Snorm format, read only.
#define RFImg2DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg2DArray	//!< 2D array storage image, Rg8Snorm format, read only.
#define RFImgCubeArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImgCubeArray	//!< Cube array storage image, Rg8Snorm format, read only.
#define RFImg2DMSRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg2DMS	//!< 2D multisampled storage image, Rg8Snorm format, read only.
#define RFImg2DMSArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rg8Snorm format, read only.
#define RFImg1DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg1D	//!< 1D storage image, Rg16Unorm format, read only.
#define RFImg2DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg2D	//!< 2D storage image, Rg16Unorm format, read only.
#define RFImg3DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg3D	//!< 3D storage image, Rg16Unorm format, read only.
#define RFImgCubeRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImgCube	//!< Cube storage image, Rg16Unorm format, read only.
#define RFImgBufferRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImgBuffer	//!< Buffer storage image, Rg16Unorm format, read only.
#define RFImg1DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg1DArray	//!< 1D array storage image, Rg16Unorm format, read only.
#define RFImg2DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg2DArray	//!< 2D array storage image, Rg16Unorm format, read only.
#define RFImgCubeArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImgCubeArray	//!< Cube array storage image, Rg16Unorm format, read only.
#define RFImg2DMSRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg2DMS	//!< 2D multisampled storage image, Rg16Unorm format, read only.
#define RFImg2DMSArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rg16Unorm format, read only.
#define RFImg1DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg1D	//!< 1D storage image, Rg8Unorm format, read only.
#define RFImg2DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg2D	//!< 2D storage image, Rg8Unorm format, read only.
#define RFImg3DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg3D	//!< 3D storage image, Rg8Unorm format, read only.
#define RFImgCubeRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImgCube	//!< Cube storage image, Rg8Unorm format, read only.
#define RFImgBufferRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImgBuffer	//!< Buffer storage image, Rg8Unorm format, read only.
#define RFImg1DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg1DArray	//!< 1D array storage image, Rg8Unorm format, read only.
#define RFImg2DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg2DArray	//!< 2D array storage image, Rg8Unorm format, read only.
#define RFImgCubeArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImgCubeArray	//!< Cube array storage image, Rg8Unorm format, read only.
#define RFImg2DMSRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg2DMS	//!< 2D multisampled storage image, Rg8Unorm format, read only.
#define RFImg2DMSArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, Rg8Unorm format, read only.

#define RIImg1DRg8 ast::type::ImageFormat::eRg8i, RImg1D	//!< 1D storage image, Rg8i format, read only.
#define RIImg2DRg8 ast::type::ImageFormat::eRg8i, RImg2D	//!< 2D storage image, Rg8i format, read only.
#define RIImg3DRg8 ast::type::ImageFormat::eRg8i, RImg3D	//!< 3D storage image, Rg8i format, read only.
#define RIImgCubeRg8 ast::type::ImageFormat::eRg8i, RImgCube	//!< Cube storage image, Rg8i format, read only.
#define RIImgBufferRg8 ast::type::ImageFormat::eRg8i, RImgBuffer	//!< Buffer storage image, Rg8i format, read only.
#define RIImg1DArrayRg8 ast::type::ImageFormat::eRg8i, RImg1DArray	//!< 1D array storage image, Rg8i format, read only.
#define RIImg2DArrayRg8 ast::type::ImageFormat::eRg8i, RImg2DArray	//!< 2D array storage image, Rg8i format, read only.
#define RIImgCubeArrayRg8 ast::type::ImageFormat::eRg8i, RImgCubeArray	//!< Cube array storage image, Rg8i format, read only.
#define RIImg2DMSRg8 ast::type::ImageFormat::eRg8i, RImg2DMS	//!< 2D multisampled storage image, Rg8i format, read only.
#define RIImg2DMSArrayRg8 ast::type::ImageFormat::eRg8i, RImg2DMSArray	//!< 2D multisampled array storage image, Rg8i format, read only.
#define RIImg1DRg16 ast::type::ImageFormat::eRg16i, RImg1D	//!< 1D storage image, Rg16i format, read only.
#define RIImg2DRg16 ast::type::ImageFormat::eRg16i, RImg2D	//!< 2D storage image, Rg16i format, read only.
#define RIImg3DRg16 ast::type::ImageFormat::eRg16i, RImg3D	//!< 3D storage image, Rg16i format, read only.
#define RIImgCubeRg16 ast::type::ImageFormat::eRg16i, RImgCube	//!< Cube storage image, Rg16i format, read only.
#define RIImgBufferRg16 ast::type::ImageFormat::eRg16i, RImgBuffer	//!< Buffer storage image, Rg16i format, read only.
#define RIImg1DArrayRg16 ast::type::ImageFormat::eRg16i, RImg1DArray	//!< 1D array storage image, Rg16i format, read only.
#define RIImg2DArrayRg16 ast::type::ImageFormat::eRg16i, RImg2DArray	//!< 2D array storage image, Rg16i format, read only.
#define RIImgCubeArrayRg16 ast::type::ImageFormat::eRg16i, RImgCubeArray	//!< Cube array storage image, Rg16i format, read only.
#define RIImg2DMSRg16 ast::type::ImageFormat::eRg16i, RImg2DMS	//!< 2D multisampled storage image, Rg16i format, read only.
#define RIImg2DMSArrayRg16 ast::type::ImageFormat::eRg16i, RImg2DMSArray	//!< 2D multisampled array storage image, Rg16i format, read only.
#define RIImg1DRg32 ast::type::ImageFormat::eRg32i, RImg1D	//!< 1D storage image, Rg32i format, read only.
#define RIImg2DRg32 ast::type::ImageFormat::eRg32i, RImg2D	//!< 2D storage image, Rg32i format, read only.
#define RIImg3DRg32 ast::type::ImageFormat::eRg32i, RImg3D	//!< 3D storage image, Rg32i format, read only.
#define RIImgCubeRg32 ast::type::ImageFormat::eRg32i, RImgCube	//!< Cube storage image, Rg32i format, read only.
#define RIImgBufferRg32 ast::type::ImageFormat::eRg32i, RImgBuffer	//!< Buffer storage image, Rg32i format, read only.
#define RIImg1DArrayRg32 ast::type::ImageFormat::eRg32i, RImg1DArray	//!< 1D array storage image, Rg32i format, read only.
#define RIImg2DArrayRg32 ast::type::ImageFormat::eRg32i, RImg2DArray	//!< 2D array storage image, Rg32i format, read only.
#define RIImgCubeArrayRg32 ast::type::ImageFormat::eRg32i, RImgCubeArray	//!< Cube array storage image, Rg32i format, read only.
#define RIImg2DMSRg32 ast::type::ImageFormat::eRg32i, RImg2DMS	//!< 2D multisampled storage image, Rg32i format, read only.
#define RIImg2DMSArrayRg32 ast::type::ImageFormat::eRg32i, RImg2DMSArray	//!< 2D multisampled array storage image, Rg32i format, read only.

#define RUImg1DRg8 ast::type::ImageFormat::eRg8u, RImg1D	//!< 1D storage image, Rg8u format, read only.
#define RUImg2DRg8 ast::type::ImageFormat::eRg8u, RImg2D	//!< 2D storage image, Rg8u format, read only.
#define RUImg3DRg8 ast::type::ImageFormat::eRg8u, RImg3D	//!< 3D storage image, Rg8u format, read only.
#define RUImgCubeRg8 ast::type::ImageFormat::eRg8u, RImgCube	//!< Cube storage image, Rg8u format, read only.
#define RUImgBufferRg8 ast::type::ImageFormat::eRg8u, RImgBuffer	//!< Buffer storage image, Rg8u format, read only.
#define RUImg1DArrayRg8 ast::type::ImageFormat::eRg8u, RImg1DArray	//!< 1D array storage image, Rg8u format, read only.
#define RUImg2DArrayRg8 ast::type::ImageFormat::eRg8u, RImg2DArray	//!< 2D array storage image, Rg8u format, read only.
#define RUImgCubeArrayRg8 ast::type::ImageFormat::eRg8u, RImgCubeArray	//!< Cube array storage image, Rg8u format, read only.
#define RUImg2DMSRg8 ast::type::ImageFormat::eRg8u, RImg2DMS	//!< 2D multisampled storage image, Rg8u format, read only.
#define RUImg2DMSArrayRg8 ast::type::ImageFormat::eRg8u, RImg2DMSArray	//!< 2D multisampled array storage image, Rg8u format, read only.
#define RUImg1DRg16 ast::type::ImageFormat::eRg16u, RImg1D	//!< 1D storage image, Rg16u format, read only.
#define RUImg2DRg16 ast::type::ImageFormat::eRg16u, RImg2D	//!< 2D storage image, Rg16u format, read only.
#define RUImg3DRg16 ast::type::ImageFormat::eRg16u, RImg3D	//!< 3D storage image, Rg16u format, read only.
#define RUImgCubeRg16 ast::type::ImageFormat::eRg16u, RImgCube	//!< Cube storage image, Rg16u format, read only.
#define RUImgBufferRg16 ast::type::ImageFormat::eRg16u, RImgBuffer	//!< Buffer storage image, Rg16u format, read only.
#define RUImg1DArrayRg16 ast::type::ImageFormat::eRg16u, RImg1DArray	//!< 1D array storage image, Rg16u format, read only.
#define RUImg2DArrayRg16 ast::type::ImageFormat::eRg16u, RImg2DArray	//!< 2D array storage image, Rg16u format, read only.
#define RUImgCubeArrayRg16 ast::type::ImageFormat::eRg16u, RImgCubeArray	//!< Cube array storage image, Rg16u format, read only.
#define RUImg2DMSRg16 ast::type::ImageFormat::eRg16u, RImg2DMS	//!< 2D multisampled storage image, Rg16u format, read only.
#define RUImg2DMSArrayRg16 ast::type::ImageFormat::eRg16u, RImg2DMSArray	//!< 2D multisampled array storage image, Rg16u format, read only.
#define RUImg1DRg32 ast::type::ImageFormat::eRg32u, RImg1D	//!< 1D storage image, Rg32u format, read only.
#define RUImg2DRg32 ast::type::ImageFormat::eRg32u, RImg2D	//!< 2D storage image, Rg32u format, read only.
#define RUImg3DRg32 ast::type::ImageFormat::eRg32u, RImg3D	//!< 3D storage image, Rg32u format, read only.
#define RUImgCubeRg32 ast::type::ImageFormat::eRg32u, RImgCube	//!< Cube storage image, Rg32u format, read only.
#define RUImgBufferRg32 ast::type::ImageFormat::eRg32u, RImgBuffer	//!< Buffer storage image, Rg32u format, read only.
#define RUImg1DArrayRg32 ast::type::ImageFormat::eRg32u, RImg1DArray	//!< 1D array storage image, Rg32u format, read only.
#define RUImg2DArrayRg32 ast::type::ImageFormat::eRg32u, RImg2DArray	//!< 2D array storage image, Rg32u format, read only.
#define RUImgCubeArrayRg32 ast::type::ImageFormat::eRg32u, RImgCubeArray	//!< Cube array storage image, Rg32u format, read only.
#define RUImg2DMSRg32 ast::type::ImageFormat::eRg32u, RImg2DMS	//!< 2D multisampled storage image, Rg32u format, read only.
#define RUImg2DMSArrayRg32 ast::type::ImageFormat::eRg32u, RImg2DMSArray	//!< 2D multisampled array storage image, Rg32u format, read only.

#define RFImg1DR16 ast::type::ImageFormat::eR16f, RImg1D	//!< 1D storage image, R16f format, read only.
#define RFImg2DR16 ast::type::ImageFormat::eR16f, RImg2D	//!< 2D storage image, R16f format, read only.
#define RFImg3DR16 ast::type::ImageFormat::eR16f, RImg3D	//!< 3D storage image, R16f format, read only.
#define RFImgCubeR16 ast::type::ImageFormat::eR16f, RImgCube	//!< Cube storage image, R16f format, read only.
#define RFImgBufferR16 ast::type::ImageFormat::eR16f, RImgBuffer	//!< Buffer storage image, R16f format, read only.
#define RFImg1DArrayR16 ast::type::ImageFormat::eR16f, RImg1DArray	//!< 1D array storage image, R16f format, read only.
#define RFImg2DArrayR16 ast::type::ImageFormat::eR16f, RImg2DArray	//!< 2D array storage image, R16f format, read only.
#define RFImgCubeArrayR16 ast::type::ImageFormat::eR16f, RImgCubeArray	//!< Cube array storage image, R16f format, read only.
#define RFImg2DMSR16 ast::type::ImageFormat::eR16f, RImg2DMS	//!< 2D multisampled storage image, R16f format, read only.
#define RFImg2DMSArrayR16 ast::type::ImageFormat::eR16f, RImg2DMSArray	//!< 2D multisampled array storage image, R16f format, read only.
#define RFImg1DR32 ast::type::ImageFormat::eR32f, RImg1D	//!< 1D storage image, R32f format, read only.
#define RFImg2DR32 ast::type::ImageFormat::eR32f, RImg2D	//!< 2D storage image, R32f format, read only.
#define RFImg3DR32 ast::type::ImageFormat::eR32f, RImg3D	//!< 3D storage image, R32f format, read only.
#define RFImgCubeR32 ast::type::ImageFormat::eR32f, RImgCube	//!< Cube storage image, R32f format, read only.
#define RFImgBufferR32 ast::type::ImageFormat::eR32f, RImgBuffer	//!< Buffer storage image, R32f format, read only.
#define RFImg1DArrayR32 ast::type::ImageFormat::eR32f, RImg1DArray	//!< 1D array storage image, R32f format, read only.
#define RFImg2DArrayR32 ast::type::ImageFormat::eR32f, RImg2DArray	//!< 2D array storage image, R32f format, read only.
#define RFImgCubeArrayR32 ast::type::ImageFormat::eR32f, RImgCubeArray	//!< Cube array storage image, R32f format, read only.
#define RFImg2DMSR32 ast::type::ImageFormat::eR32f, RImg2DMS	//!< 2D multisampled storage image, R32f format, read only.
#define RFImg2DMSArrayR32 ast::type::ImageFormat::eR32f, RImg2DMSArray	//!< 2D multisampled array storage image, R32f format, read only.
#define RFImg1DR16Snorm ast::type::ImageFormat::eR16Snorm, RImg1D	//!< 1D storage image, R16Snorm format, read only.
#define RFImg2DR16Snorm ast::type::ImageFormat::eR16Snorm, RImg2D	//!< 2D storage image, R16Snorm format, read only.
#define RFImg3DR16Snorm ast::type::ImageFormat::eR16Snorm, RImg3D	//!< 3D storage image, R16Snorm format, read only.
#define RFImgCubeR16Snorm ast::type::ImageFormat::eR16Snorm, RImgCube	//!< Cube storage image, R16Snorm format, read only.
#define RFImgBufferR16Snorm ast::type::ImageFormat::eR16Snorm, RImgBuffer	//!< Buffer storage image, R16Snorm format, read only.
#define RFImg1DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RImg1DArray	//!< 1D array storage image, R16Snorm format, read only.
#define RFImg2DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RImg2DArray	//!< 2D array storage image, R16Snorm format, read only.
#define RFImgCubeArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RImgCubeArray	//!< Cube array storage image, R16Snorm format, read only.
#define RFImg2DMSR16Snorm ast::type::ImageFormat::eR16Snorm, RImg2DMS	//!< 2D multisampled storage image, R16Snorm format, read only.
#define RFImg2DMSArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, R16Snorm format, read only.
#define RFImg1DR8Snorm ast::type::ImageFormat::eR8Snorm, RImg1D	//!< 1D storage image, R8Snorm format, read only.
#define RFImg2DR8Snorm ast::type::ImageFormat::eR8Snorm, RImg2D	//!< 2D storage image, R8Snorm format, read only.
#define RFImg3DR8Snorm ast::type::ImageFormat::eR8Snorm, RImg3D	//!< 3D storage image, R8Snorm format, read only.
#define RFImgCubeR8Snorm ast::type::ImageFormat::eR8Snorm, RImgCube	//!< Cube storage image, R8Snorm format, read only.
#define RFImgBufferR8Snorm ast::type::ImageFormat::eR8Snorm, RImgBuffer	//!< Buffer storage image, R8Snorm format, read only.
#define RFImg1DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RImg1DArray	//!< 1D array storage image, R8Snorm format, read only.
#define RFImg2DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RImg2DArray	//!< 2D array storage image, R8Snorm format, read only.
#define RFImgCubeArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RImgCubeArray	//!< Cube array storage image, R8Snorm format, read only.
#define RFImg2DMSR8Snorm ast::type::ImageFormat::eR8Snorm, RImg2DMS	//!< 2D multisampled storage image, R8Snorm format, read only.
#define RFImg2DMSArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RImg2DMSArray	//!< 2D multisampled array storage image, R8Snorm format, read only.
#define RFImg1DR16Unorm ast::type::ImageFormat::eR16Unorm, RImg1D	//!< 1D storage image, R16Unorm format, read only.
#define RFImg2DR16Unorm ast::type::ImageFormat::eR16Unorm, RImg2D	//!< 2D storage image, R16Unorm format, read only.
#define RFImg3DR16Unorm ast::type::ImageFormat::eR16Unorm, RImg3D	//!< 3D storage image, R16Unorm format, read only.
#define RFImgCubeR16Unorm ast::type::ImageFormat::eR16Unorm, RImgCube	//!< Cube storage image, R16Unorm format, read only.
#define RFImgBufferR16Unorm ast::type::ImageFormat::eR16Unorm, RImgBuffer	//!< Buffer storage image, R16Unorm format, read only.
#define RFImg1DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RImg1DArray	//!< 1D array storage image, R16Unorm format, read only.
#define RFImg2DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RImg2DArray	//!< 2D array storage image, R16Unorm format, read only.
#define RFImgCubeArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RImgCubeArray	//!< Cube array storage image, R16Unorm format, read only.
#define RFImg2DMSR16Unorm ast::type::ImageFormat::eR16Unorm, RImg2DMS	//!< 2D multisampled storage image, R16Unorm format, read only.
#define RFImg2DMSArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, R16Unorm format, read only.
#define RFImg1DR8Unorm ast::type::ImageFormat::eR8Unorm, RImg1D	//!< 1D storage image, R8Unorm format, read only.
#define RFImg2DR8Unorm ast::type::ImageFormat::eR8Unorm, RImg2D	//!< 2D storage image, R8Unorm format, read only.
#define RFImg3DR8Unorm ast::type::ImageFormat::eR8Unorm, RImg3D	//!< 3D storage image, R8Unorm format, read only.
#define RFImgCubeR8Unorm ast::type::ImageFormat::eR8Unorm, RImgCube	//!< Cube storage image, R8Unorm format, read only.
#define RFImgBufferR8Unorm ast::type::ImageFormat::eR8Unorm, RImgBuffer	//!< Buffer storage image, R8Unorm format, read only.
#define RFImg1DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RImg1DArray	//!< 1D array storage image, R8Unorm format, read only.
#define RFImg2DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RImg2DArray	//!< 2D array storage image, R8Unorm format, read only.
#define RFImgCubeArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RImgCubeArray	//!< Cube array storage image, R8Unorm format, read only.
#define RFImg2DMSR8Unorm ast::type::ImageFormat::eR8Unorm, RImg2DMS	//!< 2D multisampled storage image, R8Unorm format, read only.
#define RFImg2DMSArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RImg2DMSArray	//!< 2D multisampled array storage image, R8Unorm format, read only.

#define RIImg1DR8 ast::type::ImageFormat::eR8i, RImg1D	//!< 1D storage image, R8i format, read only.
#define RIImg2DR8 ast::type::ImageFormat::eR8i, RImg2D	//!< 2D storage image, R8i format, read only.
#define RIImg3DR8 ast::type::ImageFormat::eR8i, RImg3D	//!< 3D storage image, R8i format, read only.
#define RIImgCubeR8 ast::type::ImageFormat::eR8i, RImgCube	//!< Cube storage image, R8i format, read only.
#define RIImgBufferR8 ast::type::ImageFormat::eR8i, RImgBuffer	//!< Buffer storage image, R8i format, read only.
#define RIImg1DArrayR8 ast::type::ImageFormat::eR8i, RImg1DArray	//!< 1D array storage image, R8i format, read only.
#define RIImg2DArrayR8 ast::type::ImageFormat::eR8i, RImg2DArray	//!< 2D array storage image, R8i format, read only.
#define RIImgCubeArrayR8 ast::type::ImageFormat::eR8i, RImgCubeArray	//!< Cube array storage image, R8i format, read only.
#define RIImg2DMSR8 ast::type::ImageFormat::eR8i, RImg2DMS	//!< 2D multisampled storage image, R8i format, read only.
#define RIImg2DMSArrayR8 ast::type::ImageFormat::eR8i, RImg2DMSArray	//!< 2D multisampled array storage image, R8i format, read only.
#define RIImg1DR16 ast::type::ImageFormat::eR16i, RImg1D	//!< 1D storage image, R16i format, read only.
#define RIImg2DR16 ast::type::ImageFormat::eR16i, RImg2D	//!< 2D storage image, R16i format, read only.
#define RIImg3DR16 ast::type::ImageFormat::eR16i, RImg3D	//!< 3D storage image, R16i format, read only.
#define RIImgCubeR16 ast::type::ImageFormat::eR16i, RImgCube	//!< Cube storage image, R16i format, read only.
#define RIImgBufferR16 ast::type::ImageFormat::eR16i, RImgBuffer	//!< Buffer storage image, R16i format, read only.
#define RIImg1DArrayR16 ast::type::ImageFormat::eR16i, RImg1DArray	//!< 1D array storage image, R16i format, read only.
#define RIImg2DArrayR16 ast::type::ImageFormat::eR16i, RImg2DArray	//!< 2D array storage image, R16i format, read only.
#define RIImgCubeArrayR16 ast::type::ImageFormat::eR16i, RImgCubeArray	//!< Cube array storage image, R16i format, read only.
#define RIImg2DMSR16 ast::type::ImageFormat::eR16i, RImg2DMS	//!< 2D multisampled storage image, R16i format, read only.
#define RIImg2DMSArrayR16 ast::type::ImageFormat::eR16i, RImg2DMSArray	//!< 2D multisampled array storage image, R16i format, read only.
#define RIImg1DR32 ast::type::ImageFormat::eR32i, RImg1D	//!< 1D storage image, R32i format, read only.
#define RIImg2DR32 ast::type::ImageFormat::eR32i, RImg2D	//!< 2D storage image, R32i format, read only.
#define RIImg3DR32 ast::type::ImageFormat::eR32i, RImg3D	//!< 3D storage image, R32i format, read only.
#define RIImgCubeR32 ast::type::ImageFormat::eR32i, RImgCube	//!< Cube storage image, R32i format, read only.
#define RIImgBufferR32 ast::type::ImageFormat::eR32i, RImgBuffer	//!< Buffer storage image, R32i format, read only.
#define RIImg1DArrayR32 ast::type::ImageFormat::eR32i, RImg1DArray	//!< 1D array storage image, R32i format, read only.
#define RIImg2DArrayR32 ast::type::ImageFormat::eR32i, RImg2DArray	//!< 2D array storage image, R32i format, read only.
#define RIImgCubeArrayR32 ast::type::ImageFormat::eR32i, RImgCubeArray	//!< Cube array storage image, R32i format, read only.
#define RIImg2DMSR32 ast::type::ImageFormat::eR32i, RImg2DMS	//!< 2D multisampled storage image, R32i format, read only.
#define RIImg2DMSArrayR32 ast::type::ImageFormat::eR32i, RImg2DMSArray	//!< 2D multisampled array storage image, R32i format, read only.

#define RUImg1DR8 ast::type::ImageFormat::eR8u, RImg1D	//!< 1D storage image, R8u format, read only.
#define RUImg2DR8 ast::type::ImageFormat::eR8u, RImg2D	//!< 2D storage image, R8u format, read only.
#define RUImg3DR8 ast::type::ImageFormat::eR8u, RImg3D	//!< 3D storage image, R8u format, read only.
#define RUImgCubeR8 ast::type::ImageFormat::eR8u, RImgCube	//!< Cube storage image, R8u format, read only.
#define RUImgBufferR8 ast::type::ImageFormat::eR8u, RImgBuffer	//!< Buffer storage image, R8u format, read only.
#define RUImg1DArrayR8 ast::type::ImageFormat::eR8u, RImg1DArray	//!< 1D array storage image, R8u format, read only.
#define RUImg2DArrayR8 ast::type::ImageFormat::eR8u, RImg2DArray	//!< 2D array storage image, R8u format, read only.
#define RUImgCubeArrayR8 ast::type::ImageFormat::eR8u, RImgCubeArray	//!< Cube array storage image, R8u format, read only.
#define RUImg2DMSR8 ast::type::ImageFormat::eR8u, RImg2DMS	//!< 2D multisampled storage image, R8u format, read only.
#define RUImg2DMSArrayR8 ast::type::ImageFormat::eR8u, RImg2DMSArray	//!< 2D multisampled array storage image, R8u format, read only.
#define RUImg1DR16 ast::type::ImageFormat::eR16u, RImg1D	//!< 1D storage image, R16u format, read only.
#define RUImg2DR16 ast::type::ImageFormat::eR16u, RImg2D	//!< 2D storage image, R16u format, read only.
#define RUImg3DR16 ast::type::ImageFormat::eR16u, RImg3D	//!< 3D storage image, R16u format, read only.
#define RUImgCubeR16 ast::type::ImageFormat::eR16u, RImgCube	//!< Cube storage image, R16u format, read only.
#define RUImgBufferR16 ast::type::ImageFormat::eR16u, RImgBuffer	//!< Buffer storage image, R16u format, read only.
#define RUImg1DArrayR16 ast::type::ImageFormat::eR16u, RImg1DArray	//!< 1D array storage image, R16u format, read only.
#define RUImg2DArrayR16 ast::type::ImageFormat::eR16u, RImg2DArray	//!< 2D array storage image, R16u format, read only.
#define RUImgCubeArrayR16 ast::type::ImageFormat::eR16u, RImgCubeArray	//!< Cube array storage image, R16u format, read only.
#define RUImg2DMSR16 ast::type::ImageFormat::eR16u, RImg2DMS	//!< 2D multisampled storage image, R16u format, read only.
#define RUImg2DMSArrayR16 ast::type::ImageFormat::eR16u, RImg2DMSArray	//!< 2D multisampled array storage image, R16u format, read only.
#define RUImg1DR32 ast::type::ImageFormat::eR32u, RImg1D	//!< 1D storage image, R32u format, read only.
#define RUImg2DR32 ast::type::ImageFormat::eR32u, RImg2D	//!< 2D storage image, R32u format, read only.
#define RUImg3DR32 ast::type::ImageFormat::eR32u, RImg3D	//!< 3D storage image, R32u format, read only.
#define RUImgCubeR32 ast::type::ImageFormat::eR32u, RImgCube	//!< Cube storage image, R32u format, read only.
#define RUImgBufferR32 ast::type::ImageFormat::eR32u, RImgBuffer	//!< Buffer storage image, R32u format, read only.
#define RUImg1DArrayR32 ast::type::ImageFormat::eR32u, RImg1DArray	//!< 1D array storage image, R32u format, read only.
#define RUImg2DArrayR32 ast::type::ImageFormat::eR32u, RImg2DArray	//!< 2D array storage image, R32u format, read only.
#define RUImgCubeArrayR32 ast::type::ImageFormat::eR32u, RImgCubeArray	//!< Cube array storage image, R32u format, read only.
#define RUImg2DMSR32 ast::type::ImageFormat::eR32u, RImg2DMS	//!< 2D multisampled storage image, R32u format, read only.
#define RUImg2DMSArrayR32 ast::type::ImageFormat::eR32u, RImg2DMSArray	//!< 2D multisampled array storage image, R32u format, read only.

#define WImg1D ast::type::AccessKind::eWrite, Img1DBase	//!< 1D image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg2D ast::type::AccessKind::eWrite, Img2DBase	//!< 2D image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg3D ast::type::AccessKind::eWrite, Img3DBase	//!< 3D image, write only: access, dimension, arrayed and multisampled arguments.
#define WImgCube ast::type::AccessKind::eWrite, ImgCubeBase	//!< Cube image, write only: access, dimension, arrayed and multisampled arguments.
#define WImgBuffer ast::type::AccessKind::eWrite, ImgBufferBase	//!< Buffer image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg1DArray ast::type::AccessKind::eWrite, Img1DArrayBase	//!< 1D array image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg2DArray ast::type::AccessKind::eWrite, Img2DArrayBase	//!< 2D array image, write only: access, dimension, arrayed and multisampled arguments.
#define WImgCubeArray ast::type::AccessKind::eWrite, ImgCubeArrayBase	//!< Cube array image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg2DMS ast::type::AccessKind::eWrite, Img2DMSBase	//!< 2D multisampled image, write only: access, dimension, arrayed and multisampled arguments.
#define WImg2DMSArray ast::type::AccessKind::eWrite, Img2DMSArrayBase	//!< 2D multisampled array image, write only: access, dimension, arrayed and multisampled arguments.

#define WImg1DRgba ast::type::ImageFormat::eRgbaTypeless, WImg1D	//!< 1D storage image, RgbaTypeless format, write only.
#define WImg2DRgba ast::type::ImageFormat::eRgbaTypeless, WImg2D	//!< 2D storage image, RgbaTypeless format, write only.
#define WImg3DRgba ast::type::ImageFormat::eRgbaTypeless, WImg3D	//!< 3D storage image, RgbaTypeless format, write only.
#define WImgCubeRgba ast::type::ImageFormat::eRgbaTypeless, WImgCube	//!< Cube storage image, RgbaTypeless format, write only.
#define WImgBufferRgba ast::type::ImageFormat::eRgbaTypeless, WImgBuffer	//!< Buffer storage image, RgbaTypeless format, write only.
#define WImg1DArrayRgba ast::type::ImageFormat::eRgbaTypeless, WImg1DArray	//!< 1D array storage image, RgbaTypeless format, write only.
#define WImg2DArrayRgba ast::type::ImageFormat::eRgbaTypeless, WImg2DArray	//!< 2D array storage image, RgbaTypeless format, write only.
#define WImgCubeArrayRgba ast::type::ImageFormat::eRgbaTypeless, WImgCubeArray	//!< Cube array storage image, RgbaTypeless format, write only.
#define WImg2DMSRgba ast::type::ImageFormat::eRgbaTypeless, WImg2DMS	//!< 2D multisampled storage image, RgbaTypeless format, write only.
#define WImg2DMSArrayRgba ast::type::ImageFormat::eRgbaTypeless, WImg2DMSArray	//!< 2D multisampled array storage image, RgbaTypeless format, write only.

#define WFImg1DRgba16 ast::type::ImageFormat::eRgba16f, WImg1D	//!< 1D storage image, Rgba16f format, write only.
#define WFImg2DRgba16 ast::type::ImageFormat::eRgba16f, WImg2D	//!< 2D storage image, Rgba16f format, write only.
#define WFImg3DRgba16 ast::type::ImageFormat::eRgba16f, WImg3D	//!< 3D storage image, Rgba16f format, write only.
#define WFImgCubeRgba16 ast::type::ImageFormat::eRgba16f, WImgCube	//!< Cube storage image, Rgba16f format, write only.
#define WFImgBufferRgba16 ast::type::ImageFormat::eRgba16f, WImgBuffer	//!< Buffer storage image, Rgba16f format, write only.
#define WFImg1DArrayRgba16 ast::type::ImageFormat::eRgba16f, WImg1DArray	//!< 1D array storage image, Rgba16f format, write only.
#define WFImg2DArrayRgba16 ast::type::ImageFormat::eRgba16f, WImg2DArray	//!< 2D array storage image, Rgba16f format, write only.
#define WFImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16f, WImgCubeArray	//!< Cube array storage image, Rgba16f format, write only.
#define WFImg2DMSRgba16 ast::type::ImageFormat::eRgba16f, WImg2DMS	//!< 2D multisampled storage image, Rgba16f format, write only.
#define WFImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16f, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba16f format, write only.
#define WFImg1DRgba32 ast::type::ImageFormat::eRgba32f, WImg1D	//!< 1D storage image, Rgba32f format, write only.
#define WFImg2DRgba32 ast::type::ImageFormat::eRgba32f, WImg2D	//!< 2D storage image, Rgba32f format, write only.
#define WFImg3DRgba32 ast::type::ImageFormat::eRgba32f, WImg3D	//!< 3D storage image, Rgba32f format, write only.
#define WFImgCubeRgba32 ast::type::ImageFormat::eRgba32f, WImgCube	//!< Cube storage image, Rgba32f format, write only.
#define WFImgBufferRgba32 ast::type::ImageFormat::eRgba32f, WImgBuffer	//!< Buffer storage image, Rgba32f format, write only.
#define WFImg1DArrayRgba32 ast::type::ImageFormat::eRgba32f, WImg1DArray	//!< 1D array storage image, Rgba32f format, write only.
#define WFImg2DArrayRgba32 ast::type::ImageFormat::eRgba32f, WImg2DArray	//!< 2D array storage image, Rgba32f format, write only.
#define WFImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32f, WImgCubeArray	//!< Cube array storage image, Rgba32f format, write only.
#define WFImg2DMSRgba32 ast::type::ImageFormat::eRgba32f, WImg2DMS	//!< 2D multisampled storage image, Rgba32f format, write only.
#define WFImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32f, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba32f format, write only.
#define WFImg1DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg1D	//!< 1D storage image, Rgba16Snorm format, write only.
#define WFImg2DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg2D	//!< 2D storage image, Rgba16Snorm format, write only.
#define WFImg3DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg3D	//!< 3D storage image, Rgba16Snorm format, write only.
#define WFImgCubeRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImgCube	//!< Cube storage image, Rgba16Snorm format, write only.
#define WFImgBufferRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImgBuffer	//!< Buffer storage image, Rgba16Snorm format, write only.
#define WFImg1DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg1DArray	//!< 1D array storage image, Rgba16Snorm format, write only.
#define WFImg2DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg2DArray	//!< 2D array storage image, Rgba16Snorm format, write only.
#define WFImgCubeArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImgCubeArray	//!< Cube array storage image, Rgba16Snorm format, write only.
#define WFImg2DMSRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg2DMS	//!< 2D multisampled storage image, Rgba16Snorm format, write only.
#define WFImg2DMSArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Snorm format, write only.
#define WFImg1DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg1D	//!< 1D storage image, Rgba8Snorm format, write only.
#define WFImg2DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg2D	//!< 2D storage image, Rgba8Snorm format, write only.
#define WFImg3DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg3D	//!< 3D storage image, Rgba8Snorm format, write only.
#define WFImgCubeRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImgCube	//!< Cube storage image, Rgba8Snorm format, write only.
#define WFImgBufferRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImgBuffer	//!< Buffer storage image, Rgba8Snorm format, write only.
#define WFImg1DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg1DArray	//!< 1D array storage image, Rgba8Snorm format, write only.
#define WFImg2DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg2DArray	//!< 2D array storage image, Rgba8Snorm format, write only.
#define WFImgCubeArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImgCubeArray	//!< Cube array storage image, Rgba8Snorm format, write only.
#define WFImg2DMSRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg2DMS	//!< 2D multisampled storage image, Rgba8Snorm format, write only.
#define WFImg2DMSArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Snorm format, write only.
#define WFImg1DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg1D	//!< 1D storage image, Rgba16Unorm format, write only.
#define WFImg2DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg2D	//!< 2D storage image, Rgba16Unorm format, write only.
#define WFImg3DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg3D	//!< 3D storage image, Rgba16Unorm format, write only.
#define WFImgCubeRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImgCube	//!< Cube storage image, Rgba16Unorm format, write only.
#define WFImgBufferRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImgBuffer	//!< Buffer storage image, Rgba16Unorm format, write only.
#define WFImg1DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg1DArray	//!< 1D array storage image, Rgba16Unorm format, write only.
#define WFImg2DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg2DArray	//!< 2D array storage image, Rgba16Unorm format, write only.
#define WFImgCubeArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImgCubeArray	//!< Cube array storage image, Rgba16Unorm format, write only.
#define WFImg2DMSRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg2DMS	//!< 2D multisampled storage image, Rgba16Unorm format, write only.
#define WFImg2DMSArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Unorm format, write only.
#define WFImg1DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg1D	//!< 1D storage image, Rgba8Unorm format, write only.
#define WFImg2DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg2D	//!< 2D storage image, Rgba8Unorm format, write only.
#define WFImg3DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg3D	//!< 3D storage image, Rgba8Unorm format, write only.
#define WFImgCubeRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImgCube	//!< Cube storage image, Rgba8Unorm format, write only.
#define WFImgBufferRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImgBuffer	//!< Buffer storage image, Rgba8Unorm format, write only.
#define WFImg1DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg1DArray	//!< 1D array storage image, Rgba8Unorm format, write only.
#define WFImg2DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg2DArray	//!< 2D array storage image, Rgba8Unorm format, write only.
#define WFImgCubeArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImgCubeArray	//!< Cube array storage image, Rgba8Unorm format, write only.
#define WFImg2DMSRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg2DMS	//!< 2D multisampled storage image, Rgba8Unorm format, write only.
#define WFImg2DMSArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Unorm format, write only.
#define WFImg1DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg1D	//!< 1D storage image, R11fG11fB10f format, write only.
#define WFImg2DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg2D	//!< 2D storage image, R11fG11fB10f format, write only.
#define WFImg3DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg3D	//!< 3D storage image, R11fG11fB10f format, write only.
#define WFImgCubeR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImgCube	//!< Cube storage image, R11fG11fB10f format, write only.
#define WFImgBufferR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImgBuffer	//!< Buffer storage image, R11fG11fB10f format, write only.
#define WFImg1DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg1DArray	//!< 1D array storage image, R11fG11fB10f format, write only.
#define WFImg2DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg2DArray	//!< 2D array storage image, R11fG11fB10f format, write only.
#define WFImgCubeArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImgCubeArray	//!< Cube array storage image, R11fG11fB10f format, write only.
#define WFImg2DMSR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg2DMS	//!< 2D multisampled storage image, R11fG11fB10f format, write only.
#define WFImg2DMSArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, WImg2DMSArray	//!< 2D multisampled array storage image, R11fG11fB10f format, write only.
#define WFImg1DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg1D	//!< 1D storage image, Rgb10A2Unorm format, write only.
#define WFImg2DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg2D	//!< 2D storage image, Rgb10A2Unorm format, write only.
#define WFImg3DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg3D	//!< 3D storage image, Rgb10A2Unorm format, write only.
#define WFImgCubeRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImgCube	//!< Cube storage image, Rgb10A2Unorm format, write only.
#define WFImgBufferRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImgBuffer	//!< Buffer storage image, Rgb10A2Unorm format, write only.
#define WFImg1DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg1DArray	//!< 1D array storage image, Rgb10A2Unorm format, write only.
#define WFImg2DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg2DArray	//!< 2D array storage image, Rgb10A2Unorm format, write only.
#define WFImgCubeArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImgCubeArray	//!< Cube array storage image, Rgb10A2Unorm format, write only.
#define WFImg2DMSRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg2DMS	//!< 2D multisampled storage image, Rgb10A2Unorm format, write only.
#define WFImg2DMSArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2Unorm format, write only.

#define WIImg1DRgba8 ast::type::ImageFormat::eRgba8i, WImg1D	//!< 1D storage image, Rgba8i format, write only.
#define WIImg2DRgba8 ast::type::ImageFormat::eRgba8i, WImg2D	//!< 2D storage image, Rgba8i format, write only.
#define WIImg3DRgba8 ast::type::ImageFormat::eRgba8i, WImg3D	//!< 3D storage image, Rgba8i format, write only.
#define WIImgCubeRgba8 ast::type::ImageFormat::eRgba8i, WImgCube	//!< Cube storage image, Rgba8i format, write only.
#define WIImgBufferRgba8 ast::type::ImageFormat::eRgba8i, WImgBuffer	//!< Buffer storage image, Rgba8i format, write only.
#define WIImg1DArrayRgba8 ast::type::ImageFormat::eRgba8i, WImg1DArray	//!< 1D array storage image, Rgba8i format, write only.
#define WIImg2DArrayRgba8 ast::type::ImageFormat::eRgba8i, WImg2DArray	//!< 2D array storage image, Rgba8i format, write only.
#define WIImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8i, WImgCubeArray	//!< Cube array storage image, Rgba8i format, write only.
#define WIImg2DMSRgba8 ast::type::ImageFormat::eRgba8i, WImg2DMS	//!< 2D multisampled storage image, Rgba8i format, write only.
#define WIImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8i, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba8i format, write only.
#define WIImg1DRgba16 ast::type::ImageFormat::eRgba16i, WImg1D	//!< 1D storage image, Rgba16i format, write only.
#define WIImg2DRgba16 ast::type::ImageFormat::eRgba16i, WImg2D	//!< 2D storage image, Rgba16i format, write only.
#define WIImg3DRgba16 ast::type::ImageFormat::eRgba16i, WImg3D	//!< 3D storage image, Rgba16i format, write only.
#define WIImgCubeRgba16 ast::type::ImageFormat::eRgba16i, WImgCube	//!< Cube storage image, Rgba16i format, write only.
#define WIImgBufferRgba16 ast::type::ImageFormat::eRgba16i, WImgBuffer	//!< Buffer storage image, Rgba16i format, write only.
#define WIImg1DArrayRgba16 ast::type::ImageFormat::eRgba16i, WImg1DArray	//!< 1D array storage image, Rgba16i format, write only.
#define WIImg2DArrayRgba16 ast::type::ImageFormat::eRgba16i, WImg2DArray	//!< 2D array storage image, Rgba16i format, write only.
#define WIImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16i, WImgCubeArray	//!< Cube array storage image, Rgba16i format, write only.
#define WIImg2DMSRgba16 ast::type::ImageFormat::eRgba16i, WImg2DMS	//!< 2D multisampled storage image, Rgba16i format, write only.
#define WIImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16i, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba16i format, write only.
#define WIImg1DRgba32 ast::type::ImageFormat::eRgba32i, WImg1D	//!< 1D storage image, Rgba32i format, write only.
#define WIImg2DRgba32 ast::type::ImageFormat::eRgba32i, WImg2D	//!< 2D storage image, Rgba32i format, write only.
#define WIImg3DRgba32 ast::type::ImageFormat::eRgba32i, WImg3D	//!< 3D storage image, Rgba32i format, write only.
#define WIImgCubeRgba32 ast::type::ImageFormat::eRgba32i, WImgCube	//!< Cube storage image, Rgba32i format, write only.
#define WIImgBufferRgba32 ast::type::ImageFormat::eRgba32i, WImgBuffer	//!< Buffer storage image, Rgba32i format, write only.
#define WIImg1DArrayRgba32 ast::type::ImageFormat::eRgba32i, WImg1DArray	//!< 1D array storage image, Rgba32i format, write only.
#define WIImg2DArrayRgba32 ast::type::ImageFormat::eRgba32i, WImg2DArray	//!< 2D array storage image, Rgba32i format, write only.
#define WIImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32i, WImgCubeArray	//!< Cube array storage image, Rgba32i format, write only.
#define WIImg2DMSRgba32 ast::type::ImageFormat::eRgba32i, WImg2DMS	//!< 2D multisampled storage image, Rgba32i format, write only.
#define WIImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32i, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba32i format, write only.

#define WUImg1DRgba8 ast::type::ImageFormat::eRgba8u, WImg1D	//!< 1D storage image, Rgba8u format, write only.
#define WUImg2DRgba8 ast::type::ImageFormat::eRgba8u, WImg2D	//!< 2D storage image, Rgba8u format, write only.
#define WUImg3DRgba8 ast::type::ImageFormat::eRgba8u, WImg3D	//!< 3D storage image, Rgba8u format, write only.
#define WUImgCubeRgba8 ast::type::ImageFormat::eRgba8u, WImgCube	//!< Cube storage image, Rgba8u format, write only.
#define WUImgBufferRgba8 ast::type::ImageFormat::eRgba8u, WImgBuffer	//!< Buffer storage image, Rgba8u format, write only.
#define WUImg1DArrayRgba8 ast::type::ImageFormat::eRgba8u, WImg1DArray	//!< 1D array storage image, Rgba8u format, write only.
#define WUImg2DArrayRgba8 ast::type::ImageFormat::eRgba8u, WImg2DArray	//!< 2D array storage image, Rgba8u format, write only.
#define WUImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8u, WImgCubeArray	//!< Cube array storage image, Rgba8u format, write only.
#define WUImg2DMSRgba8 ast::type::ImageFormat::eRgba8u, WImg2DMS	//!< 2D multisampled storage image, Rgba8u format, write only.
#define WUImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8u, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba8u format, write only.
#define WUImg1DRgba16 ast::type::ImageFormat::eRgba16u, WImg1D	//!< 1D storage image, Rgba16u format, write only.
#define WUImg2DRgba16 ast::type::ImageFormat::eRgba16u, WImg2D	//!< 2D storage image, Rgba16u format, write only.
#define WUImg3DRgba16 ast::type::ImageFormat::eRgba16u, WImg3D	//!< 3D storage image, Rgba16u format, write only.
#define WUImgCubeRgba16 ast::type::ImageFormat::eRgba16u, WImgCube	//!< Cube storage image, Rgba16u format, write only.
#define WUImgBufferRgba16 ast::type::ImageFormat::eRgba16u, WImgBuffer	//!< Buffer storage image, Rgba16u format, write only.
#define WUImg1DArrayRgba16 ast::type::ImageFormat::eRgba16u, WImg1DArray	//!< 1D array storage image, Rgba16u format, write only.
#define WUImg2DArrayRgba16 ast::type::ImageFormat::eRgba16u, WImg2DArray	//!< 2D array storage image, Rgba16u format, write only.
#define WUImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16u, WImgCubeArray	//!< Cube array storage image, Rgba16u format, write only.
#define WUImg2DMSRgba16 ast::type::ImageFormat::eRgba16u, WImg2DMS	//!< 2D multisampled storage image, Rgba16u format, write only.
#define WUImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16u, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba16u format, write only.
#define WUImg1DRgba32 ast::type::ImageFormat::eRgba32u, WImg1D	//!< 1D storage image, Rgba32u format, write only.
#define WUImg2DRgba32 ast::type::ImageFormat::eRgba32u, WImg2D	//!< 2D storage image, Rgba32u format, write only.
#define WUImg3DRgba32 ast::type::ImageFormat::eRgba32u, WImg3D	//!< 3D storage image, Rgba32u format, write only.
#define WUImgCubeRgba32 ast::type::ImageFormat::eRgba32u, WImgCube	//!< Cube storage image, Rgba32u format, write only.
#define WUImgBufferRgba32 ast::type::ImageFormat::eRgba32u, WImgBuffer	//!< Buffer storage image, Rgba32u format, write only.
#define WUImg1DArrayRgba32 ast::type::ImageFormat::eRgba32u, WImg1DArray	//!< 1D array storage image, Rgba32u format, write only.
#define WUImg2DArrayRgba32 ast::type::ImageFormat::eRgba32u, WImg2DArray	//!< 2D array storage image, Rgba32u format, write only.
#define WUImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32u, WImgCubeArray	//!< Cube array storage image, Rgba32u format, write only.
#define WUImg2DMSRgba32 ast::type::ImageFormat::eRgba32u, WImg2DMS	//!< 2D multisampled storage image, Rgba32u format, write only.
#define WUImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32u, WImg2DMSArray	//!< 2D multisampled array storage image, Rgba32u format, write only.
#define WUImg1DRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg1D	//!< 1D storage image, Rgb10A2u format, write only.
#define WUImg2DRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg2D	//!< 2D storage image, Rgb10A2u format, write only.
#define WUImg3DRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg3D	//!< 3D storage image, Rgb10A2u format, write only.
#define WUImgCubeRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImgCube	//!< Cube storage image, Rgb10A2u format, write only.
#define WUImgBufferRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImgBuffer	//!< Buffer storage image, Rgb10A2u format, write only.
#define WUImg1DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg1DArray	//!< 1D array storage image, Rgb10A2u format, write only.
#define WUImg2DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg2DArray	//!< 2D array storage image, Rgb10A2u format, write only.
#define WUImgCubeArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImgCubeArray	//!< Cube array storage image, Rgb10A2u format, write only.
#define WUImg2DMSRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg2DMS	//!< 2D multisampled storage image, Rgb10A2u format, write only.
#define WUImg2DMSArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, WImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2u format, write only.

#define WImg1DRg ast::type::ImageFormat::eRgTypeless, WImg1D	//!< 1D storage image, RgTypeless format, write only.
#define WImg2DRg ast::type::ImageFormat::eRgTypeless, WImg2D	//!< 2D storage image, RgTypeless format, write only.
#define WImg3DRg ast::type::ImageFormat::eRgTypeless, WImg3D	//!< 3D storage image, RgTypeless format, write only.
#define WImgCubeRg ast::type::ImageFormat::eRgTypeless, WImgCube	//!< Cube storage image, RgTypeless format, write only.
#define WImgBufferRg ast::type::ImageFormat::eRgTypeless, WImgBuffer	//!< Buffer storage image, RgTypeless format, write only.
#define WImg1DArrayRg ast::type::ImageFormat::eRgTypeless, WImg1DArray	//!< 1D array storage image, RgTypeless format, write only.
#define WImg2DArrayRg ast::type::ImageFormat::eRgTypeless, WImg2DArray	//!< 2D array storage image, RgTypeless format, write only.
#define WImgCubeArrayRg ast::type::ImageFormat::eRgTypeless, WImgCubeArray	//!< Cube array storage image, RgTypeless format, write only.
#define WImg2DMSRg ast::type::ImageFormat::eRgTypeless, WImg2DMS	//!< 2D multisampled storage image, RgTypeless format, write only.
#define WImg2DMSArrayRg ast::type::ImageFormat::eRgTypeless, WImg2DMSArray	//!< 2D multisampled array storage image, RgTypeless format, write only.

#define WFImg1DRg16 ast::type::ImageFormat::eRg16f, WImg1D	//!< 1D storage image, Rg16f format, write only.
#define WFImg2DRg16 ast::type::ImageFormat::eRg16f, WImg2D	//!< 2D storage image, Rg16f format, write only.
#define WFImg3DRg16 ast::type::ImageFormat::eRg16f, WImg3D	//!< 3D storage image, Rg16f format, write only.
#define WFImgCubeRg16 ast::type::ImageFormat::eRg16f, WImgCube	//!< Cube storage image, Rg16f format, write only.
#define WFImgBufferRg16 ast::type::ImageFormat::eRg16f, WImgBuffer	//!< Buffer storage image, Rg16f format, write only.
#define WFImg1DArrayRg16 ast::type::ImageFormat::eRg16f, WImg1DArray	//!< 1D array storage image, Rg16f format, write only.
#define WFImg2DArrayRg16 ast::type::ImageFormat::eRg16f, WImg2DArray	//!< 2D array storage image, Rg16f format, write only.
#define WFImgCubeArrayRg16 ast::type::ImageFormat::eRg16f, WImgCubeArray	//!< Cube array storage image, Rg16f format, write only.
#define WFImg2DMSRg16 ast::type::ImageFormat::eRg16f, WImg2DMS	//!< 2D multisampled storage image, Rg16f format, write only.
#define WFImg2DMSArrayRg16 ast::type::ImageFormat::eRg16f, WImg2DMSArray	//!< 2D multisampled array storage image, Rg16f format, write only.
#define WFImg1DRg32 ast::type::ImageFormat::eRg32f, WImg1D	//!< 1D storage image, Rg32f format, write only.
#define WFImg2DRg32 ast::type::ImageFormat::eRg32f, WImg2D	//!< 2D storage image, Rg32f format, write only.
#define WFImg3DRg32 ast::type::ImageFormat::eRg32f, WImg3D	//!< 3D storage image, Rg32f format, write only.
#define WFImgCubeRg32 ast::type::ImageFormat::eRg32f, WImgCube	//!< Cube storage image, Rg32f format, write only.
#define WFImgBufferRg32 ast::type::ImageFormat::eRg32f, WImgBuffer	//!< Buffer storage image, Rg32f format, write only.
#define WFImg1DArrayRg32 ast::type::ImageFormat::eRg32f, WImg1DArray	//!< 1D array storage image, Rg32f format, write only.
#define WFImg2DArrayRg32 ast::type::ImageFormat::eRg32f, WImg2DArray	//!< 2D array storage image, Rg32f format, write only.
#define WFImgCubeArrayRg32 ast::type::ImageFormat::eRg32f, WImgCubeArray	//!< Cube array storage image, Rg32f format, write only.
#define WFImg2DMSRg32 ast::type::ImageFormat::eRg32f, WImg2DMS	//!< 2D multisampled storage image, Rg32f format, write only.
#define WFImg2DMSArrayRg32 ast::type::ImageFormat::eRg32f, WImg2DMSArray	//!< 2D multisampled array storage image, Rg32f format, write only.
#define WFImg1DRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg1D	//!< 1D storage image, Rg16Snorm format, write only.
#define WFImg2DRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg2D	//!< 2D storage image, Rg16Snorm format, write only.
#define WFImg3DRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg3D	//!< 3D storage image, Rg16Snorm format, write only.
#define WFImgCubeRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImgCube	//!< Cube storage image, Rg16Snorm format, write only.
#define WFImgBufferRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImgBuffer	//!< Buffer storage image, Rg16Snorm format, write only.
#define WFImg1DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg1DArray	//!< 1D array storage image, Rg16Snorm format, write only.
#define WFImg2DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg2DArray	//!< 2D array storage image, Rg16Snorm format, write only.
#define WFImgCubeArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImgCubeArray	//!< Cube array storage image, Rg16Snorm format, write only.
#define WFImg2DMSRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg2DMS	//!< 2D multisampled storage image, Rg16Snorm format, write only.
#define WFImg2DMSArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rg16Snorm format, write only.
#define WFImg1DRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg1D	//!< 1D storage image, Rg8Snorm format, write only.
#define WFImg2DRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg2D	//!< 2D storage image, Rg8Snorm format, write only.
#define WFImg3DRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg3D	//!< 3D storage image, Rg8Snorm format, write only.
#define WFImgCubeRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImgCube	//!< Cube storage image, Rg8Snorm format, write only.
#define WFImgBufferRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImgBuffer	//!< Buffer storage image, Rg8Snorm format, write only.
#define WFImg1DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg1DArray	//!< 1D array storage image, Rg8Snorm format, write only.
#define WFImg2DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg2DArray	//!< 2D array storage image, Rg8Snorm format, write only.
#define WFImgCubeArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImgCubeArray	//!< Cube array storage image, Rg8Snorm format, write only.
#define WFImg2DMSRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg2DMS	//!< 2D multisampled storage image, Rg8Snorm format, write only.
#define WFImg2DMSArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rg8Snorm format, write only.
#define WFImg1DRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg1D	//!< 1D storage image, Rg16Unorm format, write only.
#define WFImg2DRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg2D	//!< 2D storage image, Rg16Unorm format, write only.
#define WFImg3DRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg3D	//!< 3D storage image, Rg16Unorm format, write only.
#define WFImgCubeRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImgCube	//!< Cube storage image, Rg16Unorm format, write only.
#define WFImgBufferRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImgBuffer	//!< Buffer storage image, Rg16Unorm format, write only.
#define WFImg1DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg1DArray	//!< 1D array storage image, Rg16Unorm format, write only.
#define WFImg2DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg2DArray	//!< 2D array storage image, Rg16Unorm format, write only.
#define WFImgCubeArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImgCubeArray	//!< Cube array storage image, Rg16Unorm format, write only.
#define WFImg2DMSRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg2DMS	//!< 2D multisampled storage image, Rg16Unorm format, write only.
#define WFImg2DMSArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rg16Unorm format, write only.
#define WFImg1DRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg1D	//!< 1D storage image, Rg8Unorm format, write only.
#define WFImg2DRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg2D	//!< 2D storage image, Rg8Unorm format, write only.
#define WFImg3DRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg3D	//!< 3D storage image, Rg8Unorm format, write only.
#define WFImgCubeRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImgCube	//!< Cube storage image, Rg8Unorm format, write only.
#define WFImgBufferRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImgBuffer	//!< Buffer storage image, Rg8Unorm format, write only.
#define WFImg1DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg1DArray	//!< 1D array storage image, Rg8Unorm format, write only.
#define WFImg2DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg2DArray	//!< 2D array storage image, Rg8Unorm format, write only.
#define WFImgCubeArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImgCubeArray	//!< Cube array storage image, Rg8Unorm format, write only.
#define WFImg2DMSRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg2DMS	//!< 2D multisampled storage image, Rg8Unorm format, write only.
#define WFImg2DMSArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, Rg8Unorm format, write only.

#define WIImg1DRg8 ast::type::ImageFormat::eRg8i, WImg1D	//!< 1D storage image, Rg8i format, write only.
#define WIImg2DRg8 ast::type::ImageFormat::eRg8i, WImg2D	//!< 2D storage image, Rg8i format, write only.
#define WIImg3DRg8 ast::type::ImageFormat::eRg8i, WImg3D	//!< 3D storage image, Rg8i format, write only.
#define WIImgCubeRg8 ast::type::ImageFormat::eRg8i, WImgCube	//!< Cube storage image, Rg8i format, write only.
#define WIImgBufferRg8 ast::type::ImageFormat::eRg8i, WImgBuffer	//!< Buffer storage image, Rg8i format, write only.
#define WIImg1DArrayRg8 ast::type::ImageFormat::eRg8i, WImg1DArray	//!< 1D array storage image, Rg8i format, write only.
#define WIImg2DArrayRg8 ast::type::ImageFormat::eRg8i, WImg2DArray	//!< 2D array storage image, Rg8i format, write only.
#define WIImgCubeArrayRg8 ast::type::ImageFormat::eRg8i, WImgCubeArray	//!< Cube array storage image, Rg8i format, write only.
#define WIImg2DMSRg8 ast::type::ImageFormat::eRg8i, WImg2DMS	//!< 2D multisampled storage image, Rg8i format, write only.
#define WIImg2DMSArrayRg8 ast::type::ImageFormat::eRg8i, WImg2DMSArray	//!< 2D multisampled array storage image, Rg8i format, write only.
#define WIImg1DRg16 ast::type::ImageFormat::eRg16i, WImg1D	//!< 1D storage image, Rg16i format, write only.
#define WIImg2DRg16 ast::type::ImageFormat::eRg16i, WImg2D	//!< 2D storage image, Rg16i format, write only.
#define WIImg3DRg16 ast::type::ImageFormat::eRg16i, WImg3D	//!< 3D storage image, Rg16i format, write only.
#define WIImgCubeRg16 ast::type::ImageFormat::eRg16i, WImgCube	//!< Cube storage image, Rg16i format, write only.
#define WIImgBufferRg16 ast::type::ImageFormat::eRg16i, WImgBuffer	//!< Buffer storage image, Rg16i format, write only.
#define WIImg1DArrayRg16 ast::type::ImageFormat::eRg16i, WImg1DArray	//!< 1D array storage image, Rg16i format, write only.
#define WIImg2DArrayRg16 ast::type::ImageFormat::eRg16i, WImg2DArray	//!< 2D array storage image, Rg16i format, write only.
#define WIImgCubeArrayRg16 ast::type::ImageFormat::eRg16i, WImgCubeArray	//!< Cube array storage image, Rg16i format, write only.
#define WIImg2DMSRg16 ast::type::ImageFormat::eRg16i, WImg2DMS	//!< 2D multisampled storage image, Rg16i format, write only.
#define WIImg2DMSArrayRg16 ast::type::ImageFormat::eRg16i, WImg2DMSArray	//!< 2D multisampled array storage image, Rg16i format, write only.
#define WIImg1DRg32 ast::type::ImageFormat::eRg32i, WImg1D	//!< 1D storage image, Rg32i format, write only.
#define WIImg2DRg32 ast::type::ImageFormat::eRg32i, WImg2D	//!< 2D storage image, Rg32i format, write only.
#define WIImg3DRg32 ast::type::ImageFormat::eRg32i, WImg3D	//!< 3D storage image, Rg32i format, write only.
#define WIImgCubeRg32 ast::type::ImageFormat::eRg32i, WImgCube	//!< Cube storage image, Rg32i format, write only.
#define WIImgBufferRg32 ast::type::ImageFormat::eRg32i, WImgBuffer	//!< Buffer storage image, Rg32i format, write only.
#define WIImg1DArrayRg32 ast::type::ImageFormat::eRg32i, WImg1DArray	//!< 1D array storage image, Rg32i format, write only.
#define WIImg2DArrayRg32 ast::type::ImageFormat::eRg32i, WImg2DArray	//!< 2D array storage image, Rg32i format, write only.
#define WIImgCubeArrayRg32 ast::type::ImageFormat::eRg32i, WImgCubeArray	//!< Cube array storage image, Rg32i format, write only.
#define WIImg2DMSRg32 ast::type::ImageFormat::eRg32i, WImg2DMS	//!< 2D multisampled storage image, Rg32i format, write only.
#define WIImg2DMSArrayRg32 ast::type::ImageFormat::eRg32i, WImg2DMSArray	//!< 2D multisampled array storage image, Rg32i format, write only.

#define WUImg1DRg8 ast::type::ImageFormat::eRg8u, WImg1D	//!< 1D storage image, Rg8u format, write only.
#define WUImg2DRg8 ast::type::ImageFormat::eRg8u, WImg2D	//!< 2D storage image, Rg8u format, write only.
#define WUImg3DRg8 ast::type::ImageFormat::eRg8u, WImg3D	//!< 3D storage image, Rg8u format, write only.
#define WUImgCubeRg8 ast::type::ImageFormat::eRg8u, WImgCube	//!< Cube storage image, Rg8u format, write only.
#define WUImgBufferRg8 ast::type::ImageFormat::eRg8u, WImgBuffer	//!< Buffer storage image, Rg8u format, write only.
#define WUImg1DArrayRg8 ast::type::ImageFormat::eRg8u, WImg1DArray	//!< 1D array storage image, Rg8u format, write only.
#define WUImg2DArrayRg8 ast::type::ImageFormat::eRg8u, WImg2DArray	//!< 2D array storage image, Rg8u format, write only.
#define WUImgCubeArrayRg8 ast::type::ImageFormat::eRg8u, WImgCubeArray	//!< Cube array storage image, Rg8u format, write only.
#define WUImg2DMSRg8 ast::type::ImageFormat::eRg8u, WImg2DMS	//!< 2D multisampled storage image, Rg8u format, write only.
#define WUImg2DMSArrayRg8 ast::type::ImageFormat::eRg8u, WImg2DMSArray	//!< 2D multisampled array storage image, Rg8u format, write only.
#define WUImg1DRg16 ast::type::ImageFormat::eRg16u, WImg1D	//!< 1D storage image, Rg16u format, write only.
#define WUImg2DRg16 ast::type::ImageFormat::eRg16u, WImg2D	//!< 2D storage image, Rg16u format, write only.
#define WUImg3DRg16 ast::type::ImageFormat::eRg16u, WImg3D	//!< 3D storage image, Rg16u format, write only.
#define WUImgCubeRg16 ast::type::ImageFormat::eRg16u, WImgCube	//!< Cube storage image, Rg16u format, write only.
#define WUImgBufferRg16 ast::type::ImageFormat::eRg16u, WImgBuffer	//!< Buffer storage image, Rg16u format, write only.
#define WUImg1DArrayRg16 ast::type::ImageFormat::eRg16u, WImg1DArray	//!< 1D array storage image, Rg16u format, write only.
#define WUImg2DArrayRg16 ast::type::ImageFormat::eRg16u, WImg2DArray	//!< 2D array storage image, Rg16u format, write only.
#define WUImgCubeArrayRg16 ast::type::ImageFormat::eRg16u, WImgCubeArray	//!< Cube array storage image, Rg16u format, write only.
#define WUImg2DMSRg16 ast::type::ImageFormat::eRg16u, WImg2DMS	//!< 2D multisampled storage image, Rg16u format, write only.
#define WUImg2DMSArrayRg16 ast::type::ImageFormat::eRg16u, WImg2DMSArray	//!< 2D multisampled array storage image, Rg16u format, write only.
#define WUImg1DRg32 ast::type::ImageFormat::eRg32u, WImg1D	//!< 1D storage image, Rg32u format, write only.
#define WUImg2DRg32 ast::type::ImageFormat::eRg32u, WImg2D	//!< 2D storage image, Rg32u format, write only.
#define WUImg3DRg32 ast::type::ImageFormat::eRg32u, WImg3D	//!< 3D storage image, Rg32u format, write only.
#define WUImgCubeRg32 ast::type::ImageFormat::eRg32u, WImgCube	//!< Cube storage image, Rg32u format, write only.
#define WUImgBufferRg32 ast::type::ImageFormat::eRg32u, WImgBuffer	//!< Buffer storage image, Rg32u format, write only.
#define WUImg1DArrayRg32 ast::type::ImageFormat::eRg32u, WImg1DArray	//!< 1D array storage image, Rg32u format, write only.
#define WUImg2DArrayRg32 ast::type::ImageFormat::eRg32u, WImg2DArray	//!< 2D array storage image, Rg32u format, write only.
#define WUImgCubeArrayRg32 ast::type::ImageFormat::eRg32u, WImgCubeArray	//!< Cube array storage image, Rg32u format, write only.
#define WUImg2DMSRg32 ast::type::ImageFormat::eRg32u, WImg2DMS	//!< 2D multisampled storage image, Rg32u format, write only.
#define WUImg2DMSArrayRg32 ast::type::ImageFormat::eRg32u, WImg2DMSArray	//!< 2D multisampled array storage image, Rg32u format, write only.

#define WImg1DR ast::type::ImageFormat::eRTypeless, WImg1D	//!< 1D storage image, RTypeless format, write only.
#define WImg2DR ast::type::ImageFormat::eRTypeless, WImg2D	//!< 2D storage image, RTypeless format, write only.
#define WImg3DR ast::type::ImageFormat::eRTypeless, WImg3D	//!< 3D storage image, RTypeless format, write only.
#define WImgCubeR ast::type::ImageFormat::eRTypeless, WImgCube	//!< Cube storage image, RTypeless format, write only.
#define WImgBufferR ast::type::ImageFormat::eRTypeless, WImgBuffer	//!< Buffer storage image, RTypeless format, write only.
#define WImg1DArrayR ast::type::ImageFormat::eRTypeless, WImg1DArray	//!< 1D array storage image, RTypeless format, write only.
#define WImg2DArrayR ast::type::ImageFormat::eRTypeless, WImg2DArray	//!< 2D array storage image, RTypeless format, write only.
#define WImgCubeArrayR ast::type::ImageFormat::eRTypeless, WImgCubeArray	//!< Cube array storage image, RTypeless format, write only.
#define WImg2DMSR ast::type::ImageFormat::eRTypeless, WImg2DMS	//!< 2D multisampled storage image, RTypeless format, write only.
#define WImg2DMSArrayR ast::type::ImageFormat::eRTypeless, WImg2DMSArray	//!< 2D multisampled array storage image, RTypeless format, write only.

#define WFImg1DR16 ast::type::ImageFormat::eR16f, WImg1D	//!< 1D storage image, R16f format, write only.
#define WFImg2DR16 ast::type::ImageFormat::eR16f, WImg2D	//!< 2D storage image, R16f format, write only.
#define WFImg3DR16 ast::type::ImageFormat::eR16f, WImg3D	//!< 3D storage image, R16f format, write only.
#define WFImgCubeR16 ast::type::ImageFormat::eR16f, WImgCube	//!< Cube storage image, R16f format, write only.
#define WFImgBufferR16 ast::type::ImageFormat::eR16f, WImgBuffer	//!< Buffer storage image, R16f format, write only.
#define WFImg1DArrayR16 ast::type::ImageFormat::eR16f, WImg1DArray	//!< 1D array storage image, R16f format, write only.
#define WFImg2DArrayR16 ast::type::ImageFormat::eR16f, WImg2DArray	//!< 2D array storage image, R16f format, write only.
#define WFImgCubeArrayR16 ast::type::ImageFormat::eR16f, WImgCubeArray	//!< Cube array storage image, R16f format, write only.
#define WFImg2DMSR16 ast::type::ImageFormat::eR16f, WImg2DMS	//!< 2D multisampled storage image, R16f format, write only.
#define WFImg2DMSArrayR16 ast::type::ImageFormat::eR16f, WImg2DMSArray	//!< 2D multisampled array storage image, R16f format, write only.
#define WFImg1DR32 ast::type::ImageFormat::eR32f, WImg1D	//!< 1D storage image, R32f format, write only.
#define WFImg2DR32 ast::type::ImageFormat::eR32f, WImg2D	//!< 2D storage image, R32f format, write only.
#define WFImg3DR32 ast::type::ImageFormat::eR32f, WImg3D	//!< 3D storage image, R32f format, write only.
#define WFImgCubeR32 ast::type::ImageFormat::eR32f, WImgCube	//!< Cube storage image, R32f format, write only.
#define WFImgBufferR32 ast::type::ImageFormat::eR32f, WImgBuffer	//!< Buffer storage image, R32f format, write only.
#define WFImg1DArrayR32 ast::type::ImageFormat::eR32f, WImg1DArray	//!< 1D array storage image, R32f format, write only.
#define WFImg2DArrayR32 ast::type::ImageFormat::eR32f, WImg2DArray	//!< 2D array storage image, R32f format, write only.
#define WFImgCubeArrayR32 ast::type::ImageFormat::eR32f, WImgCubeArray	//!< Cube array storage image, R32f format, write only.
#define WFImg2DMSR32 ast::type::ImageFormat::eR32f, WImg2DMS	//!< 2D multisampled storage image, R32f format, write only.
#define WFImg2DMSArrayR32 ast::type::ImageFormat::eR32f, WImg2DMSArray	//!< 2D multisampled array storage image, R32f format, write only.
#define WFImg1DR16Snorm ast::type::ImageFormat::eR16Snorm, WImg1D	//!< 1D storage image, R16Snorm format, write only.
#define WFImg2DR16Snorm ast::type::ImageFormat::eR16Snorm, WImg2D	//!< 2D storage image, R16Snorm format, write only.
#define WFImg3DR16Snorm ast::type::ImageFormat::eR16Snorm, WImg3D	//!< 3D storage image, R16Snorm format, write only.
#define WFImgCubeR16Snorm ast::type::ImageFormat::eR16Snorm, WImgCube	//!< Cube storage image, R16Snorm format, write only.
#define WFImgBufferR16Snorm ast::type::ImageFormat::eR16Snorm, WImgBuffer	//!< Buffer storage image, R16Snorm format, write only.
#define WFImg1DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, WImg1DArray	//!< 1D array storage image, R16Snorm format, write only.
#define WFImg2DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, WImg2DArray	//!< 2D array storage image, R16Snorm format, write only.
#define WFImgCubeArrayR16Snorm ast::type::ImageFormat::eR16Snorm, WImgCubeArray	//!< Cube array storage image, R16Snorm format, write only.
#define WFImg2DMSR16Snorm ast::type::ImageFormat::eR16Snorm, WImg2DMS	//!< 2D multisampled storage image, R16Snorm format, write only.
#define WFImg2DMSArrayR16Snorm ast::type::ImageFormat::eR16Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, R16Snorm format, write only.
#define WFImg1DR8Snorm ast::type::ImageFormat::eR8Snorm, WImg1D	//!< 1D storage image, R8Snorm format, write only.
#define WFImg2DR8Snorm ast::type::ImageFormat::eR8Snorm, WImg2D	//!< 2D storage image, R8Snorm format, write only.
#define WFImg3DR8Snorm ast::type::ImageFormat::eR8Snorm, WImg3D	//!< 3D storage image, R8Snorm format, write only.
#define WFImgCubeR8Snorm ast::type::ImageFormat::eR8Snorm, WImgCube	//!< Cube storage image, R8Snorm format, write only.
#define WFImgBufferR8Snorm ast::type::ImageFormat::eR8Snorm, WImgBuffer	//!< Buffer storage image, R8Snorm format, write only.
#define WFImg1DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, WImg1DArray	//!< 1D array storage image, R8Snorm format, write only.
#define WFImg2DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, WImg2DArray	//!< 2D array storage image, R8Snorm format, write only.
#define WFImgCubeArrayR8Snorm ast::type::ImageFormat::eR8Snorm, WImgCubeArray	//!< Cube array storage image, R8Snorm format, write only.
#define WFImg2DMSR8Snorm ast::type::ImageFormat::eR8Snorm, WImg2DMS	//!< 2D multisampled storage image, R8Snorm format, write only.
#define WFImg2DMSArrayR8Snorm ast::type::ImageFormat::eR8Snorm, WImg2DMSArray	//!< 2D multisampled array storage image, R8Snorm format, write only.
#define WFImg1DR16Unorm ast::type::ImageFormat::eR16Unorm, WImg1D	//!< 1D storage image, R16Unorm format, write only.
#define WFImg2DR16Unorm ast::type::ImageFormat::eR16Unorm, WImg2D	//!< 2D storage image, R16Unorm format, write only.
#define WFImg3DR16Unorm ast::type::ImageFormat::eR16Unorm, WImg3D	//!< 3D storage image, R16Unorm format, write only.
#define WFImgCubeR16Unorm ast::type::ImageFormat::eR16Unorm, WImgCube	//!< Cube storage image, R16Unorm format, write only.
#define WFImgBufferR16Unorm ast::type::ImageFormat::eR16Unorm, WImgBuffer	//!< Buffer storage image, R16Unorm format, write only.
#define WFImg1DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, WImg1DArray	//!< 1D array storage image, R16Unorm format, write only.
#define WFImg2DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, WImg2DArray	//!< 2D array storage image, R16Unorm format, write only.
#define WFImgCubeArrayR16Unorm ast::type::ImageFormat::eR16Unorm, WImgCubeArray	//!< Cube array storage image, R16Unorm format, write only.
#define WFImg2DMSR16Unorm ast::type::ImageFormat::eR16Unorm, WImg2DMS	//!< 2D multisampled storage image, R16Unorm format, write only.
#define WFImg2DMSArrayR16Unorm ast::type::ImageFormat::eR16Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, R16Unorm format, write only.
#define WFImg1DR8Unorm ast::type::ImageFormat::eR8Unorm, WImg1D	//!< 1D storage image, R8Unorm format, write only.
#define WFImg2DR8Unorm ast::type::ImageFormat::eR8Unorm, WImg2D	//!< 2D storage image, R8Unorm format, write only.
#define WFImg3DR8Unorm ast::type::ImageFormat::eR8Unorm, WImg3D	//!< 3D storage image, R8Unorm format, write only.
#define WFImgCubeR8Unorm ast::type::ImageFormat::eR8Unorm, WImgCube	//!< Cube storage image, R8Unorm format, write only.
#define WFImgBufferR8Unorm ast::type::ImageFormat::eR8Unorm, WImgBuffer	//!< Buffer storage image, R8Unorm format, write only.
#define WFImg1DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, WImg1DArray	//!< 1D array storage image, R8Unorm format, write only.
#define WFImg2DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, WImg2DArray	//!< 2D array storage image, R8Unorm format, write only.
#define WFImgCubeArrayR8Unorm ast::type::ImageFormat::eR8Unorm, WImgCubeArray	//!< Cube array storage image, R8Unorm format, write only.
#define WFImg2DMSR8Unorm ast::type::ImageFormat::eR8Unorm, WImg2DMS	//!< 2D multisampled storage image, R8Unorm format, write only.
#define WFImg2DMSArrayR8Unorm ast::type::ImageFormat::eR8Unorm, WImg2DMSArray	//!< 2D multisampled array storage image, R8Unorm format, write only.

#define WIImg1DR8 ast::type::ImageFormat::eR8i, WImg1D	//!< 1D storage image, R8i format, write only.
#define WIImg2DR8 ast::type::ImageFormat::eR8i, WImg2D	//!< 2D storage image, R8i format, write only.
#define WIImg3DR8 ast::type::ImageFormat::eR8i, WImg3D	//!< 3D storage image, R8i format, write only.
#define WIImgCubeR8 ast::type::ImageFormat::eR8i, WImgCube	//!< Cube storage image, R8i format, write only.
#define WIImgBufferR8 ast::type::ImageFormat::eR8i, WImgBuffer	//!< Buffer storage image, R8i format, write only.
#define WIImg1DArrayR8 ast::type::ImageFormat::eR8i, WImg1DArray	//!< 1D array storage image, R8i format, write only.
#define WIImg2DArrayR8 ast::type::ImageFormat::eR8i, WImg2DArray	//!< 2D array storage image, R8i format, write only.
#define WIImgCubeArrayR8 ast::type::ImageFormat::eR8i, WImgCubeArray	//!< Cube array storage image, R8i format, write only.
#define WIImg2DMSR8 ast::type::ImageFormat::eR8i, WImg2DMS	//!< 2D multisampled storage image, R8i format, write only.
#define WIImg2DMSArrayR8 ast::type::ImageFormat::eR8i, WImg2DMSArray	//!< 2D multisampled array storage image, R8i format, write only.
#define WIImg1DR16 ast::type::ImageFormat::eR16i, WImg1D	//!< 1D storage image, R16i format, write only.
#define WIImg2DR16 ast::type::ImageFormat::eR16i, WImg2D	//!< 2D storage image, R16i format, write only.
#define WIImg3DR16 ast::type::ImageFormat::eR16i, WImg3D	//!< 3D storage image, R16i format, write only.
#define WIImgCubeR16 ast::type::ImageFormat::eR16i, WImgCube	//!< Cube storage image, R16i format, write only.
#define WIImgBufferR16 ast::type::ImageFormat::eR16i, WImgBuffer	//!< Buffer storage image, R16i format, write only.
#define WIImg1DArrayR16 ast::type::ImageFormat::eR16i, WImg1DArray	//!< 1D array storage image, R16i format, write only.
#define WIImg2DArrayR16 ast::type::ImageFormat::eR16i, WImg2DArray	//!< 2D array storage image, R16i format, write only.
#define WIImgCubeArrayR16 ast::type::ImageFormat::eR16i, WImgCubeArray	//!< Cube array storage image, R16i format, write only.
#define WIImg2DMSR16 ast::type::ImageFormat::eR16i, WImg2DMS	//!< 2D multisampled storage image, R16i format, write only.
#define WIImg2DMSArrayR16 ast::type::ImageFormat::eR16i, WImg2DMSArray	//!< 2D multisampled array storage image, R16i format, write only.
#define WIImg1DR32 ast::type::ImageFormat::eR32i, WImg1D	//!< 1D storage image, R32i format, write only.
#define WIImg2DR32 ast::type::ImageFormat::eR32i, WImg2D	//!< 2D storage image, R32i format, write only.
#define WIImg3DR32 ast::type::ImageFormat::eR32i, WImg3D	//!< 3D storage image, R32i format, write only.
#define WIImgCubeR32 ast::type::ImageFormat::eR32i, WImgCube	//!< Cube storage image, R32i format, write only.
#define WIImgBufferR32 ast::type::ImageFormat::eR32i, WImgBuffer	//!< Buffer storage image, R32i format, write only.
#define WIImg1DArrayR32 ast::type::ImageFormat::eR32i, WImg1DArray	//!< 1D array storage image, R32i format, write only.
#define WIImg2DArrayR32 ast::type::ImageFormat::eR32i, WImg2DArray	//!< 2D array storage image, R32i format, write only.
#define WIImgCubeArrayR32 ast::type::ImageFormat::eR32i, WImgCubeArray	//!< Cube array storage image, R32i format, write only.
#define WIImg2DMSR32 ast::type::ImageFormat::eR32i, WImg2DMS	//!< 2D multisampled storage image, R32i format, write only.
#define WIImg2DMSArrayR32 ast::type::ImageFormat::eR32i, WImg2DMSArray	//!< 2D multisampled array storage image, R32i format, write only.

#define WUImg1DR8 ast::type::ImageFormat::eR8u, WImg1D	//!< 1D storage image, R8u format, write only.
#define WUImg2DR8 ast::type::ImageFormat::eR8u, WImg2D	//!< 2D storage image, R8u format, write only.
#define WUImg3DR8 ast::type::ImageFormat::eR8u, WImg3D	//!< 3D storage image, R8u format, write only.
#define WUImgCubeR8 ast::type::ImageFormat::eR8u, WImgCube	//!< Cube storage image, R8u format, write only.
#define WUImgBufferR8 ast::type::ImageFormat::eR8u, WImgBuffer	//!< Buffer storage image, R8u format, write only.
#define WUImg1DArrayR8 ast::type::ImageFormat::eR8u, WImg1DArray	//!< 1D array storage image, R8u format, write only.
#define WUImg2DArrayR8 ast::type::ImageFormat::eR8u, WImg2DArray	//!< 2D array storage image, R8u format, write only.
#define WUImgCubeArrayR8 ast::type::ImageFormat::eR8u, WImgCubeArray	//!< Cube array storage image, R8u format, write only.
#define WUImg2DMSR8 ast::type::ImageFormat::eR8u, WImg2DMS	//!< 2D multisampled storage image, R8u format, write only.
#define WUImg2DMSArrayR8 ast::type::ImageFormat::eR8u, WImg2DMSArray	//!< 2D multisampled array storage image, R8u format, write only.
#define WUImg1DR16 ast::type::ImageFormat::eR16u, WImg1D	//!< 1D storage image, R16u format, write only.
#define WUImg2DR16 ast::type::ImageFormat::eR16u, WImg2D	//!< 2D storage image, R16u format, write only.
#define WUImg3DR16 ast::type::ImageFormat::eR16u, WImg3D	//!< 3D storage image, R16u format, write only.
#define WUImgCubeR16 ast::type::ImageFormat::eR16u, WImgCube	//!< Cube storage image, R16u format, write only.
#define WUImgBufferR16 ast::type::ImageFormat::eR16u, WImgBuffer	//!< Buffer storage image, R16u format, write only.
#define WUImg1DArrayR16 ast::type::ImageFormat::eR16u, WImg1DArray	//!< 1D array storage image, R16u format, write only.
#define WUImg2DArrayR16 ast::type::ImageFormat::eR16u, WImg2DArray	//!< 2D array storage image, R16u format, write only.
#define WUImgCubeArrayR16 ast::type::ImageFormat::eR16u, WImgCubeArray	//!< Cube array storage image, R16u format, write only.
#define WUImg2DMSR16 ast::type::ImageFormat::eR16u, WImg2DMS	//!< 2D multisampled storage image, R16u format, write only.
#define WUImg2DMSArrayR16 ast::type::ImageFormat::eR16u, WImg2DMSArray	//!< 2D multisampled array storage image, R16u format, write only.
#define WUImg1DR32 ast::type::ImageFormat::eR32u, WImg1D	//!< 1D storage image, R32u format, write only.
#define WUImg2DR32 ast::type::ImageFormat::eR32u, WImg2D	//!< 2D storage image, R32u format, write only.
#define WUImg3DR32 ast::type::ImageFormat::eR32u, WImg3D	//!< 3D storage image, R32u format, write only.
#define WUImgCubeR32 ast::type::ImageFormat::eR32u, WImgCube	//!< Cube storage image, R32u format, write only.
#define WUImgBufferR32 ast::type::ImageFormat::eR32u, WImgBuffer	//!< Buffer storage image, R32u format, write only.
#define WUImg1DArrayR32 ast::type::ImageFormat::eR32u, WImg1DArray	//!< 1D array storage image, R32u format, write only.
#define WUImg2DArrayR32 ast::type::ImageFormat::eR32u, WImg2DArray	//!< 2D array storage image, R32u format, write only.
#define WUImgCubeArrayR32 ast::type::ImageFormat::eR32u, WImgCubeArray	//!< Cube array storage image, R32u format, write only.
#define WUImg2DMSR32 ast::type::ImageFormat::eR32u, WImg2DMS	//!< 2D multisampled storage image, R32u format, write only.
#define WUImg2DMSArrayR32 ast::type::ImageFormat::eR32u, WImg2DMSArray	//!< 2D multisampled array storage image, R32u format, write only.

#define RWImg1D ast::type::AccessKind::eReadWrite, Img1DBase	//!< 1D image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg2D ast::type::AccessKind::eReadWrite, Img2DBase	//!< 2D image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg3D ast::type::AccessKind::eReadWrite, Img3DBase	//!< 3D image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImgCube ast::type::AccessKind::eReadWrite, ImgCubeBase	//!< Cube image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImgBuffer ast::type::AccessKind::eReadWrite, ImgBufferBase	//!< Buffer image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg1DArray ast::type::AccessKind::eReadWrite, Img1DArrayBase	//!< 1D array image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg2DArray ast::type::AccessKind::eReadWrite, Img2DArrayBase	//!< 2D array image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImgCubeArray ast::type::AccessKind::eReadWrite, ImgCubeArrayBase	//!< Cube array image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg2DMS ast::type::AccessKind::eReadWrite, Img2DMSBase	//!< 2D multisampled image, read/write: access, dimension, arrayed and multisampled arguments.
#define RWImg2DMSArray ast::type::AccessKind::eReadWrite, Img2DMSArrayBase	//!< 2D multisampled array image, read/write: access, dimension, arrayed and multisampled arguments.

#define RWFImg1DRgba16 ast::type::ImageFormat::eRgba16f, RWImg1D	//!< 1D storage image, Rgba16f format, read/write.
#define RWFImg2DRgba16 ast::type::ImageFormat::eRgba16f, RWImg2D	//!< 2D storage image, Rgba16f format, read/write.
#define RWFImg3DRgba16 ast::type::ImageFormat::eRgba16f, RWImg3D	//!< 3D storage image, Rgba16f format, read/write.
#define RWFImgCubeRgba16 ast::type::ImageFormat::eRgba16f, RWImgCube	//!< Cube storage image, Rgba16f format, read/write.
#define RWFImgBufferRgba16 ast::type::ImageFormat::eRgba16f, RWImgBuffer	//!< Buffer storage image, Rgba16f format, read/write.
#define RWFImg1DArrayRgba16 ast::type::ImageFormat::eRgba16f, RWImg1DArray	//!< 1D array storage image, Rgba16f format, read/write.
#define RWFImg2DArrayRgba16 ast::type::ImageFormat::eRgba16f, RWImg2DArray	//!< 2D array storage image, Rgba16f format, read/write.
#define RWFImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16f, RWImgCubeArray	//!< Cube array storage image, Rgba16f format, read/write.
#define RWFImg2DMSRgba16 ast::type::ImageFormat::eRgba16f, RWImg2DMS	//!< 2D multisampled storage image, Rgba16f format, read/write.
#define RWFImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16f, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba16f format, read/write.
#define RWFImg1DRgba32 ast::type::ImageFormat::eRgba32f, RWImg1D	//!< 1D storage image, Rgba32f format, read/write.
#define RWFImg2DRgba32 ast::type::ImageFormat::eRgba32f, RWImg2D	//!< 2D storage image, Rgba32f format, read/write.
#define RWFImg3DRgba32 ast::type::ImageFormat::eRgba32f, RWImg3D	//!< 3D storage image, Rgba32f format, read/write.
#define RWFImgCubeRgba32 ast::type::ImageFormat::eRgba32f, RWImgCube	//!< Cube storage image, Rgba32f format, read/write.
#define RWFImgBufferRgba32 ast::type::ImageFormat::eRgba32f, RWImgBuffer	//!< Buffer storage image, Rgba32f format, read/write.
#define RWFImg1DArrayRgba32 ast::type::ImageFormat::eRgba32f, RWImg1DArray	//!< 1D array storage image, Rgba32f format, read/write.
#define RWFImg2DArrayRgba32 ast::type::ImageFormat::eRgba32f, RWImg2DArray	//!< 2D array storage image, Rgba32f format, read/write.
#define RWFImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32f, RWImgCubeArray	//!< Cube array storage image, Rgba32f format, read/write.
#define RWFImg2DMSRgba32 ast::type::ImageFormat::eRgba32f, RWImg2DMS	//!< 2D multisampled storage image, Rgba32f format, read/write.
#define RWFImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32f, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba32f format, read/write.
#define RWFImg1DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg1D	//!< 1D storage image, Rgba16Snorm format, read/write.
#define RWFImg2DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg2D	//!< 2D storage image, Rgba16Snorm format, read/write.
#define RWFImg3DRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg3D	//!< 3D storage image, Rgba16Snorm format, read/write.
#define RWFImgCubeRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImgCube	//!< Cube storage image, Rgba16Snorm format, read/write.
#define RWFImgBufferRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImgBuffer	//!< Buffer storage image, Rgba16Snorm format, read/write.
#define RWFImg1DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg1DArray	//!< 1D array storage image, Rgba16Snorm format, read/write.
#define RWFImg2DArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg2DArray	//!< 2D array storage image, Rgba16Snorm format, read/write.
#define RWFImgCubeArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImgCubeArray	//!< Cube array storage image, Rgba16Snorm format, read/write.
#define RWFImg2DMSRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg2DMS	//!< 2D multisampled storage image, Rgba16Snorm format, read/write.
#define RWFImg2DMSArrayRgba16Snorm ast::type::ImageFormat::eRgba16Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Snorm format, read/write.
#define RWFImg1DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg1D	//!< 1D storage image, Rgba8Snorm format, read/write.
#define RWFImg2DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg2D	//!< 2D storage image, Rgba8Snorm format, read/write.
#define RWFImg3DRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg3D	//!< 3D storage image, Rgba8Snorm format, read/write.
#define RWFImgCubeRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImgCube	//!< Cube storage image, Rgba8Snorm format, read/write.
#define RWFImgBufferRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImgBuffer	//!< Buffer storage image, Rgba8Snorm format, read/write.
#define RWFImg1DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg1DArray	//!< 1D array storage image, Rgba8Snorm format, read/write.
#define RWFImg2DArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg2DArray	//!< 2D array storage image, Rgba8Snorm format, read/write.
#define RWFImgCubeArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImgCubeArray	//!< Cube array storage image, Rgba8Snorm format, read/write.
#define RWFImg2DMSRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg2DMS	//!< 2D multisampled storage image, Rgba8Snorm format, read/write.
#define RWFImg2DMSArrayRgba8Snorm ast::type::ImageFormat::eRgba8Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Snorm format, read/write.
#define RWFImg1DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg1D	//!< 1D storage image, Rgba16Unorm format, read/write.
#define RWFImg2DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg2D	//!< 2D storage image, Rgba16Unorm format, read/write.
#define RWFImg3DRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg3D	//!< 3D storage image, Rgba16Unorm format, read/write.
#define RWFImgCubeRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImgCube	//!< Cube storage image, Rgba16Unorm format, read/write.
#define RWFImgBufferRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImgBuffer	//!< Buffer storage image, Rgba16Unorm format, read/write.
#define RWFImg1DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg1DArray	//!< 1D array storage image, Rgba16Unorm format, read/write.
#define RWFImg2DArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg2DArray	//!< 2D array storage image, Rgba16Unorm format, read/write.
#define RWFImgCubeArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImgCubeArray	//!< Cube array storage image, Rgba16Unorm format, read/write.
#define RWFImg2DMSRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg2DMS	//!< 2D multisampled storage image, Rgba16Unorm format, read/write.
#define RWFImg2DMSArrayRgba16Unorm ast::type::ImageFormat::eRgba16Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba16Unorm format, read/write.
#define RWFImg1DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg1D	//!< 1D storage image, Rgba8Unorm format, read/write.
#define RWFImg2DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg2D	//!< 2D storage image, Rgba8Unorm format, read/write.
#define RWFImg3DRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg3D	//!< 3D storage image, Rgba8Unorm format, read/write.
#define RWFImgCubeRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImgCube	//!< Cube storage image, Rgba8Unorm format, read/write.
#define RWFImgBufferRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImgBuffer	//!< Buffer storage image, Rgba8Unorm format, read/write.
#define RWFImg1DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg1DArray	//!< 1D array storage image, Rgba8Unorm format, read/write.
#define RWFImg2DArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg2DArray	//!< 2D array storage image, Rgba8Unorm format, read/write.
#define RWFImgCubeArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImgCubeArray	//!< Cube array storage image, Rgba8Unorm format, read/write.
#define RWFImg2DMSRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg2DMS	//!< 2D multisampled storage image, Rgba8Unorm format, read/write.
#define RWFImg2DMSArrayRgba8Unorm ast::type::ImageFormat::eRgba8Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba8Unorm format, read/write.
#define RWFImg1DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg1D	//!< 1D storage image, R11fG11fB10f format, read/write.
#define RWFImg2DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg2D	//!< 2D storage image, R11fG11fB10f format, read/write.
#define RWFImg3DR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg3D	//!< 3D storage image, R11fG11fB10f format, read/write.
#define RWFImgCubeR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImgCube	//!< Cube storage image, R11fG11fB10f format, read/write.
#define RWFImgBufferR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImgBuffer	//!< Buffer storage image, R11fG11fB10f format, read/write.
#define RWFImg1DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg1DArray	//!< 1D array storage image, R11fG11fB10f format, read/write.
#define RWFImg2DArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg2DArray	//!< 2D array storage image, R11fG11fB10f format, read/write.
#define RWFImgCubeArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImgCubeArray	//!< Cube array storage image, R11fG11fB10f format, read/write.
#define RWFImg2DMSR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg2DMS	//!< 2D multisampled storage image, R11fG11fB10f format, read/write.
#define RWFImg2DMSArrayR11fG11fB10f ast::type::ImageFormat::eR11fG11fB10f, RWImg2DMSArray	//!< 2D multisampled array storage image, R11fG11fB10f format, read/write.
#define RWFImg1DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg1D	//!< 1D storage image, Rgb10A2Unorm format, read/write.
#define RWFImg2DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg2D	//!< 2D storage image, Rgb10A2Unorm format, read/write.
#define RWFImg3DRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg3D	//!< 3D storage image, Rgb10A2Unorm format, read/write.
#define RWFImgCubeRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImgCube	//!< Cube storage image, Rgb10A2Unorm format, read/write.
#define RWFImgBufferRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImgBuffer	//!< Buffer storage image, Rgb10A2Unorm format, read/write.
#define RWFImg1DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg1DArray	//!< 1D array storage image, Rgb10A2Unorm format, read/write.
#define RWFImg2DArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg2DArray	//!< 2D array storage image, Rgb10A2Unorm format, read/write.
#define RWFImgCubeArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImgCubeArray	//!< Cube array storage image, Rgb10A2Unorm format, read/write.
#define RWFImg2DMSRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg2DMS	//!< 2D multisampled storage image, Rgb10A2Unorm format, read/write.
#define RWFImg2DMSArrayRgb10A2Unorm ast::type::ImageFormat::eRgb10A2Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2Unorm format, read/write.

#define RWIImg1DRgba8 ast::type::ImageFormat::eRgba8i, RWImg1D	//!< 1D storage image, Rgba8i format, read/write.
#define RWIImg2DRgba8 ast::type::ImageFormat::eRgba8i, RWImg2D	//!< 2D storage image, Rgba8i format, read/write.
#define RWIImg3DRgba8 ast::type::ImageFormat::eRgba8i, RWImg3D	//!< 3D storage image, Rgba8i format, read/write.
#define RWIImgCubeRgba8 ast::type::ImageFormat::eRgba8i, RWImgCube	//!< Cube storage image, Rgba8i format, read/write.
#define RWIImgBufferRgba8 ast::type::ImageFormat::eRgba8i, RWImgBuffer	//!< Buffer storage image, Rgba8i format, read/write.
#define RWIImg1DArrayRgba8 ast::type::ImageFormat::eRgba8i, RWImg1DArray	//!< 1D array storage image, Rgba8i format, read/write.
#define RWIImg2DArrayRgba8 ast::type::ImageFormat::eRgba8i, RWImg2DArray	//!< 2D array storage image, Rgba8i format, read/write.
#define RWIImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8i, RWImgCubeArray	//!< Cube array storage image, Rgba8i format, read/write.
#define RWIImg2DMSRgba8 ast::type::ImageFormat::eRgba8i, RWImg2DMS	//!< 2D multisampled storage image, Rgba8i format, read/write.
#define RWIImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba8i format, read/write.
#define RWIImg1DRgba16 ast::type::ImageFormat::eRgba16i, RWImg1D	//!< 1D storage image, Rgba16i format, read/write.
#define RWIImg2DRgba16 ast::type::ImageFormat::eRgba16i, RWImg2D	//!< 2D storage image, Rgba16i format, read/write.
#define RWIImg3DRgba16 ast::type::ImageFormat::eRgba16i, RWImg3D	//!< 3D storage image, Rgba16i format, read/write.
#define RWIImgCubeRgba16 ast::type::ImageFormat::eRgba16i, RWImgCube	//!< Cube storage image, Rgba16i format, read/write.
#define RWIImgBufferRgba16 ast::type::ImageFormat::eRgba16i, RWImgBuffer	//!< Buffer storage image, Rgba16i format, read/write.
#define RWIImg1DArrayRgba16 ast::type::ImageFormat::eRgba16i, RWImg1DArray	//!< 1D array storage image, Rgba16i format, read/write.
#define RWIImg2DArrayRgba16 ast::type::ImageFormat::eRgba16i, RWImg2DArray	//!< 2D array storage image, Rgba16i format, read/write.
#define RWIImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16i, RWImgCubeArray	//!< Cube array storage image, Rgba16i format, read/write.
#define RWIImg2DMSRgba16 ast::type::ImageFormat::eRgba16i, RWImg2DMS	//!< 2D multisampled storage image, Rgba16i format, read/write.
#define RWIImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba16i format, read/write.
#define RWIImg1DRgba32 ast::type::ImageFormat::eRgba32i, RWImg1D	//!< 1D storage image, Rgba32i format, read/write.
#define RWIImg2DRgba32 ast::type::ImageFormat::eRgba32i, RWImg2D	//!< 2D storage image, Rgba32i format, read/write.
#define RWIImg3DRgba32 ast::type::ImageFormat::eRgba32i, RWImg3D	//!< 3D storage image, Rgba32i format, read/write.
#define RWIImgCubeRgba32 ast::type::ImageFormat::eRgba32i, RWImgCube	//!< Cube storage image, Rgba32i format, read/write.
#define RWIImgBufferRgba32 ast::type::ImageFormat::eRgba32i, RWImgBuffer	//!< Buffer storage image, Rgba32i format, read/write.
#define RWIImg1DArrayRgba32 ast::type::ImageFormat::eRgba32i, RWImg1DArray	//!< 1D array storage image, Rgba32i format, read/write.
#define RWIImg2DArrayRgba32 ast::type::ImageFormat::eRgba32i, RWImg2DArray	//!< 2D array storage image, Rgba32i format, read/write.
#define RWIImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32i, RWImgCubeArray	//!< Cube array storage image, Rgba32i format, read/write.
#define RWIImg2DMSRgba32 ast::type::ImageFormat::eRgba32i, RWImg2DMS	//!< 2D multisampled storage image, Rgba32i format, read/write.
#define RWIImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba32i format, read/write.

#define RWUImg1DRgba8 ast::type::ImageFormat::eRgba8u, RWImg1D	//!< 1D storage image, Rgba8u format, read/write.
#define RWUImg2DRgba8 ast::type::ImageFormat::eRgba8u, RWImg2D	//!< 2D storage image, Rgba8u format, read/write.
#define RWUImg3DRgba8 ast::type::ImageFormat::eRgba8u, RWImg3D	//!< 3D storage image, Rgba8u format, read/write.
#define RWUImgCubeRgba8 ast::type::ImageFormat::eRgba8u, RWImgCube	//!< Cube storage image, Rgba8u format, read/write.
#define RWUImgBufferRgba8 ast::type::ImageFormat::eRgba8u, RWImgBuffer	//!< Buffer storage image, Rgba8u format, read/write.
#define RWUImg1DArrayRgba8 ast::type::ImageFormat::eRgba8u, RWImg1DArray	//!< 1D array storage image, Rgba8u format, read/write.
#define RWUImg2DArrayRgba8 ast::type::ImageFormat::eRgba8u, RWImg2DArray	//!< 2D array storage image, Rgba8u format, read/write.
#define RWUImgCubeArrayRgba8 ast::type::ImageFormat::eRgba8u, RWImgCubeArray	//!< Cube array storage image, Rgba8u format, read/write.
#define RWUImg2DMSRgba8 ast::type::ImageFormat::eRgba8u, RWImg2DMS	//!< 2D multisampled storage image, Rgba8u format, read/write.
#define RWUImg2DMSArrayRgba8 ast::type::ImageFormat::eRgba8u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba8u format, read/write.
#define RWUImg1DRgba16 ast::type::ImageFormat::eRgba16u, RWImg1D	//!< 1D storage image, Rgba16u format, read/write.
#define RWUImg2DRgba16 ast::type::ImageFormat::eRgba16u, RWImg2D	//!< 2D storage image, Rgba16u format, read/write.
#define RWUImg3DRgba16 ast::type::ImageFormat::eRgba16u, RWImg3D	//!< 3D storage image, Rgba16u format, read/write.
#define RWUImgCubeRgba16 ast::type::ImageFormat::eRgba16u, RWImgCube	//!< Cube storage image, Rgba16u format, read/write.
#define RWUImgBufferRgba16 ast::type::ImageFormat::eRgba16u, RWImgBuffer	//!< Buffer storage image, Rgba16u format, read/write.
#define RWUImg1DArrayRgba16 ast::type::ImageFormat::eRgba16u, RWImg1DArray	//!< 1D array storage image, Rgba16u format, read/write.
#define RWUImg2DArrayRgba16 ast::type::ImageFormat::eRgba16u, RWImg2DArray	//!< 2D array storage image, Rgba16u format, read/write.
#define RWUImgCubeArrayRgba16 ast::type::ImageFormat::eRgba16u, RWImgCubeArray	//!< Cube array storage image, Rgba16u format, read/write.
#define RWUImg2DMSRgba16 ast::type::ImageFormat::eRgba16u, RWImg2DMS	//!< 2D multisampled storage image, Rgba16u format, read/write.
#define RWUImg2DMSArrayRgba16 ast::type::ImageFormat::eRgba16u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba16u format, read/write.
#define RWUImg1DRgba32 ast::type::ImageFormat::eRgba32u, RWImg1D	//!< 1D storage image, Rgba32u format, read/write.
#define RWUImg2DRgba32 ast::type::ImageFormat::eRgba32u, RWImg2D	//!< 2D storage image, Rgba32u format, read/write.
#define RWUImg3DRgba32 ast::type::ImageFormat::eRgba32u, RWImg3D	//!< 3D storage image, Rgba32u format, read/write.
#define RWUImgCubeRgba32 ast::type::ImageFormat::eRgba32u, RWImgCube	//!< Cube storage image, Rgba32u format, read/write.
#define RWUImgBufferRgba32 ast::type::ImageFormat::eRgba32u, RWImgBuffer	//!< Buffer storage image, Rgba32u format, read/write.
#define RWUImg1DArrayRgba32 ast::type::ImageFormat::eRgba32u, RWImg1DArray	//!< 1D array storage image, Rgba32u format, read/write.
#define RWUImg2DArrayRgba32 ast::type::ImageFormat::eRgba32u, RWImg2DArray	//!< 2D array storage image, Rgba32u format, read/write.
#define RWUImgCubeArrayRgba32 ast::type::ImageFormat::eRgba32u, RWImgCubeArray	//!< Cube array storage image, Rgba32u format, read/write.
#define RWUImg2DMSRgba32 ast::type::ImageFormat::eRgba32u, RWImg2DMS	//!< 2D multisampled storage image, Rgba32u format, read/write.
#define RWUImg2DMSArrayRgba32 ast::type::ImageFormat::eRgba32u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgba32u format, read/write.
#define RWUImg1DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg1D	//!< 1D storage image, Rgb10A2u format, read/write.
#define RWUImg2DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg2D	//!< 2D storage image, Rgb10A2u format, read/write.
#define RWUImg3DRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg3D	//!< 3D storage image, Rgb10A2u format, read/write.
#define RWUImgCubeRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImgCube	//!< Cube storage image, Rgb10A2u format, read/write.
#define RWUImgBufferRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImgBuffer	//!< Buffer storage image, Rgb10A2u format, read/write.
#define RWUImg1DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg1DArray	//!< 1D array storage image, Rgb10A2u format, read/write.
#define RWUImg2DArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg2DArray	//!< 2D array storage image, Rgb10A2u format, read/write.
#define RWUImgCubeArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImgCubeArray	//!< Cube array storage image, Rgb10A2u format, read/write.
#define RWUImg2DMSRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg2DMS	//!< 2D multisampled storage image, Rgb10A2u format, read/write.
#define RWUImg2DMSArrayRgb10A2 ast::type::ImageFormat::eRgb10A2u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rgb10A2u format, read/write.

#define RWFImg1DRg16 ast::type::ImageFormat::eRg16f, RWImg1D	//!< 1D storage image, Rg16f format, read/write.
#define RWFImg2DRg16 ast::type::ImageFormat::eRg16f, RWImg2D	//!< 2D storage image, Rg16f format, read/write.
#define RWFImg3DRg16 ast::type::ImageFormat::eRg16f, RWImg3D	//!< 3D storage image, Rg16f format, read/write.
#define RWFImgCubeRg16 ast::type::ImageFormat::eRg16f, RWImgCube	//!< Cube storage image, Rg16f format, read/write.
#define RWFImgBufferRg16 ast::type::ImageFormat::eRg16f, RWImgBuffer	//!< Buffer storage image, Rg16f format, read/write.
#define RWFImg1DArrayRg16 ast::type::ImageFormat::eRg16f, RWImg1DArray	//!< 1D array storage image, Rg16f format, read/write.
#define RWFImg2DArrayRg16 ast::type::ImageFormat::eRg16f, RWImg2DArray	//!< 2D array storage image, Rg16f format, read/write.
#define RWFImgCubeArrayRg16 ast::type::ImageFormat::eRg16f, RWImgCubeArray	//!< Cube array storage image, Rg16f format, read/write.
#define RWFImg2DMSRg16 ast::type::ImageFormat::eRg16f, RWImg2DMS	//!< 2D multisampled storage image, Rg16f format, read/write.
#define RWFImg2DMSArrayRg16 ast::type::ImageFormat::eRg16f, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg16f format, read/write.
#define RWFImg1DRg32 ast::type::ImageFormat::eRg32f, RWImg1D	//!< 1D storage image, Rg32f format, read/write.
#define RWFImg2DRg32 ast::type::ImageFormat::eRg32f, RWImg2D	//!< 2D storage image, Rg32f format, read/write.
#define RWFImg3DRg32 ast::type::ImageFormat::eRg32f, RWImg3D	//!< 3D storage image, Rg32f format, read/write.
#define RWFImgCubeRg32 ast::type::ImageFormat::eRg32f, RWImgCube	//!< Cube storage image, Rg32f format, read/write.
#define RWFImgBufferRg32 ast::type::ImageFormat::eRg32f, RWImgBuffer	//!< Buffer storage image, Rg32f format, read/write.
#define RWFImg1DArrayRg32 ast::type::ImageFormat::eRg32f, RWImg1DArray	//!< 1D array storage image, Rg32f format, read/write.
#define RWFImg2DArrayRg32 ast::type::ImageFormat::eRg32f, RWImg2DArray	//!< 2D array storage image, Rg32f format, read/write.
#define RWFImgCubeArrayRg32 ast::type::ImageFormat::eRg32f, RWImgCubeArray	//!< Cube array storage image, Rg32f format, read/write.
#define RWFImg2DMSRg32 ast::type::ImageFormat::eRg32f, RWImg2DMS	//!< 2D multisampled storage image, Rg32f format, read/write.
#define RWFImg2DMSArrayRg32 ast::type::ImageFormat::eRg32f, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg32f format, read/write.
#define RWFImg1DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg1D	//!< 1D storage image, Rg16Snorm format, read/write.
#define RWFImg2DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg2D	//!< 2D storage image, Rg16Snorm format, read/write.
#define RWFImg3DRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg3D	//!< 3D storage image, Rg16Snorm format, read/write.
#define RWFImgCubeRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImgCube	//!< Cube storage image, Rg16Snorm format, read/write.
#define RWFImgBufferRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImgBuffer	//!< Buffer storage image, Rg16Snorm format, read/write.
#define RWFImg1DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg1DArray	//!< 1D array storage image, Rg16Snorm format, read/write.
#define RWFImg2DArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg2DArray	//!< 2D array storage image, Rg16Snorm format, read/write.
#define RWFImgCubeArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImgCubeArray	//!< Cube array storage image, Rg16Snorm format, read/write.
#define RWFImg2DMSRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg2DMS	//!< 2D multisampled storage image, Rg16Snorm format, read/write.
#define RWFImg2DMSArrayRg16Snorm ast::type::ImageFormat::eRg16Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg16Snorm format, read/write.
#define RWFImg1DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg1D	//!< 1D storage image, Rg8Snorm format, read/write.
#define RWFImg2DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg2D	//!< 2D storage image, Rg8Snorm format, read/write.
#define RWFImg3DRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg3D	//!< 3D storage image, Rg8Snorm format, read/write.
#define RWFImgCubeRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImgCube	//!< Cube storage image, Rg8Snorm format, read/write.
#define RWFImgBufferRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImgBuffer	//!< Buffer storage image, Rg8Snorm format, read/write.
#define RWFImg1DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg1DArray	//!< 1D array storage image, Rg8Snorm format, read/write.
#define RWFImg2DArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg2DArray	//!< 2D array storage image, Rg8Snorm format, read/write.
#define RWFImgCubeArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImgCubeArray	//!< Cube array storage image, Rg8Snorm format, read/write.
#define RWFImg2DMSRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg2DMS	//!< 2D multisampled storage image, Rg8Snorm format, read/write.
#define RWFImg2DMSArrayRg8Snorm ast::type::ImageFormat::eRg8Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg8Snorm format, read/write.
#define RWFImg1DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg1D	//!< 1D storage image, Rg16Unorm format, read/write.
#define RWFImg2DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg2D	//!< 2D storage image, Rg16Unorm format, read/write.
#define RWFImg3DRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg3D	//!< 3D storage image, Rg16Unorm format, read/write.
#define RWFImgCubeRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImgCube	//!< Cube storage image, Rg16Unorm format, read/write.
#define RWFImgBufferRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImgBuffer	//!< Buffer storage image, Rg16Unorm format, read/write.
#define RWFImg1DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg1DArray	//!< 1D array storage image, Rg16Unorm format, read/write.
#define RWFImg2DArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg2DArray	//!< 2D array storage image, Rg16Unorm format, read/write.
#define RWFImgCubeArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImgCubeArray	//!< Cube array storage image, Rg16Unorm format, read/write.
#define RWFImg2DMSRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg2DMS	//!< 2D multisampled storage image, Rg16Unorm format, read/write.
#define RWFImg2DMSArrayRg16Unorm ast::type::ImageFormat::eRg16Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg16Unorm format, read/write.
#define RWFImg1DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg1D	//!< 1D storage image, Rg8Unorm format, read/write.
#define RWFImg2DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg2D	//!< 2D storage image, Rg8Unorm format, read/write.
#define RWFImg3DRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg3D	//!< 3D storage image, Rg8Unorm format, read/write.
#define RWFImgCubeRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImgCube	//!< Cube storage image, Rg8Unorm format, read/write.
#define RWFImgBufferRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImgBuffer	//!< Buffer storage image, Rg8Unorm format, read/write.
#define RWFImg1DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg1DArray	//!< 1D array storage image, Rg8Unorm format, read/write.
#define RWFImg2DArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg2DArray	//!< 2D array storage image, Rg8Unorm format, read/write.
#define RWFImgCubeArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImgCubeArray	//!< Cube array storage image, Rg8Unorm format, read/write.
#define RWFImg2DMSRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg2DMS	//!< 2D multisampled storage image, Rg8Unorm format, read/write.
#define RWFImg2DMSArrayRg8Unorm ast::type::ImageFormat::eRg8Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg8Unorm format, read/write.

#define RWIImg1DRg8 ast::type::ImageFormat::eRg8i, RWImg1D	//!< 1D storage image, Rg8i format, read/write.
#define RWIImg2DRg8 ast::type::ImageFormat::eRg8i, RWImg2D	//!< 2D storage image, Rg8i format, read/write.
#define RWIImg3DRg8 ast::type::ImageFormat::eRg8i, RWImg3D	//!< 3D storage image, Rg8i format, read/write.
#define RWIImgCubeRg8 ast::type::ImageFormat::eRg8i, RWImgCube	//!< Cube storage image, Rg8i format, read/write.
#define RWIImgBufferRg8 ast::type::ImageFormat::eRg8i, RWImgBuffer	//!< Buffer storage image, Rg8i format, read/write.
#define RWIImg1DArrayRg8 ast::type::ImageFormat::eRg8i, RWImg1DArray	//!< 1D array storage image, Rg8i format, read/write.
#define RWIImg2DArrayRg8 ast::type::ImageFormat::eRg8i, RWImg2DArray	//!< 2D array storage image, Rg8i format, read/write.
#define RWIImgCubeArrayRg8 ast::type::ImageFormat::eRg8i, RWImgCubeArray	//!< Cube array storage image, Rg8i format, read/write.
#define RWIImg2DMSRg8 ast::type::ImageFormat::eRg8i, RWImg2DMS	//!< 2D multisampled storage image, Rg8i format, read/write.
#define RWIImg2DMSArrayRg8 ast::type::ImageFormat::eRg8i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg8i format, read/write.
#define RWIImg1DRg16 ast::type::ImageFormat::eRg16i, RWImg1D	//!< 1D storage image, Rg16i format, read/write.
#define RWIImg2DRg16 ast::type::ImageFormat::eRg16i, RWImg2D	//!< 2D storage image, Rg16i format, read/write.
#define RWIImg3DRg16 ast::type::ImageFormat::eRg16i, RWImg3D	//!< 3D storage image, Rg16i format, read/write.
#define RWIImgCubeRg16 ast::type::ImageFormat::eRg16i, RWImgCube	//!< Cube storage image, Rg16i format, read/write.
#define RWIImgBufferRg16 ast::type::ImageFormat::eRg16i, RWImgBuffer	//!< Buffer storage image, Rg16i format, read/write.
#define RWIImg1DArrayRg16 ast::type::ImageFormat::eRg16i, RWImg1DArray	//!< 1D array storage image, Rg16i format, read/write.
#define RWIImg2DArrayRg16 ast::type::ImageFormat::eRg16i, RWImg2DArray	//!< 2D array storage image, Rg16i format, read/write.
#define RWIImgCubeArrayRg16 ast::type::ImageFormat::eRg16i, RWImgCubeArray	//!< Cube array storage image, Rg16i format, read/write.
#define RWIImg2DMSRg16 ast::type::ImageFormat::eRg16i, RWImg2DMS	//!< 2D multisampled storage image, Rg16i format, read/write.
#define RWIImg2DMSArrayRg16 ast::type::ImageFormat::eRg16i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg16i format, read/write.
#define RWIImg1DRg32 ast::type::ImageFormat::eRg32i, RWImg1D	//!< 1D storage image, Rg32i format, read/write.
#define RWIImg2DRg32 ast::type::ImageFormat::eRg32i, RWImg2D	//!< 2D storage image, Rg32i format, read/write.
#define RWIImg3DRg32 ast::type::ImageFormat::eRg32i, RWImg3D	//!< 3D storage image, Rg32i format, read/write.
#define RWIImgCubeRg32 ast::type::ImageFormat::eRg32i, RWImgCube	//!< Cube storage image, Rg32i format, read/write.
#define RWIImgBufferRg32 ast::type::ImageFormat::eRg32i, RWImgBuffer	//!< Buffer storage image, Rg32i format, read/write.
#define RWIImg1DArrayRg32 ast::type::ImageFormat::eRg32i, RWImg1DArray	//!< 1D array storage image, Rg32i format, read/write.
#define RWIImg2DArrayRg32 ast::type::ImageFormat::eRg32i, RWImg2DArray	//!< 2D array storage image, Rg32i format, read/write.
#define RWIImgCubeArrayRg32 ast::type::ImageFormat::eRg32i, RWImgCubeArray	//!< Cube array storage image, Rg32i format, read/write.
#define RWIImg2DMSRg32 ast::type::ImageFormat::eRg32i, RWImg2DMS	//!< 2D multisampled storage image, Rg32i format, read/write.
#define RWIImg2DMSArrayRg32 ast::type::ImageFormat::eRg32i, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg32i format, read/write.

#define RWUImg1DRg8 ast::type::ImageFormat::eRg8u, RWImg1D	//!< 1D storage image, Rg8u format, read/write.
#define RWUImg2DRg8 ast::type::ImageFormat::eRg8u, RWImg2D	//!< 2D storage image, Rg8u format, read/write.
#define RWUImg3DRg8 ast::type::ImageFormat::eRg8u, RWImg3D	//!< 3D storage image, Rg8u format, read/write.
#define RWUImgCubeRg8 ast::type::ImageFormat::eRg8u, RWImgCube	//!< Cube storage image, Rg8u format, read/write.
#define RWUImgBufferRg8 ast::type::ImageFormat::eRg8u, RWImgBuffer	//!< Buffer storage image, Rg8u format, read/write.
#define RWUImg1DArrayRg8 ast::type::ImageFormat::eRg8u, RWImg1DArray	//!< 1D array storage image, Rg8u format, read/write.
#define RWUImg2DArrayRg8 ast::type::ImageFormat::eRg8u, RWImg2DArray	//!< 2D array storage image, Rg8u format, read/write.
#define RWUImgCubeArrayRg8 ast::type::ImageFormat::eRg8u, RWImgCubeArray	//!< Cube array storage image, Rg8u format, read/write.
#define RWUImg2DMSRg8 ast::type::ImageFormat::eRg8u, RWImg2DMS	//!< 2D multisampled storage image, Rg8u format, read/write.
#define RWUImg2DMSArrayRg8 ast::type::ImageFormat::eRg8u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg8u format, read/write.
#define RWUImg1DRg16 ast::type::ImageFormat::eRg16u, RWImg1D	//!< 1D storage image, Rg16u format, read/write.
#define RWUImg2DRg16 ast::type::ImageFormat::eRg16u, RWImg2D	//!< 2D storage image, Rg16u format, read/write.
#define RWUImg3DRg16 ast::type::ImageFormat::eRg16u, RWImg3D	//!< 3D storage image, Rg16u format, read/write.
#define RWUImgCubeRg16 ast::type::ImageFormat::eRg16u, RWImgCube	//!< Cube storage image, Rg16u format, read/write.
#define RWUImgBufferRg16 ast::type::ImageFormat::eRg16u, RWImgBuffer	//!< Buffer storage image, Rg16u format, read/write.
#define RWUImg1DArrayRg16 ast::type::ImageFormat::eRg16u, RWImg1DArray	//!< 1D array storage image, Rg16u format, read/write.
#define RWUImg2DArrayRg16 ast::type::ImageFormat::eRg16u, RWImg2DArray	//!< 2D array storage image, Rg16u format, read/write.
#define RWUImgCubeArrayRg16 ast::type::ImageFormat::eRg16u, RWImgCubeArray	//!< Cube array storage image, Rg16u format, read/write.
#define RWUImg2DMSRg16 ast::type::ImageFormat::eRg16u, RWImg2DMS	//!< 2D multisampled storage image, Rg16u format, read/write.
#define RWUImg2DMSArrayRg16 ast::type::ImageFormat::eRg16u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg16u format, read/write.
#define RWUImg1DRg32 ast::type::ImageFormat::eRg32u, RWImg1D	//!< 1D storage image, Rg32u format, read/write.
#define RWUImg2DRg32 ast::type::ImageFormat::eRg32u, RWImg2D	//!< 2D storage image, Rg32u format, read/write.
#define RWUImg3DRg32 ast::type::ImageFormat::eRg32u, RWImg3D	//!< 3D storage image, Rg32u format, read/write.
#define RWUImgCubeRg32 ast::type::ImageFormat::eRg32u, RWImgCube	//!< Cube storage image, Rg32u format, read/write.
#define RWUImgBufferRg32 ast::type::ImageFormat::eRg32u, RWImgBuffer	//!< Buffer storage image, Rg32u format, read/write.
#define RWUImg1DArrayRg32 ast::type::ImageFormat::eRg32u, RWImg1DArray	//!< 1D array storage image, Rg32u format, read/write.
#define RWUImg2DArrayRg32 ast::type::ImageFormat::eRg32u, RWImg2DArray	//!< 2D array storage image, Rg32u format, read/write.
#define RWUImgCubeArrayRg32 ast::type::ImageFormat::eRg32u, RWImgCubeArray	//!< Cube array storage image, Rg32u format, read/write.
#define RWUImg2DMSRg32 ast::type::ImageFormat::eRg32u, RWImg2DMS	//!< 2D multisampled storage image, Rg32u format, read/write.
#define RWUImg2DMSArrayRg32 ast::type::ImageFormat::eRg32u, RWImg2DMSArray	//!< 2D multisampled array storage image, Rg32u format, read/write.

#define RWFImg1DR16 ast::type::ImageFormat::eR16f, RWImg1D	//!< 1D storage image, R16f format, read/write.
#define RWFImg2DR16 ast::type::ImageFormat::eR16f, RWImg2D	//!< 2D storage image, R16f format, read/write.
#define RWFImg3DR16 ast::type::ImageFormat::eR16f, RWImg3D	//!< 3D storage image, R16f format, read/write.
#define RWFImgCubeR16 ast::type::ImageFormat::eR16f, RWImgCube	//!< Cube storage image, R16f format, read/write.
#define RWFImgBufferR16 ast::type::ImageFormat::eR16f, RWImgBuffer	//!< Buffer storage image, R16f format, read/write.
#define RWFImg1DArrayR16 ast::type::ImageFormat::eR16f, RWImg1DArray	//!< 1D array storage image, R16f format, read/write.
#define RWFImg2DArrayR16 ast::type::ImageFormat::eR16f, RWImg2DArray	//!< 2D array storage image, R16f format, read/write.
#define RWFImgCubeArrayR16 ast::type::ImageFormat::eR16f, RWImgCubeArray	//!< Cube array storage image, R16f format, read/write.
#define RWFImg2DMSR16 ast::type::ImageFormat::eR16f, RWImg2DMS	//!< 2D multisampled storage image, R16f format, read/write.
#define RWFImg2DMSArrayR16 ast::type::ImageFormat::eR16f, RWImg2DMSArray	//!< 2D multisampled array storage image, R16f format, read/write.
#define RWFImg1DR32 ast::type::ImageFormat::eR32f, RWImg1D	//!< 1D storage image, R32f format, read/write.
#define RWFImg2DR32 ast::type::ImageFormat::eR32f, RWImg2D	//!< 2D storage image, R32f format, read/write.
#define RWFImg3DR32 ast::type::ImageFormat::eR32f, RWImg3D	//!< 3D storage image, R32f format, read/write.
#define RWFImgCubeR32 ast::type::ImageFormat::eR32f, RWImgCube	//!< Cube storage image, R32f format, read/write.
#define RWFImgBufferR32 ast::type::ImageFormat::eR32f, RWImgBuffer	//!< Buffer storage image, R32f format, read/write.
#define RWFImg1DArrayR32 ast::type::ImageFormat::eR32f, RWImg1DArray	//!< 1D array storage image, R32f format, read/write.
#define RWFImg2DArrayR32 ast::type::ImageFormat::eR32f, RWImg2DArray	//!< 2D array storage image, R32f format, read/write.
#define RWFImgCubeArrayR32 ast::type::ImageFormat::eR32f, RWImgCubeArray	//!< Cube array storage image, R32f format, read/write.
#define RWFImg2DMSR32 ast::type::ImageFormat::eR32f, RWImg2DMS	//!< 2D multisampled storage image, R32f format, read/write.
#define RWFImg2DMSArrayR32 ast::type::ImageFormat::eR32f, RWImg2DMSArray	//!< 2D multisampled array storage image, R32f format, read/write.
#define RWFImg1DR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg1D	//!< 1D storage image, R16Snorm format, read/write.
#define RWFImg2DR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg2D	//!< 2D storage image, R16Snorm format, read/write.
#define RWFImg3DR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg3D	//!< 3D storage image, R16Snorm format, read/write.
#define RWFImgCubeR16Snorm ast::type::ImageFormat::eR16Snorm, RWImgCube	//!< Cube storage image, R16Snorm format, read/write.
#define RWFImgBufferR16Snorm ast::type::ImageFormat::eR16Snorm, RWImgBuffer	//!< Buffer storage image, R16Snorm format, read/write.
#define RWFImg1DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg1DArray	//!< 1D array storage image, R16Snorm format, read/write.
#define RWFImg2DArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg2DArray	//!< 2D array storage image, R16Snorm format, read/write.
#define RWFImgCubeArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RWImgCubeArray	//!< Cube array storage image, R16Snorm format, read/write.
#define RWFImg2DMSR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg2DMS	//!< 2D multisampled storage image, R16Snorm format, read/write.
#define RWFImg2DMSArrayR16Snorm ast::type::ImageFormat::eR16Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, R16Snorm format, read/write.
#define RWFImg1DR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg1D	//!< 1D storage image, R8Snorm format, read/write.
#define RWFImg2DR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg2D	//!< 2D storage image, R8Snorm format, read/write.
#define RWFImg3DR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg3D	//!< 3D storage image, R8Snorm format, read/write.
#define RWFImgCubeR8Snorm ast::type::ImageFormat::eR8Snorm, RWImgCube	//!< Cube storage image, R8Snorm format, read/write.
#define RWFImgBufferR8Snorm ast::type::ImageFormat::eR8Snorm, RWImgBuffer	//!< Buffer storage image, R8Snorm format, read/write.
#define RWFImg1DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg1DArray	//!< 1D array storage image, R8Snorm format, read/write.
#define RWFImg2DArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg2DArray	//!< 2D array storage image, R8Snorm format, read/write.
#define RWFImgCubeArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RWImgCubeArray	//!< Cube array storage image, R8Snorm format, read/write.
#define RWFImg2DMSR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg2DMS	//!< 2D multisampled storage image, R8Snorm format, read/write.
#define RWFImg2DMSArrayR8Snorm ast::type::ImageFormat::eR8Snorm, RWImg2DMSArray	//!< 2D multisampled array storage image, R8Snorm format, read/write.
#define RWFImg1DR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg1D	//!< 1D storage image, R16Unorm format, read/write.
#define RWFImg2DR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg2D	//!< 2D storage image, R16Unorm format, read/write.
#define RWFImg3DR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg3D	//!< 3D storage image, R16Unorm format, read/write.
#define RWFImgCubeR16Unorm ast::type::ImageFormat::eR16Unorm, RWImgCube	//!< Cube storage image, R16Unorm format, read/write.
#define RWFImgBufferR16Unorm ast::type::ImageFormat::eR16Unorm, RWImgBuffer	//!< Buffer storage image, R16Unorm format, read/write.
#define RWFImg1DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg1DArray	//!< 1D array storage image, R16Unorm format, read/write.
#define RWFImg2DArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg2DArray	//!< 2D array storage image, R16Unorm format, read/write.
#define RWFImgCubeArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RWImgCubeArray	//!< Cube array storage image, R16Unorm format, read/write.
#define RWFImg2DMSR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg2DMS	//!< 2D multisampled storage image, R16Unorm format, read/write.
#define RWFImg2DMSArrayR16Unorm ast::type::ImageFormat::eR16Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, R16Unorm format, read/write.
#define RWFImg1DR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg1D	//!< 1D storage image, R8Unorm format, read/write.
#define RWFImg2DR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg2D	//!< 2D storage image, R8Unorm format, read/write.
#define RWFImg3DR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg3D	//!< 3D storage image, R8Unorm format, read/write.
#define RWFImgCubeR8Unorm ast::type::ImageFormat::eR8Unorm, RWImgCube	//!< Cube storage image, R8Unorm format, read/write.
#define RWFImgBufferR8Unorm ast::type::ImageFormat::eR8Unorm, RWImgBuffer	//!< Buffer storage image, R8Unorm format, read/write.
#define RWFImg1DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg1DArray	//!< 1D array storage image, R8Unorm format, read/write.
#define RWFImg2DArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg2DArray	//!< 2D array storage image, R8Unorm format, read/write.
#define RWFImgCubeArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RWImgCubeArray	//!< Cube array storage image, R8Unorm format, read/write.
#define RWFImg2DMSR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg2DMS	//!< 2D multisampled storage image, R8Unorm format, read/write.
#define RWFImg2DMSArrayR8Unorm ast::type::ImageFormat::eR8Unorm, RWImg2DMSArray	//!< 2D multisampled array storage image, R8Unorm format, read/write.

#define RWIImg1DR8 ast::type::ImageFormat::eR8i, RWImg1D	//!< 1D storage image, R8i format, read/write.
#define RWIImg2DR8 ast::type::ImageFormat::eR8i, RWImg2D	//!< 2D storage image, R8i format, read/write.
#define RWIImg3DR8 ast::type::ImageFormat::eR8i, RWImg3D	//!< 3D storage image, R8i format, read/write.
#define RWIImgCubeR8 ast::type::ImageFormat::eR8i, RWImgCube	//!< Cube storage image, R8i format, read/write.
#define RWIImgBufferR8 ast::type::ImageFormat::eR8i, RWImgBuffer	//!< Buffer storage image, R8i format, read/write.
#define RWIImg1DArrayR8 ast::type::ImageFormat::eR8i, RWImg1DArray	//!< 1D array storage image, R8i format, read/write.
#define RWIImg2DArrayR8 ast::type::ImageFormat::eR8i, RWImg2DArray	//!< 2D array storage image, R8i format, read/write.
#define RWIImgCubeArrayR8 ast::type::ImageFormat::eR8i, RWImgCubeArray	//!< Cube array storage image, R8i format, read/write.
#define RWIImg2DMSR8 ast::type::ImageFormat::eR8i, RWImg2DMS	//!< 2D multisampled storage image, R8i format, read/write.
#define RWIImg2DMSArrayR8 ast::type::ImageFormat::eR8i, RWImg2DMSArray	//!< 2D multisampled array storage image, R8i format, read/write.
#define RWIImg1DR16 ast::type::ImageFormat::eR16i, RWImg1D	//!< 1D storage image, R16i format, read/write.
#define RWIImg2DR16 ast::type::ImageFormat::eR16i, RWImg2D	//!< 2D storage image, R16i format, read/write.
#define RWIImg3DR16 ast::type::ImageFormat::eR16i, RWImg3D	//!< 3D storage image, R16i format, read/write.
#define RWIImgCubeR16 ast::type::ImageFormat::eR16i, RWImgCube	//!< Cube storage image, R16i format, read/write.
#define RWIImgBufferR16 ast::type::ImageFormat::eR16i, RWImgBuffer	//!< Buffer storage image, R16i format, read/write.
#define RWIImg1DArrayR16 ast::type::ImageFormat::eR16i, RWImg1DArray	//!< 1D array storage image, R16i format, read/write.
#define RWIImg2DArrayR16 ast::type::ImageFormat::eR16i, RWImg2DArray	//!< 2D array storage image, R16i format, read/write.
#define RWIImgCubeArrayR16 ast::type::ImageFormat::eR16i, RWImgCubeArray	//!< Cube array storage image, R16i format, read/write.
#define RWIImg2DMSR16 ast::type::ImageFormat::eR16i, RWImg2DMS	//!< 2D multisampled storage image, R16i format, read/write.
#define RWIImg2DMSArrayR16 ast::type::ImageFormat::eR16i, RWImg2DMSArray	//!< 2D multisampled array storage image, R16i format, read/write.
#define RWIImg1DR32 ast::type::ImageFormat::eR32i, RWImg1D	//!< 1D storage image, R32i format, read/write.
#define RWIImg2DR32 ast::type::ImageFormat::eR32i, RWImg2D	//!< 2D storage image, R32i format, read/write.
#define RWIImg3DR32 ast::type::ImageFormat::eR32i, RWImg3D	//!< 3D storage image, R32i format, read/write.
#define RWIImgCubeR32 ast::type::ImageFormat::eR32i, RWImgCube	//!< Cube storage image, R32i format, read/write.
#define RWIImgBufferR32 ast::type::ImageFormat::eR32i, RWImgBuffer	//!< Buffer storage image, R32i format, read/write.
#define RWIImg1DArrayR32 ast::type::ImageFormat::eR32i, RWImg1DArray	//!< 1D array storage image, R32i format, read/write.
#define RWIImg2DArrayR32 ast::type::ImageFormat::eR32i, RWImg2DArray	//!< 2D array storage image, R32i format, read/write.
#define RWIImgCubeArrayR32 ast::type::ImageFormat::eR32i, RWImgCubeArray	//!< Cube array storage image, R32i format, read/write.
#define RWIImg2DMSR32 ast::type::ImageFormat::eR32i, RWImg2DMS	//!< 2D multisampled storage image, R32i format, read/write.
#define RWIImg2DMSArrayR32 ast::type::ImageFormat::eR32i, RWImg2DMSArray	//!< 2D multisampled array storage image, R32i format, read/write.

#define RWUImg1DR8 ast::type::ImageFormat::eR8u, RWImg1D	//!< 1D storage image, R8u format, read/write.
#define RWUImg2DR8 ast::type::ImageFormat::eR8u, RWImg2D	//!< 2D storage image, R8u format, read/write.
#define RWUImg3DR8 ast::type::ImageFormat::eR8u, RWImg3D	//!< 3D storage image, R8u format, read/write.
#define RWUImgCubeR8 ast::type::ImageFormat::eR8u, RWImgCube	//!< Cube storage image, R8u format, read/write.
#define RWUImgBufferR8 ast::type::ImageFormat::eR8u, RWImgBuffer	//!< Buffer storage image, R8u format, read/write.
#define RWUImg1DArrayR8 ast::type::ImageFormat::eR8u, RWImg1DArray	//!< 1D array storage image, R8u format, read/write.
#define RWUImg2DArrayR8 ast::type::ImageFormat::eR8u, RWImg2DArray	//!< 2D array storage image, R8u format, read/write.
#define RWUImgCubeArrayR8 ast::type::ImageFormat::eR8u, RWImgCubeArray	//!< Cube array storage image, R8u format, read/write.
#define RWUImg2DMSR8 ast::type::ImageFormat::eR8u, RWImg2DMS	//!< 2D multisampled storage image, R8u format, read/write.
#define RWUImg2DMSArrayR8 ast::type::ImageFormat::eR8u, RWImg2DMSArray	//!< 2D multisampled array storage image, R8u format, read/write.
#define RWUImg1DR16 ast::type::ImageFormat::eR16u, RWImg1D	//!< 1D storage image, R16u format, read/write.
#define RWUImg2DR16 ast::type::ImageFormat::eR16u, RWImg2D	//!< 2D storage image, R16u format, read/write.
#define RWUImg3DR16 ast::type::ImageFormat::eR16u, RWImg3D	//!< 3D storage image, R16u format, read/write.
#define RWUImgCubeR16 ast::type::ImageFormat::eR16u, RWImgCube	//!< Cube storage image, R16u format, read/write.
#define RWUImgBufferR16 ast::type::ImageFormat::eR16u, RWImgBuffer	//!< Buffer storage image, R16u format, read/write.
#define RWUImg1DArrayR16 ast::type::ImageFormat::eR16u, RWImg1DArray	//!< 1D array storage image, R16u format, read/write.
#define RWUImg2DArrayR16 ast::type::ImageFormat::eR16u, RWImg2DArray	//!< 2D array storage image, R16u format, read/write.
#define RWUImgCubeArrayR16 ast::type::ImageFormat::eR16u, RWImgCubeArray	//!< Cube array storage image, R16u format, read/write.
#define RWUImg2DMSR16 ast::type::ImageFormat::eR16u, RWImg2DMS	//!< 2D multisampled storage image, R16u format, read/write.
#define RWUImg2DMSArrayR16 ast::type::ImageFormat::eR16u, RWImg2DMSArray	//!< 2D multisampled array storage image, R16u format, read/write.
#define RWUImg1DR32 ast::type::ImageFormat::eR32u, RWImg1D	//!< 1D storage image, R32u format, read/write.
#define RWUImg2DR32 ast::type::ImageFormat::eR32u, RWImg2D	//!< 2D storage image, R32u format, read/write.
#define RWUImg3DR32 ast::type::ImageFormat::eR32u, RWImg3D	//!< 3D storage image, R32u format, read/write.
#define RWUImgCubeR32 ast::type::ImageFormat::eR32u, RWImgCube	//!< Cube storage image, R32u format, read/write.
#define RWUImgBufferR32 ast::type::ImageFormat::eR32u, RWImgBuffer	//!< Buffer storage image, R32u format, read/write.
#define RWUImg1DArrayR32 ast::type::ImageFormat::eR32u, RWImg1DArray	//!< 1D array storage image, R32u format, read/write.
#define RWUImg2DArrayR32 ast::type::ImageFormat::eR32u, RWImg2DArray	//!< 2D array storage image, R32u format, read/write.
#define RWUImgCubeArrayR32 ast::type::ImageFormat::eR32u, RWImgCubeArray	//!< Cube array storage image, R32u format, read/write.
#define RWUImg2DMSR32 ast::type::ImageFormat::eR32u, RWImg2DMS	//!< 2D multisampled storage image, R32u format, read/write.
#define RWUImg2DMSArrayR32 ast::type::ImageFormat::eR32u, RWImg2DMSArray	//!< 2D multisampled array storage image, R32u format, read/write.
/**@}*/

#include "ImageConfiguration.inl"

#endif
