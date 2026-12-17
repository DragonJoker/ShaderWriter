/*
See LICENSE file in root folder
*/
#ifndef ___SDW_MixedStructInstanceHelper_H___
#define ___SDW_MixedStructInstanceHelper_H___
#pragma once

#include "StructInstance.hpp"

#if SDW_EnableStructHelper

namespace sdw
{
	/**
	*\brief
	*	Helper to declare structure instances from a compile time list of fields,
	*	which can mix located (IO) fields and regular fields.
	*\tparam FlagT
	*	The shader input/output flag, used by makeIOType.
	*\tparam StructNameT
	*	The structure type name.
	*\tparam LayoutT
	*	The memory layout, used by makeType.
	*\tparam FieldsT
	*	The structure fields.
	*/
	template< ast::var::Flag FlagT
		, StringLiteralT StructNameT
		, ast::type::MemoryLayout LayoutT
		, typename... FieldsT >
	class MixedStructInstanceHelperT
		: public StructInstance
	{
		static_assert( sizeof...( FieldsT ) > 0
			, "A structure must have at least one field" );

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The instance expression.
		*\param[in] enabled
		*	Tells if the instance is enabled.
		*/
		MixedStructInstanceHelperT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true )
			: StructInstance{ writer, std::move( expr ), enabled }
		{
		}

		/**
		*\brief
		*	Retrieves a field description from its name.
		*\tparam FieldNameT
		*	The field name.
		*\return
		*	A default constructed instance of the matching field description, sdw::Void if not found.
		*/
		template< sdw::StringLiteralT FieldNameT >
		constexpr static auto getFieldByName()
		{
			return doGetFieldByName< FieldNameT, FieldsT... >();
		}

		/**
		*\tparam FieldNameT
		*	The field name.
		*\return
		*	\p true if the structure has a field with the given name.
		*/
		template< sdw::StringLiteralT FieldNameT >
		constexpr static bool hasFieldByName()
		{
			return ( ... || ( std::string_view( FieldNameT.value ) == FieldsT::Name ) );
		}

		/**
		*\brief
		*	Retrieves a member from its field name (compile time error if the field doesn't exist).
		*\tparam FieldNameT
		*	The field name.
		*\return
		*	The member (or member array).
		*/
		template< sdw::StringLiteralT FieldNameT >
		auto getMember()const
		{
			static_assert( hasFieldByName< FieldNameT >() );
			using FieldT = decltype( getFieldByName< FieldNameT >() );
			return FieldT::template get( *this );
		}

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, and declares its members (with locations) if it is empty.
		*\param[in] cache
		*	The types cache.
		*\param[in] entryPoint
		*	The shader entry point.
		*\return
		*	The IO structure type.
		*/
		static type::IOStructPtr makeIOType( type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( std::string( StructNameT.value )
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				( result->declMember( std::string( FieldsT::Name )
					, FieldsT::TypeT::makeType( cache )
					, FieldsT::ArraySize
					, FieldsT::Location )
					, ... );
			}

			return result;
		}

		/**
		*\brief
		*	Creates (or retrieves) the structure type, and declares its members if it is empty.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The structure type.
		*/
		static type::BaseStructPtr makeType( type::TypesCache & cache )
		{
			auto result = cache.getStruct( LayoutT
				, std::string( StructNameT.value ) );

			if ( result->empty() )
			{
				( result->declMember( std::string( FieldsT::Name )
					, FieldsT::TypeT::makeType( cache )
					, FieldsT::ArraySize )
					, ... );
			}

			return result;
		}

		using StructInstance::getMember;
		using StructInstance::getMemberArray;

	private:
		template< sdw::StringLiteralT FieldNameT >
		constexpr static auto doGetFieldByName()
		{
			return sdw::Void{};
		}

		template< sdw::StringLiteralT FieldNameT, typename FieldU, typename... FieldsU >
		constexpr static auto doGetFieldByName()
		{
			if constexpr ( std::string_view( FieldNameT.value ) == FieldU::Name )
			{
				return FieldU{};
			}
			else
			{
				return doGetFieldByName< FieldNameT, FieldsU... >();
			}
		}
	};
}
#endif

#endif
