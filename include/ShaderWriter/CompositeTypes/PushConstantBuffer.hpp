/*
See LICENSE file in root folder
*/
#ifndef ___SDW_PushConstantBuffer_H___
#define ___SDW_PushConstantBuffer_H___
#pragma once

#include "ShaderWriter/CompositeTypes/StructHelper.hpp"

#include <ShaderAST/BoInfo.hpp>
#include <ShaderAST/Stmt/StmtPushConstantsBufferDecl.hpp>

namespace sdw
{
	/**
	*\brief
	*	Push constants buffer declaration helper.
	*\remarks
	*	Members are declared with declMember/declStructMember, then end() emits the declaration.
	*/
	class PushConstantBuffer
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\remarks
		*	If a variable named \p variableName already exists, no declaration statement will be emitted.
		*\param[in] writer
		*	The shader writer.
		*\param[in] blockName
		*	The block type name.
		*\param[in] variableName
		*	The buffer variable name.
		*\param[in] layout
		*	The buffer memory layout.
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		SDW_API PushConstantBuffer( ShaderWriter & writer
			, std::string const & blockName
			, std::string variableName
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eC
			, bool enabled = true );
		/**
		*\brief
		*	Constructor, the block type name is \p name + "Block".
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The buffer variable name.
		*\param[in] layout
		*	The buffer memory layout.
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		SDW_API PushConstantBuffer( ShaderWriter & writer
			, std::string const & name
			, ast::type::MemoryLayout layout = ast::type::MemoryLayout::eC
			, bool enabled = true );
		/**
		*\brief
		*	Ends the declaration: if enabled, adds the declaration statement and registers the buffer in the shader.
		*/
		SDW_API void end();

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
		*\return
		*	\p true if the buffer is enabled.
		*/
		bool isEnabled()const
		{
			return m_enabled;
		}

	private:
		ShaderWriter & m_writer;
		ast::ShaderBuilder & m_builder;
		stmt::PushConstantsBufferDeclPtr m_stmt;
		std::string m_name;
		ast::PcbInfo m_info;
		var::VariablePtr m_var;
		bool m_enabled;
	};

#if SDW_EnableStructHelper

	/**
	*\brief
	*	Push constants buffer declared from a compile time list of fields.
	*\tparam LayoutT
	*	The buffer memory layout.
	*\tparam FieldsT
	*	The buffer fields (StructFieldT, StructFieldArrayT...).
	*/
	template< ast::type::MemoryLayout LayoutT
		, typename... FieldsT >
	class PushConstantBufferHelperT
		: public StructHelperT< PushConstantBuffer, LayoutT, FieldsT... >
	{
	public:
		/**
		*\brief
		*	Constructor, declares the fields and ends the declaration.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The buffer variable name.
		*/
		PushConstantBufferHelperT( ShaderWriter & writer, const std::string & name )
			: StructHelperT< PushConstantBuffer, LayoutT, FieldsT... >{ writer, name, LayoutT }
		{
		}
	};

	template< typename... FieldsT >
	using PushConstantBufferHelperStd140T = PushConstantBufferHelperT< ast::type::MemoryLayout::eStd140, FieldsT... >; //!< Push constants buffer helper with std140 layout.
	template< typename... FieldsT >
	using PushConstantBufferHelperStd430T = PushConstantBufferHelperT< ast::type::MemoryLayout::eStd430, FieldsT... >; //!< Push constants buffer helper with std430 layout.
	template< typename... FieldsT >
	using PushConstantBufferHelperScalarT = PushConstantBufferHelperT< ast::type::MemoryLayout::eScalar, FieldsT... >; //!< Push constants buffer helper with scalar layout.
	template< typename... FieldsT >
	using PushConstantBufferHelperCT = PushConstantBufferHelperT< ast::type::MemoryLayout::eC, FieldsT... >; //!< Push constants buffer helper with C layout.

#endif
}

#include "PushConstantBuffer.inl"

#endif
