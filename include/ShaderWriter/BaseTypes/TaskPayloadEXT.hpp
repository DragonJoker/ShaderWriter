/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TaskPayloadEXT_H___
#define ___SDW_TaskPayloadEXT_H___
#pragma once

#include "ShaderWriter/BaseTypes/UInt.hpp"
#include "ShaderWriter/CompositeTypes/Builtins.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds the task payload informations, used to dispatch mesh shaders.
	*/
	struct TaskPayloadEXT
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The task payload expression.
		*\param[in] enabled
		*	Tells if the task payload is enabled.
		*/
		SDW_API TaskPayloadEXT( ShaderWriter & writer
			, expr::Expr const * expr
			, bool enabled );

		/**
		*\brief
		*	Writes a mesh tasks dispatch, using this payload.
		*\param[in] taskCountX
		*	The number of tasks on X axis.
		*\param[in] taskCountY
		*	The number of tasks on Y axis.
		*\param[in] taskCountZ
		*	The number of tasks on Z axis.
		*/
		SDW_API void dispatchMesh( UInt32 const taskCountX
			, UInt32 const taskCountY
			, UInt32 const taskCountZ )const;

		/**
		*\name
		*	Accessors.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the shader writer.
		*\return
		*	The shader writer this task payload was created with.
		*/
		ShaderWriter * getWriter()const
		{
			return m_plWriter;
		}

		/**
		*\brief
		*	Retrieves the task payload expression.
		*\return
		*	The expression this task payload was created with.
		*/
		ast::expr::Expr const * getExpr()const
		{
			return m_plExpr;
		}

		/**
		*\brief
		*	Tells if the task payload is enabled.
		*\return
		*	The enabled status this task payload was created with.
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
	*	Holds output data for a task shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TaskPayloadOutEXTT
		: public PerTaskT< ast::EntryPoint::eTask, OutputT< ast::EntryPoint::eTask, DataT >::FlagT, DataT >
	{
		/**
		*\brief
		*	The variable flags.
		*/
		static constexpr ast::var::Flag FlagT = OutputT< ast::EntryPoint::eTask, DataT >::FlagT;

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The payload's expression.
		*\param[in] enabled
		*	Tells if the payload is enabled.
		*/
		TaskPayloadOutEXTT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );
		/**
		*\brief
		*	Constructor, registers the payload variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to makeType.
		*/
		template< typename ... ParamsT >
		explicit TaskPayloadOutEXTT( ShaderWriter & writer
			, ParamsT && ... params );

		/**
		*\brief
		*	Writes a mesh tasks dispatch, using this payload.
		*\param[in] taskCountX
		*	The number of tasks on X axis.
		*\param[in] taskCountY
		*	The number of tasks on Y axis.
		*\param[in] taskCountZ
		*	The number of tasks on Z axis.
		*/
		void dispatchMesh( UInt32 taskCountX
			, UInt32 taskCountY
			, UInt32 taskCountZ )const;

		/**
		*\brief
		*	Creates the payload type.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the base class makeType.
		*\return
		*	The payload type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

	private:
		TaskPayloadEXT m_internal;
	};

	/**
	*\brief
	*	Task payload output, using VoidT as data type.
	*/
	using TaskPayloadOutEXT = TaskPayloadOutEXTT< VoidT >;
	/**
	*	Holds input data from a task shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TaskPayloadInEXTT
		: public PerTaskT< ast::EntryPoint::eMesh, InputT< ast::EntryPoint::eMesh, DataT >::FlagT, DataT >
	{
		/**
		*\brief
		*	The variable flags.
		*/
		static constexpr ast::var::Flag FlagT = InputT< ast::EntryPoint::eMesh, DataT >::FlagT;

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The payload's expression.
		*\param[in] enabled
		*	Tells if the payload is enabled.
		*/
		TaskPayloadInEXTT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );
		/**
		*\brief
		*	Constructor, registers the payload variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to makeType.
		*/
		template< typename ... ParamsT >
		explicit TaskPayloadInEXTT( ShaderWriter & writer
			, ParamsT && ... params );

		/**
		*\brief
		*	Creates the payload type.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the base class makeType.
		*\return
		*	The payload type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};

	/**
	*\brief
	*	Task payload input, using VoidT as data type.
	*/
	using TaskPayloadInEXT = TaskPayloadInEXTT< VoidT >;

	/**
	*\name
	*	Expression creation.
	*\brief
	*	Create an expression from the given task payload.
	*\param[in] value
	*	The task payload.
	*\return
	*	The expression.
	*/
	/**@{*/
	/**
	*\brief
	*	Creates an expression from the given task payload.
	*\param[in] value
	*	The task payload.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( TaskPayloadEXT const & value );

	/**
	*\brief
	*	Creates an expression from the given output task payload.
	*\param[in] value
	*	The output task payload.
	*\return
	*	The expression.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	expr::ExprPtr makeExpr( TaskPayloadOutEXTT< DataT > const & value );

	/**
	*\brief
	*	Creates an expression from the given input task payload.
	*\param[in] value
	*	The input task payload.
	*\return
	*	The expression.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	expr::ExprPtr makeExpr( TaskPayloadInEXTT< DataT > const & value );
	/**@}*/
}

#include "TaskPayloadEXT.inl"

#endif
