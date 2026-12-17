/*
See LICENSE file in root folder
*/
#ifndef ___SDW_RayPayload_H___
#define ___SDW_RayPayload_H___
#pragma once

#include "ShaderWriter/Value.hpp"
#include "ShaderWriter/CompositeTypes/RayDesc.hpp"

namespace sdw
{
	/**
	*\brief
	*	Holds the ray payload informations, used to trace rays.
	*/
	struct RayPayload
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The ray payload expression.
		*\param[in] enabled
		*	Tells if the ray payload is enabled.
		*/
		SDW_API RayPayload( ShaderWriter & writer
			, expr::Expr const * expr
			, bool enabled );

		/**
		*\brief
		*	Traces a ray, using this ray payload.
		*\param[in] topLevel
		*	The top level acceleration structure.
		*\param[in] rayFlags
		*	The ray flags.
		*\param[in] cullMask
		*	The cull mask.
		*\param[in] sbtRecordOffset
		*	The offset in the shader binding table.
		*\param[in] sbtRecordStride
		*	The stride in the shader binding table.
		*\param[in] missIndex
		*	The miss shader index.
		*\param[in] rayDesc
		*	The ray description.
		*/
		SDW_API void traceRay( AccelerationStructure const topLevel
			, UInt32 const rayFlags
			, UInt32 const cullMask
			, UInt32 const sbtRecordOffset
			, UInt32 const sbtRecordStride
			, UInt32 const missIndex
			, RayDesc const rayDesc )const;

		/**
		*\name
		*	Accessors.
		*/
		/**@{*/
		/**
		*\brief
		*	Retrieves the shader writer.
		*\return
		*	The shader writer this ray payload was created with.
		*/
		ShaderWriter * getWriter()const
		{
			return m_plWriter;
		}

		/**
		*\brief
		*	Retrieves the ray payload expression.
		*\return
		*	The expression this ray payload was created with.
		*/
		ast::expr::Expr const * getExpr()const
		{
			return m_plExpr;
		}

		/**
		*\brief
		*	Tells if the ray payload is enabled.
		*\return
		*	The enabled status this ray payload was created with.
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
	*	Ray payload value.
	*\tparam FlagT
	*	ast::var::Flag::eShaderInput for incoming ray payloads, other values for outgoing ray payloads.
	*\tparam ValueT
	*	The data type.
	*/
	template< ast::var::Flag FlagT, typename ValueT >
	struct RayPayloadBaseT
		: public ValueT
	{
		SDW_DeclValue( , RayPayloadBaseT );

		/**
		*\brief
		*	Constructor, registers the ray payload variable.
		*\param[in] writer
		*	The shader writer.
		*\param[in] location
		*	The ray payload location.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*/
		template< typename ... ParamsT >
		RayPayloadBaseT( ShaderWriter & writer
			, uint32_t location
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The ray payload's expression.
		*\param[in] enabled
		*	Tells if the ray payload is enabled.
		*/
		RayPayloadBaseT( ShaderWriter & writer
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
		ReturnWrapperT< RayPayloadBaseT > operator=( ValueT const & rhs );

		/**
		*\brief
		*	Creates the ray payload type.
		*\param[in] cache
		*	The types cache.
		*\param[in] location
		*	The ray payload location.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The ray payload type.
		*/
		template< typename ... ParamsT >
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache
			, uint32_t location
			, ParamsT && ... params );

		/**
		*\brief
		*	Traces a ray, using this ray payload.
		*\param[in] topLevel
		*	The top level acceleration structure.
		*\param[in] rayFlags
		*	The ray flags.
		*\param[in] cullMask
		*	The cull mask.
		*\param[in] sbtRecordOffset
		*	The offset in the shader binding table.
		*\param[in] sbtRecordStride
		*	The stride in the shader binding table.
		*\param[in] missIndex
		*	The miss shader index.
		*\param[in] rayDesc
		*	The ray description.
		*/
		void traceRay( AccelerationStructure const topLevel
			, UInt32 const rayFlags
			, UInt32 const cullMask
			, UInt32 const sbtRecordOffset
			, UInt32 const sbtRecordStride
			, UInt32 const missIndex
			, RayDesc const rayDesc );

	private:
		RayPayload m_internal;
	};

	/**
	*\brief
	*	Creates an expression from the given ray payload.
	*\param[in] value
	*	The ray payload.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( RayPayload const & value );

	/**
	*\brief
	*	Creates an expression from the given ray payload.
	*\param[in] value
	*	The ray payload.
	*\return
	*	The expression.
	*/
	template< ast::var::Flag FlagT, typename ValueT >
	expr::ExprPtr makeExpr( RayPayloadBaseT< FlagT, ValueT > const & value );
}

#include "RayPayload.inl"

#endif
