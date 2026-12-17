/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtSpecialisationConstantDecl_H___
#define ___AST_StmtSpecialisationConstantDecl_H___
#pragma once

#include "Stmt.hpp"
#include "ShaderAST/Expr/ExprLiteral.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Declaration of a specialisation constant.
	*/
	class SpecialisationConstantDecl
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
		*\param[in] location
		*	The constant ID.
		*\param[in] value
		*	The default value.
		*/
		SDAST_API SpecialisationConstantDecl( StmtCache & stmtCache
			, var::VariablePtr variable
			, uint32_t location
			, expr::LiteralPtr value );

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
		*	Retrieves the constant ID.
		*\return
		*	The constant ID.
		*/
		inline uint32_t getLocation()const
		{
			return m_location;
		}

		/**
		*\brief
		*	Retrieves the default value.
		*\return
		*	The literal value.
		*/
		inline expr::Literal * getValue()const
		{
			return m_value.get();
		}

	private:
		var::VariablePtr m_variable;
		uint32_t m_location;
		expr::LiteralPtr m_value{};
	};
}

#endif
