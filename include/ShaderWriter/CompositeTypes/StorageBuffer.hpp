/*
See LICENSE file in root folder
*/
#ifndef ___SDW_StorageBuffer_H___
#define ___SDW_StorageBuffer_H___
#pragma once

#include "ShaderWriter/CompositeTypes/StructHelper.hpp"
#include "ShaderWriter/Helpers.hpp"

#include <ShaderAST/BoInfo.hpp>
#include <ShaderAST/Stmt/StmtShaderBufferDecl.hpp>

namespace sdw
{
	/**
	*\brief
	*	Shader storage buffer value.
	*/
	struct StorageBuffer
		: public Value
	{
		SDW_DeclValue( SDW_INL_API, StorageBuffer );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The buffer expression (must be of storage buffer type).
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		SDW_API StorageBuffer( ShaderWriter & writer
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
		*	Declares an unsized (runtime sized) array member.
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
		*	Creates (or retrieves) a storage buffer type from the types cache.
		*\param[in] cache
		*	The types cache.
		*\param[in] name
		*	The buffer type name.
		*\param[in] layout
		*	The buffer memory layout.
		*\param[in] isArray
		*	The isArray flag forwarded to TypesCache::getStorageBuffer (\p true for array storage buffers).
		*\return
		*	The storage buffer type.
		*/
		SDW_API static ast::type::StorageBufferPtr makeType( ast::type::TypesCache & cache
			, std::string const & name
			, ast::type::MemoryLayout layout
			, bool isArray );

	private:
		SDW_API expr::ExprPtr makeMbrSelect( uint32_t mbrIndex )const;
		SDW_API expr::ExprPtr makeMbrSelect( std::string_view name )const;

	private:
		ast::type::StorageBufferPtr m_buffer;
		ast::var::VariablePtr m_var;
	};

#if SDW_EnableStructHelper

	/**
	*\brief
	*	Storage buffer declared from a compile time list of fields.
	*\tparam LayoutT
	*	The buffer memory layout.
	*\tparam FieldsT
	*	The buffer fields (StructFieldT, StructFieldArrayT...).
	*/
	template< ast::type::MemoryLayout LayoutT
		, typename ... FieldsT >
	class StorageBufferHelperT
		: public StructHelperT< StorageBuffer, LayoutT, FieldsT... >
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
		StorageBufferHelperT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true )
			: StructHelperT< StorageBuffer, LayoutT, FieldsT... >{ writer, std::move( expr ), enabled }
		{
		}

		/**
		*\brief
		*	Creates (or retrieves) the storage buffer type, with LayoutT memory layout.
		*\param[in] cache
		*	The types cache.
		*\param[in] name
		*	The buffer type name.
		*\param[in] isArray
		*	The isArray flag forwarded to TypesCache::getStorageBuffer.
		*\return
		*	The storage buffer type.
		*/
		static ast::type::StorageBufferPtr makeType( ast::type::TypesCache & cache
			, std::string const & name
			, bool isArray )
		{
			return makeStorageBufferType( cache, name, LayoutT, isArray );
		}
	};

	template< typename... FieldsT >
	using StorageBufferHelperStd140T = StorageBufferHelperT< ast::type::MemoryLayout::eStd140, FieldsT... >; //!< Storage buffer helper with std140 layout.
	template< typename... FieldsT >
	using StorageBufferHelperStd430T = StorageBufferHelperT< ast::type::MemoryLayout::eStd430, FieldsT... >; //!< Storage buffer helper with std430 layout.
	template< typename... FieldsT >
	using StorageBufferHelperScalarT = StorageBufferHelperT< ast::type::MemoryLayout::eScalar, FieldsT... >; //!< Storage buffer helper with scalar layout.

#endif
}

#include "StorageBuffer.inl"

#endif
