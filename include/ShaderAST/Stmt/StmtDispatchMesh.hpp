/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtDispatchMesh_H___
#define ___AST_StmtDispatchMesh_H___
#pragma once

#include "Stmt.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Mesh tasks dispatch statement (task shader).
	*/
	class DispatchMesh
		: public Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] numGroupsX
		*	The number of mesh work groups on X.
		*\param[in] numGroupsY
		*	The number of mesh work groups on Y.
		*\param[in] numGroupsZ
		*	The number of mesh work groups on Z.
		*\param[in] payload
		*	The payload passed to the mesh shader.
		*/
		SDAST_API DispatchMesh( StmtCache & stmtCache
			, expr::ExprPtr numGroupsX
			, expr::ExprPtr numGroupsY
			, expr::ExprPtr numGroupsZ
			, expr::ExprPtr payload );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the number of work groups on X.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getNumGroupsX()const
		{
			return m_numGroupsX.get();
		}

		/**
		*\brief
		*	Retrieves the number of work groups on Y.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getNumGroupsY()const
		{
			return m_numGroupsY.get();
		}

		/**
		*\brief
		*	Retrieves the number of work groups on Z.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getNumGroupsZ()const
		{
			return m_numGroupsZ.get();
		}

		/**
		*\brief
		*	Retrieves the payload.
		*\return
		*	The expression.
		*/
		inline expr::Expr const * getPayload()const
		{
			return m_payload.get();
		}

	private:
		expr::ExprPtr m_numGroupsX{};
		expr::ExprPtr m_numGroupsY{};
		expr::ExprPtr m_numGroupsZ{};
		expr::ExprPtr m_payload{};
	};
}

#endif
