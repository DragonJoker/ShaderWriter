/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtCombinedImageDecl_H___
#define ___AST_StmtCombinedImageDecl_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a combined image/sampler variable, bound to a descriptor binding point and set.
	*/
	class CombinedImageDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*/
		SDAST_API CombinedImageDecl( StmtCache & stmtCache
			, var::VariablePtr variable
			, uint32_t bindingPoint
			, uint32_t bindingSet );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the declared variable.
		*\return
		*	The variable.
		*/
		inline var::VariablePtr getVariable()const
		{
			return m_variable;
		}

		/**
		*\brief
		*	Retrieves the binding point.
		*\return
		*	The binding point.
		*/
		inline uint32_t getBindingPoint()const
		{
			return m_bindingPoint;
		}

		/**
		*\brief
		*	Retrieves the descriptor set.
		*\return
		*	The descriptor set.
		*/
		inline uint32_t getDescriptorSet()const
		{
			return m_bindingSet;
		}

	private:
		var::VariablePtr m_variable;
		uint32_t m_bindingPoint;
		uint32_t m_bindingSet;
	};
}

#endif
