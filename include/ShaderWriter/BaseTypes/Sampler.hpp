/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Sampler_H___
#define ___SDW_Sampler_H___

#include "ShaderWriter/Value.hpp"

namespace sdw
{
	/**
	*\brief
	*	Base class for sampler values.
	*/
	struct Sampler
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, Sampler );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The sampler's expression.
		*\param[in] enabled
		*	Tells if the sampler is enabled.
		*/
		SDW_API Sampler( ShaderWriter & writer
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
		ReturnWrapperT< Sampler > operator=( T const & rhs );

		/**
		*\brief
		*	Creates the sampler type.
		*\param[in] cache
		*	The types cache.
		*\param[in] isComparison
		*	Tells if the sampler is a comparison sampler.
		*\return
		*	The sampler type.
		*/
		SDW_API static ast::type::TypePtr makeType( ast::type::TypesCache & cache
			, bool isComparison = false );
	};

	/**
	*\brief
	*	Sampler value.
	*\tparam ComparisonT
	*	Tells if the sampler is a comparison sampler.
	*/
	template< bool ComparisonT >
	struct SamplerT
		: public Sampler
	{
		SDW_DeclValue( , SamplerT );

		/**
		*\brief
		*	Tells if the sampler is a comparison sampler.
		*/
		static constexpr bool Comparison = ComparisonT;

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The sampler's expression.
		*\param[in] enabled
		*	Tells if the sampler is enabled.
		*/
		SamplerT( ShaderWriter & writer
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
		ReturnWrapperT< SamplerT > operator=( T const & rhs );

		/**
		*\brief
		*	Retrieves the sampler configuration.
		*\return
		*	ComparisonT.
		*/
		static bool makeConfig();
		/**
		*\brief
		*	Creates the type for this value.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The sampler type.
		*/
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache );
	};
}

#include "Sampler.inl"

#endif
