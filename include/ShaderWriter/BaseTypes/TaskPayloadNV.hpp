/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TaskPayloadNV_H___
#define ___SDW_TaskPayloadNV_H___
#pragma once

#include "ShaderWriter/BaseTypes/UInt.hpp"
#include "ShaderWriter/CompositeTypes/Builtins.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds the task payload informations, used to dispatch mesh shaders (NV extension).
	*/
	struct TaskPayloadNV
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
		SDW_API TaskPayloadNV( ShaderWriter & writer
			, expr::Expr const * expr
			, bool enabled );

		/**
		*\brief
		*	Writes a mesh tasks dispatch, using this payload.
		*\param[in] taskCount
		*	The number of tasks.
		*/
		SDW_API void dispatchMesh( UInt32 taskCount )const;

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
	struct TaskPayloadOutNVT
		: public PerTaskNVT< ast::EntryPoint::eTaskNV, OutputT< ast::EntryPoint::eTaskNV, DataT >::FlagT, DataT >
	{
		/**
		*\brief
		*	The variable flags.
		*/
		static constexpr ast::var::Flag FlagT = OutputT< ast::EntryPoint::eTaskNV, DataT >::FlagT;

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
		TaskPayloadOutNVT( ShaderWriter & writer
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
		explicit TaskPayloadOutNVT( ShaderWriter & writer
			, ParamsT && ... params );

		/**
		*\brief
		*	Writes a mesh tasks dispatch, using this payload.
		*\param[in] taskCount
		*	The number of tasks.
		*/
		void dispatchMesh( UInt32 taskCount )const;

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
		TaskPayloadNV m_internal;
	};

	/**
	*\brief
	*	Task payload output, using VoidT as data type.
	*/
	using TaskPayloadOutNV = TaskPayloadOutNVT< VoidT >;
	/**
	*	Holds input data from a task shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TaskPayloadInNVT
		: public PerTaskNVT< ast::EntryPoint::eMeshNV, InputT< ast::EntryPoint::eMeshNV, DataT >::FlagT, DataT >
	{
		/**
		*\brief
		*	The variable flags.
		*/
		static constexpr ast::var::Flag FlagT = InputT< ast::EntryPoint::eMeshNV, DataT >::FlagT;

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
		TaskPayloadInNVT( ShaderWriter & writer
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
		explicit TaskPayloadInNVT( ShaderWriter & writer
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
	using TaskPayloadInNV = TaskPayloadInNVT< VoidT >;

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
	SDW_API expr::ExprPtr makeExpr( TaskPayloadNV const & value );

	/**
	*\brief
	*	Creates an expression from the given output task payload.
	*\param[in] value
	*	The output task payload.
	*\return
	*	The expression.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	expr::ExprPtr makeExpr( TaskPayloadOutNVT< DataT > const & value );

	/**
	*\brief
	*	Creates an expression from the given input task payload.
	*\param[in] value
	*	The input task payload.
	*\return
	*	The expression.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	expr::ExprPtr makeExpr( TaskPayloadInNVT< DataT > const & value );
	/**@}*/
}

#include "TaskPayloadNV.inl"

#endif
