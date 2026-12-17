/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeStorageBuffer_H___
#define ___AST_TypeStorageBuffer_H___
#pragma once

#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast::type
{
	/**
	*\brief
	*	Shader storage buffer type (Kind::eStorageBuffer), whose content is described by an explicit layout struct.
	*/
	class StorageBuffer
		: public Type
	{
	public:
		/**
		*\brief
		*	Constructor, retrieves the data struct type from the cache.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] name
		*	The data struct name.
		*\param[in] layout
		*	The data struct memory layout.
		*\param[in] isArray
		*	Tells if the buffer is an array of buffers.
		*/
		SDAST_API StorageBuffer( TypesCache & typesCache
			, std::string const & name
			, MemoryLayout layout
			, bool isArray );

		/**
		*\brief
		*	Retrieves the data struct type.
		*\return
		*	The data struct type.
		*/
		BaseStructPtr getDataType()const noexcept
		{
			return m_interface.getType();
		}

		/**
		*\brief
		*	Retrieves the data struct name.
		*\return
		*	The name.
		*/
		std::string const & getDataName()const noexcept
		{
			return m_interface.getName();
		}

		/**
		*\brief
		*	Retrieves the data struct memory layout.
		*\return
		*	The memory layout.
		*/
		MemoryLayout getMemoryLayout()const noexcept
		{
			return getDataType()->getMemoryLayout();
		}

		/**
		*\brief
		*	Tells if the data struct has no member.
		*\return
		*	\p true if the data struct is empty.
		*/
		bool empty()const
		{
			return getDataType()->empty();
		}

		/**
		*\brief
		*	Tells if the buffer is an array of buffers.
		*\return
		*	The array status given at construction.
		*/
		bool isArray()const noexcept
		{
			return m_isArray;
		}

		/**
		*\brief
		*	Registers a member of a basic type in the buffer's data struct.
		*\tparam Kind
		*	The member type kind (boolean types are rejected at compile time).
		*\param[in] name
		*	The member name.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\return
		*	The member type, \p true if the member was added (\p false if it already existed), and the member index.
		*/
		template< type::Kind Kind >
		std::tuple< type::TypePtr, bool, uint32_t > registerMember( std::string name
			, uint32_t arraySize = ast::type::NotArray )
		{
			return m_interface.registerMember< Kind >( std::move( name ), arraySize );
		}

		/**
		*\brief
		*	Registers a member in the buffer's data struct, using the explicit layout equivalent of the given type.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\return
		*	The member type, \p true if the member was added (\p false if it already existed), and the member index.
		*/
		std::tuple< type::TypePtr, bool, uint32_t > registerMember( std::string name
			, type::TypePtr type
			, uint32_t arraySize = ast::type::NotArray )
		{
			return m_interface.registerMember( std::move( name ), type, arraySize );
		}

		/**
		*\brief
		*	Looks for a member by name.
		*\param[in] name
		*	The member name.
		*\return
		*	The member index, Struct::NotFound if not found.
		*/
		uint32_t findMember( std::string_view name )const
		{
			return m_interface.findMember( name );
		}

		/**
		*\brief
		*	Tells if a member with the given name exists.
		*\param[in] name
		*	The member name.
		*\return
		*	\p true if the member exists.
		*/
		bool hasMember( std::string_view name )const
		{
			return m_interface.hasMember( name );
		}

		/**
		*\brief
		*	Retrieves a member type by name.
		*\param[in] name
		*	The member name.
		*\return
		*	The member type (throws if not found).
		*/
		type::TypePtr getMember( std::string_view name )const
		{
			return m_interface.getMember( name );
		}

		/**
		*\brief
		*	Retrieves a member type by index.
		*\param[in] index
		*	The member index.
		*\return
		*	The member type.
		*/
		type::TypePtr getMember( uint32_t index )const
		{
			return m_interface.getMember( index );
		}

	private:
		InterfaceBlock m_interface;
		bool m_isArray;
	};
	using StorageBufferPtr = StorageBuffer *;//!< Pointer to a StorageBuffer.

	/**
	*\brief
	*	Computes the hash of a storage buffer type from its components.
	*\param[in] layout
	*	The data struct memory layout.
	*\param[in] name
	*	The data struct name.
	*\param[in] isArray
	*	The array status.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( MemoryLayout layout
		, std::string const & name
		, bool isArray
		, bool explicitLayout );
}

#endif
