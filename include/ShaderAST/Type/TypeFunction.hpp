/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeFunction_H___
#define ___AST_TypeFunction_H___
#pragma once

#include "ShaderAST/Var/VariableList.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Function type (Kind::eFunction), holding a return type and a parameters list.
	*/
	class Function
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] returnType
		*	The function return type.
		*\param[in] parameters
		*	The function parameters.
		*/
		SDAST_API Function( TypePtr returnType
			, var::VariableList parameters );

		/**
		*\brief
		*	Retrieves the return type.
		*\return
		*	The return type.
		*/
		inline TypePtr getReturnType()const
		{
			return m_returnType;
		}

		/**
		*\brief
		*	Retrieves the parameters count.
		*\return
		*	The number of parameters.
		*/
		inline size_t size()const
		{
			return m_parameters.size();
		}

		/**
		*\brief
		*	Tells if the function has no parameter.
		*\return
		*	\p true if the parameters list is empty.
		*/
		inline bool empty()const
		{
			return m_parameters.empty();
		}

		/**
		*\brief
		*	Retrieves an iterator to the first parameter.
		*\return
		*	The parameters list begin iterator.
		*/
		inline auto begin()const
		{
			return m_parameters.begin();
		}

		/**
		*\brief
		*	Retrieves an iterator past the last parameter.
		*\return
		*	The parameters list end iterator.
		*/
		inline auto end()const
		{
			return m_parameters.end();
		}

		/**
		*\brief
		*	Retrieves the first parameter.
		*\return
		*	The first parameter variable.
		*/
		inline auto front()const
		{
			return m_parameters.front();
		}

		/**
		*\brief
		*	Retrieves the last parameter.
		*\return
		*	The last parameter variable.
		*/
		inline auto back()const
		{
			return m_parameters.back();
		}

	private:
		TypePtr m_returnType{};
		var::VariableList m_parameters;
	};

	/**
	*\brief
	*	Computes the hash of a function type from its components.
	*\param[in] returnType
	*	The function return type.
	*\param[in] parameters
	*	The function parameters (their type, name and in/out flags are hashed).
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr returnType
		, var::VariableList const & parameters )noexcept;

	/**
	*\brief
	*	Compares two function types.
	*\param[in] lhs,rhs
	*	The function types to compare.
	*\return
	*	\p true if the return types are equal and the parameters have the same types, names and in/out flags.
	*/
	SDAST_API bool operator==( Function const & lhs, Function const & rhs )noexcept;
}

#endif
