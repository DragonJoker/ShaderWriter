/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Image_H___
#define ___SDW_Image_H___

#include "ShaderWriter/Value.hpp"

#include <ShaderAST/Type/ImageConfiguration.hpp>

namespace sdw
{
	/**
	*\brief
	*	Image format traits.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	struct ImageFormatTraitsT;

	/**
	*\name
	*	Image functions types.
	*\brief
	*	Shortcuts to ImageFormatTraitsT member types.
	*/
	/**@{*/
	template< ast::type::ImageFormat FormatT >
	using ImageSampleT = typename ImageFormatTraitsT< FormatT >::SampleType;	//!< The sampled texel type.

	template< ast::type::ImageFormat FormatT >
	using ImageFetchT = typename ImageFormatTraitsT< FormatT >::FetchType;	//!< The fetched texel type.

	template< ast::type::ImageFormat FormatT >
	using ImageGatherT = typename ImageFormatTraitsT< FormatT >::GatherType;	//!< The gathered texels type.
	/**@}*/

	/**
	*\name
	*	Image format predicates.
	*\brief
	*	Tell if an image format matches a specific category.
	*/
	/**@{*/
	template< ast::type::ImageFormat FormatT >
	static constexpr bool isSingleFormatV{ ImageFormatTraitsT< FormatT >::isSingle };	//!< Tells if the format has a single component.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isTypelessFormatV{ ImageFormatTraitsT< FormatT >::isTypeless };	//!< Tells if the format is typeless.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isFloatFormatV{ ImageFormatTraitsT< FormatT >::isFloat };	//!< Tells if the format holds floating point values.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isSIntFormatV{ ImageFormatTraitsT< FormatT >::isSInt };	//!< Tells if the format holds signed integer values.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isUIntFormatV{ ImageFormatTraitsT< FormatT >::isUInt };	//!< Tells if the format holds unsigned integer values.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isIntFormatV{ isSIntFormatV< FormatT > || isUIntFormatV< FormatT > };	//!< Tells if the format holds signed or unsigned integer values.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isSingleIntFormatV{ isIntFormatV< FormatT > && isSingleFormatV< FormatT > };	//!< Tells if the format is a single component integer format.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isSingleFloatFormatV{ isFloatFormatV< FormatT > && isSingleFormatV< FormatT > };	//!< Tells if the format is a single component floating point format.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isSingleInt32FormatV{ isSingleIntFormatV< FormatT > && ( ImageFormatTraitsT< FormatT >::size == 32u ) };	//!< Tells if the format is a single component 32 bits integer format.

	template< ast::type::ImageFormat FormatT >
	static constexpr bool isReadableFormatV{ FormatT != ast::type::ImageFormat::eRgbaTypeless && FormatT != ast::type::ImageFormat::eRgTypeless && FormatT != ast::type::ImageFormat::eRTypeless };	//!< Tells if the format is not one of the typeless formats.
	/**@}*/

	/**
	*\name
	*	Image access predicates.
	*\brief
	*	Tell if an image access kind allows reading and/or writing.
	*/
	/**@{*/
	template< ast::type::AccessKind AccessT >
	static constexpr bool isReadableV{ AccessT == ast::type::AccessKind::eRead || AccessT == ast::type::AccessKind::eReadWrite };	//!< Tells if the access kind allows reading.

	template< ast::type::AccessKind AccessT >
	static constexpr bool isWritableV{ AccessT == ast::type::AccessKind::eWrite || AccessT == ast::type::AccessKind::eReadWrite };	//!< Tells if the access kind allows writing.

	template< ast::type::AccessKind AccessT >
	static constexpr bool isReadWriteV{ AccessT == ast::type::AccessKind::eReadWrite };	//!< Tells if the access kind allows both reading and writing.
	/**@}*/
}

#include "Image.inl"

#endif
