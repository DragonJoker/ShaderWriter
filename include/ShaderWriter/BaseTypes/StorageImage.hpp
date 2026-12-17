/*
See LICENSE file in root folder
*/
#ifndef ___SDW_StorageImage_H___
#define ___SDW_StorageImage_H___

#include "Image.hpp"

namespace sdw
{
	/**
	*\brief
	*	Format specific traits for storage images.
	*\tparam FormatT
	*	The image format.
	*/
	template< ast::type::ImageFormat FormatT >
	struct StorageImageFormatTraitsT;

	/**
	*\brief
	*	Coordinates types for storage image functions, depending on the image dimensions.
	*\tparam DimT
	*	The image dimension.
	*\tparam ArrayedT
	*	Tells if the image is arrayed.
	*/
	template< ast::type::ImageDim DimT, bool ArrayedT >
	struct StorageImageCoordsGetterT;

	/**
	*\name
	*	Storage image functions parameters types.
	*\brief
	*	Shortcuts to StorageImageCoordsGetterT member types.
	*/
	/**@{*/
	template< ast::type::ImageDim DimT, bool ArrayedT >
	using StorageImageCoordsT = typename StorageImageCoordsGetterT< DimT, ArrayedT >::CoordsType;	//!< The texel coordinates type.

	template< ast::type::ImageDim DimT, bool ArrayedT >
	using StorageImageSizeT = typename StorageImageCoordsGetterT< DimT, ArrayedT >::SizeType;	//!< The image size type.
	/**@}*/

	/**
	*\brief
	*	Base class for storage image values.
	*/
	struct StorageImage
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, StorageImage );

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
		SDW_API StorageImage( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );
	};

	/**
	*\brief
	*	Storage image functions, specialised per image configuration.
	*/
	namespace storageImg
	{
		/**
		*\brief
		*	Holds the storage image functions available for a given image configuration.
		*	Specialised in StorageImage.inl.
		*\tparam FormatT
		*	The image format.
		*\tparam AccessT
		*	The image access kind.
		*\tparam DimT
		*	The image dimension.
		*\tparam ArrayedT
		*	Tells if the image is arrayed.
		*\tparam MsT
		*	Tells if the image is multisampled.
		*/
		template< ast::type::ImageFormat FormatT
			, ast::type::AccessKind AccessT
			, ast::type::ImageDim DimT
			, bool ArrayedT
			, bool MsT
			, typename EnableT = void >
		struct StorageImageFuncsT
			: public StorageImage
		{
			SDW_DeclValue( , StorageImageFuncsT );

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
			StorageImageFuncsT( ShaderWriter & writer
				, expr::ExprPtr expr
				, bool enabled );
		};
	}

	/**
	*\brief
	*	Storage image value.
	*\tparam FormatT
	*	The image format.
	*\tparam AccessT
	*	The image access kind.
	*\tparam DimT
	*	The image dimension.
	*\tparam ArrayedT
	*	Tells if the image is arrayed.
	*\tparam MsT
	*	Tells if the image is multisampled.
	*/
	template< ast::type::ImageFormat FormatT
		, ast::type::AccessKind AccessT
		, ast::type::ImageDim DimT
		, bool ArrayedT
		, bool MsT >
	struct StorageImageT
		: public storageImg::StorageImageFuncsT< FormatT, AccessT, DimT, ArrayedT, MsT >
	{
		SDW_DeclValue( , StorageImageT );

		/**
		*\name
		*	Image configuration.
		*\brief
		*	The template parameters values.
		*/
		/**@{*/
		static constexpr ast::type::ImageFormat Format = FormatT;	//!< The image format.
		static constexpr ast::type::AccessKind Access = AccessT;	//!< The image access kind.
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
		StorageImageT( ShaderWriter & writer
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
		ReturnWrapperT< StorageImageT > operator=( T const & rhs );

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
		*	The storage image type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#include "StorageImage.inl"

#endif
