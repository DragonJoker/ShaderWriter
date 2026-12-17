/*
See LICENSE file in root folder
*/
#ifndef ___SDW_BufferReference_H___
#define ___SDW_BufferReference_H___

#include "ShaderWriter/CompositeTypes/ArrayStorageBuffer.hpp"
#include "ShaderWriter/CompositeTypes/StorageBuffer.hpp"

namespace sdw
{
	/**
	*\brief
	*	Buffer reference (buffer device address) declaration helper.
	*\remarks
	*	Declares a forward pointer type to the buffer data type, and allows
	*	to create BufferT instances from 64 bits addresses.
	*\tparam BufferT
	*	The referenced buffer type (must provide a static makeType function).
	*/
	template< typename BufferT >
	class BufferReferenceT
	{
	public:
		/**
		*\brief
		*	Constructor, declares the buffer reference type (and its inner struct type) in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The buffer type name.
		*\param[in] layout
		*	The buffer memory layout.
		*\param[in] storage
		*	The pointer storage class.
		*\param[in] enabled
		*	Tells if the buffer reference is enabled.
		*\param[in] params
		*	The parameters forwarded to BufferT::makeType.
		*/
		template< typename ... ParamsT >
		BufferReferenceT( ShaderWriter & writer
			, std::string name
			, ast::type::MemoryLayout layout
			, ast::type::Storage storage
			, bool enabled
			, ParamsT && ... params );

		/**
		*\brief
		*	Creates a buffer instance from an address.
		*\remarks
		*	If a variable named \p instanceName already exists, it is reused.
		*	Otherwise the variable is registered and initialised from the address cast to a pointer.
		*\param[in] instanceName
		*	The instance name.
		*\param[in] address
		*	The buffer device address.
		*\return
		*	The buffer instance.
		*/
		BufferT operator()( std::string instanceName
			, UInt64 address );

		/**
		*\return
		*	\p true if the buffer reference is enabled.
		*/
		bool isEnabled()const
		{
			return m_enabled;
		}

	private:
		ShaderWriter & m_writer;
		std::string m_name{};
		ast::type::MemoryLayout m_layout{};
		ast::type::TypePtr m_type{};
		ast::type::TypePtr m_pointer{};
		bool m_enabled;
	};
}

#include "BufferReference.inl"

#endif
