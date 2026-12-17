/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprCompositeConstruct_H___
#define ___AST_ExprCompositeConstruct_H___
#pragma once

#include "ExprIdentifier.hpp"
#include "ExprList.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Composite construction expression (scalar, vector, matrix, or combined image from an image and a sampler).
	*/
	class CompositeConstruct
		: public Expr
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] composite
		*	The composite type.
		*\param[in] component
		*	The component type.
		*\param[in] argList
		*	The construction arguments.
		*/
		SDAST_API CompositeConstruct( ExprCache & exprCache
			, CompositeType composite
			, type::Kind component
			, ExprList argList );
		/**
		*\brief
		*	Constructor, combining a sampled image and a sampler into a combined image.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] image
		*	The sampled image.
		*\param[in] sampler
		*	The sampler.
		*/
		SDAST_API CompositeConstruct( ExprCache & exprCache
			, ExprPtr image
			, ExprPtr sampler );

		/**
		*\brief
		*	Calls the visitor's visitCompositeConstructExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the construction arguments.
		*\return
		*	The construction arguments.
		*/
		inline ExprList const & getArgList()const
		{
			return m_argList;
		}

		/**
		*\brief
		*	Retrieves the composite type.
		*\return
		*	The composite type.
		*/
		inline CompositeType getComposite()const
		{
			return m_composite;
		}

		/**
		*\brief
		*	Retrieves the component type.
		*\return
		*	The component type.
		*/
		inline type::Kind getComponent()const
		{
			return m_component;
		}

	private:
		CompositeType m_composite;
		type::Kind m_component;
		ExprList m_argList;
	};

	/**
	*\brief
	*	Retrieves the number of scalar components of the composite type.
	*\param[in] value
	*	The composite type.
	*\return
	*	The number of scalar components of the composite type.
	*/
	SDAST_API uint32_t getComponentCount( CompositeType value );
	/**
	*\brief
	*	Retrieves the type matching a composite type and a component type.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] composite
	*	The composite type.
	*\param[in] component
	*	The component type.
	*\return
	*	The resulting type.
	*/
	SDAST_API type::TypePtr getCompositeType( type::TypesCache & typesCache
		, CompositeType composite
		, type::Kind component );
	/**
	*\brief
	*	Retrieves a combined image type.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] config
	*	The image configuration.
	*\param[in] isComparison
	*	\p true for a depth comparison image.
	*\return
	*	The combined image type.
	*/
	SDAST_API type::TypePtr getCompositeType( type::TypesCache & typesCache
		, type::ImageConfiguration config
		, bool isComparison );
	/**
	*\brief
	*	Retrieves the combined image type resulting from the combination of a sampled image and a sampler.
	*\param[in] image
	*	The sampled image type (throws if it is not one).
	*\param[in] sampler
	*	The sampler type (throws if it is not one).
	*\return
	*	The combined image type.
	*/
	SDAST_API type::TypePtr getCombinedType( type::TypePtr image
		, type::TypePtr sampler );
}

#endif
