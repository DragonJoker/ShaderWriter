/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtShaderBufferDecl_H___
#define ___AST_StmtShaderBufferDecl_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Type/TypeStorageBuffer.hpp"
#include "ShaderAST/Var/Variable.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a storage buffer, bound to a descriptor binding point and set.
	*/
	class ShaderBufferDecl
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] variable
		*	The buffer instance variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*/
		SDAST_API ShaderBufferDecl( StmtCache & stmtCache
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
		*	Retrieves the buffer instance variable.
		*\return
		*	The variable.
		*/
		var::VariablePtr getVariable()const
		{
			return m_variable;
		}

		/**
		*\brief
		*	Retrieves the type of the buffer instance variable.
		*\return
		*	The variable's type.
		*/
		type::TypePtr getInstanceType()const
		{
			return m_variable->getType();
		}

		/**
		*\brief
		*	Retrieves the name of the buffer instance variable.
		*\return
		*	The variable's name.
		*/
		std::string const & getInstanceName()const
		{
			return m_variable->getName();
		}

		/**
		*\brief
		*	Retrieves the memory layout of the buffer type.
		*\return
		*	The memory layout.
		*/
		type::MemoryLayout getMemoryLayout()const
		{
			return m_type->getMemoryLayout();
		}

		/**
		*\brief
		*	Retrieves the buffer type (the non-array type of the variable).
		*\return
		*	The buffer type.
		*/
		type::StorageBufferPtr getBuffer()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the binding point.
		*\return
		*	The binding point.
		*/
		uint32_t getBindingPoint()const
		{
			return m_bindingPoint;
		}

		/**
		*\brief
		*	Retrieves the descriptor set.
		*\return
		*	The descriptor set.
		*/
		uint32_t getDescriptorSet()const
		{
			return m_bindingSet;
		}

		/**
		*\brief
		*	Retrieves the array size of the buffer instance variable.
		*\return
		*	The array size (type::NotArray if not an array).
		*/
		uint32_t getArraySize()const
		{
			return m_arraySize;
		}

	private:
		var::VariablePtr m_variable;
		type::StorageBufferPtr m_type;
		uint32_t m_bindingPoint;
		uint32_t m_bindingSet;
		uint32_t m_arraySize;
	};
}

#endif
