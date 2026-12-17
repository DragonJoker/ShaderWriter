/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtInputComputeLayout_H___
#define ___AST_StmtInputComputeLayout_H___
#pragma once

#include "Stmt.hpp"

#include "ShaderAST/Expr/Expr.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Compute shader input layout declaration (work group size).
	*/
	class InputComputeLayout
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Value of an unspecified work group size.
		*/
		static constexpr uint32_t Uninit = ~0u;

		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] type
		*	The compute input type.
		*\param[in] workGroupsX
		*	The work group size on X.
		*\param[in] workGroupsY
		*	The work group size on Y.
		*\param[in] workGroupsZ
		*	The work group size on Z.
		*/
		SDAST_API InputComputeLayout( StmtCache & stmtCache
			, type::TypePtr type
			, uint32_t workGroupsX
			, uint32_t workGroupsY
			, uint32_t workGroupsZ );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the compute input type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the work group size on X.
		*\return
		*	The size.
		*/
		uint32_t getWorkGroupsX()const
		{
			return m_workGroupsX;
		}

		/**
		*\brief
		*	Retrieves the work group size on Y.
		*\return
		*	The size.
		*/
		uint32_t getWorkGroupsY()const
		{
			return m_workGroupsY;
		}

		/**
		*\brief
		*	Retrieves the work group size on Z.
		*\return
		*	The size.
		*/
		uint32_t getWorkGroupsZ()const
		{
			return m_workGroupsZ;
		}

	private:
		type::TypePtr m_type{};
		uint32_t m_workGroupsX{ Uninit };
		uint32_t m_workGroupsY{ Uninit };
		uint32_t m_workGroupsZ{ Uninit };
	};
}

#endif
