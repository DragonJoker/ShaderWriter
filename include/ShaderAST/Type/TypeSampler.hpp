/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeSampler_H___
#define ___AST_TypeSampler_H___
#pragma once

#include "Type.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Sampler type (Kind::eSampler).
	*/
	class Sampler
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] comparison
		*	Tells if it is a comparison (depth) sampler.
		*/
		SDAST_API Sampler( TypesCache & typesCache
			, bool comparison );

		/**
		*\brief
		*	Tells if it is a comparison sampler.
		*\return
		*	\p true for a comparison sampler.
		*/
		bool isComparison()const
		{
			return m_comparison;
		}

	private:
		bool m_comparison;
	};
	using SamplerPtr = Sampler *;
}

#endif
