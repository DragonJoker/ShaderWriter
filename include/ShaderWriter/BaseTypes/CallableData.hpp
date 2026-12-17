/*
See LICENSE file in root folder
*/
#ifndef ___SDW_CallableData_H___
#define ___SDW_CallableData_H___
#pragma once

#include "ShaderWriter/Value.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds the callable data informations, used to execute callable shaders.
	*/
	struct CallableData
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The callable data expression.
		*\param[in] enabled
		*	Tells if the callable data is enabled.
		*/
		SDW_API CallableData( ShaderWriter & writer
			, expr::Expr const * expr
			, bool enabled );

		/**
		*\brief
		*	Executes a callable shader, using this callable data.
		*\param[in] sbtRecordIndex
		*	The callable shader index in the shader binding table.
		*/
		SDW_API void execute( UInt32 const & sbtRecordIndex )const;

		/**
		*\name
		*	Accessors.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the shader writer.
		*\return
		*	The shader writer this callable data was created with.
		*/
		ShaderWriter * getWriter()const
		{
			return m_plWriter;
		}

		/**
		*\brief
		*	Retrieves the callable data expression.
		*\return
		*	The expression this callable data was created with.
		*/
		ast::expr::Expr const * getExpr()const
		{
			return m_plExpr;
		}

		/**
		*\brief
		*	Tells if the callable data is enabled.
		*\return
		*	The enabled status this callable data was created with.
		*/
		bool isEnabled()const
		{
			return m_plEnabled;
		}
		/**@}*/

	private:
		ShaderWriter * m_plWriter;
		expr::Expr const * m_plExpr;
		bool m_plEnabled;
	};

	/**
	*\brief
	*	Callable data value.
	*\tparam FlagT
	*	ast::var::Flag::eShaderInput for incoming callable data, other values for outgoing callable data.
	*\tparam ValueT
	*	The data type.
	*/
	template< ast::var::Flag FlagT, typename ValueT >
	struct CallableDataBaseT
		: public ValueT
	{
		SDW_DeclValue( , CallableDataBaseT );

		/**
		*\brief
		*	Constructor, registers the callable data variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] location
		*	The callable data location.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*/
		template< typename ... ParamsT >
		CallableDataBaseT( ShaderWriter & writer
			, uint32_t location
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The callable data's expression.
		*\param[in] enabled
		*	Tells if the callable data is enabled.
		*/
		CallableDataBaseT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Assigns the given value to this one.
		*\param[in] rhs
		*	The assigned value.
		*\return
		*	The assignment result.
		*/
		ReturnWrapperT< CallableDataBaseT > operator=( ValueT const & rhs );

		/**
		*\brief
		*	Creates the callable data type.
		*\param[in] cache
		*	The types cache.
		*\param[in] location
		*	The callable data location.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The callable data type.
		*/
		template< typename ... ParamsT >
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache
			, uint32_t location
			, ParamsT && ... params );

		/**
		*\brief
		*	Executes a callable shader, using this callable data.
		*\param[in] sbtRecordIndex
		*	The callable shader index in the shader binding table.
		*/
		void execute( UInt32 const & sbtRecordIndex );

	private:
		CallableData m_internal;
	};

	/**
	*\brief
	*	Creates an expression from the given callable data.
	*\param[in] value
	*	The callable data.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( CallableData const & value );

	/**
	*\brief
	*	Creates an expression from the given callable data.
	*\param[in] value
	*	The callable data.
	*\return
	*	The expression.
	*/
	template< ast::var::Flag FlagT, typename ValueT >
	expr::ExprPtr makeExpr( CallableDataBaseT< FlagT, ValueT > const & value );
}

#include "CallableData.inl"

#endif
