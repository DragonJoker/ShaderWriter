/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprCombinedImageAccessCall_H___
#define ___AST_ExprCombinedImageAccessCall_H___
#pragma once

#include "ExprList.hpp"
#include "EnumCombinedImageAccess.hpp"
#include "IntrinsicCallHelpers.hpp"

namespace ast::expr
{
	enum class SampledImageAccess : uint32_t;

	/**
	*\brief
	*	Call to a combined image (texture) access function.
	*/
	class CombinedImageAccessCall
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] type
		*	The call result type.
		*\param[in] texelAccess
		*	The combined image access function.
		*\param[in] argList
		*	The call arguments.
		*/
		SDAST_API CombinedImageAccessCall( ExprCache & exprCache
			, type::TypePtr type
			, CombinedImageAccess texelAccess
			, ExprList argList );

		/**
		*\brief
		*	Calls the visitor's visitCombinedImageAccessCallExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the call arguments.
		*\return
		*	The call arguments.
		*/
		inline ExprList const & getArgList()const
		{
			return m_argList;
		}

		/**
		*\brief
		*	Retrieves the combined image access function.
		*\return
		*	The combined image access function.
		*/
		inline CombinedImageAccess getCombinedImageAccess()const
		{
			return m_textureAccess;
		}

	private:
		CombinedImageAccess m_textureAccess;
		ExprList m_argList;
	};

	/**
	*\brief
	*	Tells if \p value is a texture offset function with a bias.
	*\param[in] value
	*	The combined image access function.
	*\return
	*	\p true if \p value is a texture offset function with a bias.
	*/
	SDAST_API bool isBiasAndOffset( CombinedImageAccess value );
	/**
	*\brief
	*	Tells if \p access is a projective texture function.
	*\param[in] access
	*	The combined image access function.
	*\return
	*	\p true if \p access is a projective texture function.
	*/
	SDAST_API bool isProj( ast::expr::CombinedImageAccess access );
	/**
	*\brief
	*	Tells if \p value is a shadow (depth comparison) texture function.
	*\param[in] value
	*	The combined image access function.
	*\return
	*	\p true if \p value is a shadow (depth comparison) texture function.
	*/
	SDAST_API bool isShadow( CombinedImageAccess value );
	/**
	*\brief
	*	Tells if \p value is a shadow texture function with explicit LOD and offset.
	*\param[in] value
	*	The combined image access function.
	*\return
	*	\p true if \p value is a shadow texture function with explicit LOD and offset.
	*/
	SDAST_API bool isShadowLodOffset( CombinedImageAccess value );
	/**
	*\brief
	*	Converts a SampledImageAccess value to a CombinedImageAccess value.
	*\param[in] value
	*	The sampled image access function.
	*\return
	*	The matching combined image access function.
	*/
	SDAST_API CombinedImageAccess convert( SampledImageAccess value );
}

#endif
