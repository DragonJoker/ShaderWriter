/*
See LICENSE file in root folder
*/
#ifndef ___SDW_UniformBuffer_H___
#define ___SDW_UniformBuffer_H___
#pragma once

#include "ShaderWriter/CompositeTypes/StructHelper.hpp"
#include "ShaderWriter/Helpers.hpp"

#include <ShaderAST/BoInfo.hpp>
#include <ShaderAST/Stmt/StmtConstantBufferDecl.hpp>

namespace sdw
{
	/**
	*\brief
	*	Uniform buffer (constant buffer) value.
	*/
	struct UniformBuffer
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, UniformBuffer );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The buffer expression (must be of uniform buffer type).
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		SDW_API UniformBuffer( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Ends the buffer declaration (does nothing).
		*/
		SDW_INL_API void end()const noexcept
		{
		}

		/**
		*\brief
		*	Declares a structure member.
		*\param[in] name
		*	The member name.
		*\param[in] s
		*	The member structure type.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\return
		*	The member.
		*/
		SDW_API StructInstance declStructMember( std::string name
			, Struct const & s
			, bool enabled = true );
		/**
		*\brief
		*	Declares a structure array member.
		*\param[in] name
		*	The member name.
		*\param[in] s
		*	The member structure type.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\return
		*	The member array.
		*/
		SDW_API Array< StructInstance > declStructMember( std::string name
			, Struct const & s
			, uint32_t dimension
			, bool enabled = true );

		/**
		*\brief
		*	Declares a member.
		*\param[in] name
		*	The member name.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The member.
		*/
		template< typename ValueT, typename ... ParamsT >
		ValueT declMember( std::string name
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a sized array member.
		*\param[in] name
		*	The member name.
		*\param[in] dimension
		*	The array size.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The member array.
		*/
		template< typename ValueT, typename ... ParamsT >
		Array< ValueT > declMember( std::string name
			, uint32_t dimension
			, bool enabled = true
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an unsized array member.
		*\param[in] name
		*	The member name.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*\return
		*	The member array.
		*/
		template< typename ValueT, typename ... ParamsT >
		Array< ValueT > declMemberArray( std::string name
			, bool enabled = true
			, ParamsT && ... params );

		/**
		*\brief
		*	Retrieves a previously declared member.
		*\param[in] name
		*	The member name.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\return
		*	The member.
		*/
		template< typename ValueT >
		ValueT getMember( std::string_view name
			, bool enabled = true )const;
		/**
		*\brief
		*	Retrieves a previously declared array member.
		*\param[in] name
		*	The member name.
		*\param[in] enabled
		*	Tells if the member is enabled.
		*\return
		*	The member array.
		*/
		template< typename ValueT >
		Array< ValueT > getMemberArray( std::string_view name
			, bool enabled = true )const;

		/**
		*\brief
		*	Creates (or retrieves) a uniform buffer type from the types cache.
		*\param[in] cache
		*	The types cache.
		*\param[in] name
		*	The buffer type name.
		*\param[in] layout
		*	The buffer memory layout.
		*\return
		*	The uniform buffer type.
		*/
		SDW_API static ast::type::UniformBufferPtr makeType( ast::type::TypesCache & cache
			, std::string const & name
			, ast::type::MemoryLayout layout );

	private:
		SDW_API expr::ExprPtr makeMbrSelect( uint32_t mbrIndex )const;
		SDW_API expr::ExprPtr makeMbrSelect( std::string_view name )const;

	private:
		ast::type::UniformBufferPtr m_buffer;
	};

#if SDW_EnableStructHelper

	/**
	*\brief
	*	Uniform buffer declared from a compile time list of fields.
	*\tparam LayoutT
	*	The buffer memory layout.
	*\tparam FieldsT
	*	The buffer fields (StructFieldT, StructFieldArrayT...).
	*/
	template< ast::type::MemoryLayout LayoutT
		, typename... FieldsT >
	class UniformBufferHelperT
		: public StructHelperT< UniformBuffer, LayoutT, FieldsT... >
	{
	public:
		/**
		*\brief
		*	Constructor, declares the fields.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The buffer expression.
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		UniformBufferHelperT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true )
			: StructHelperT< UniformBuffer, LayoutT, FieldsT... >{ writer, std::move( expr ), enabled }
		{
		}

		/**
		*\brief
		*	Creates (or retrieves) the uniform buffer type, with LayoutT memory layout.
		*\param[in] cache
		*	The types cache.
		*\param[in] name
		*	The buffer type name.
		*\return
		*	The uniform buffer type.
		*/
		static ast::type::UniformBufferPtr makeType( ast::type::TypesCache & cache
			, std::string const & name )
		{
			return UniformBuffer::makeType( cache, name, LayoutT );
		}
	};

	template< typename... FieldsT >
	using UniformBufferHelperStd140T = UniformBufferHelperT< ast::type::MemoryLayout::eStd140, FieldsT... >; //!< Uniform buffer helper with std140 layout.
	template< typename... FieldsT >
	using UniformBufferHelperStd430T = UniformBufferHelperT< ast::type::MemoryLayout::eStd430, FieldsT... >; //!< Uniform buffer helper with std430 layout.

#endif
}

#include "UniformBuffer.inl"

#endif
