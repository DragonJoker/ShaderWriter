/*
See LICENSE file in root folder
*/
#ifndef ___SDW_IOStructInstanceHelper_H___
#define ___SDW_IOStructInstanceHelper_H___
#pragma once

#include "MixedStructInstanceHelper.hpp"

#if SDW_EnableStructHelper

namespace sdw
{
	/**
	*\brief
	*	Helper to declare shader input/output structure instances,
	*	as a MixedStructInstanceHelperT with C memory layout.
	*\tparam FlagT
	*	The shader input/output flag.
	*\tparam StructNameT
	*	The structure type name.
	*\tparam FieldsT
	*	The structure fields.
	*/
	template< ast::var::Flag FlagT
		, StringLiteralT StructNameT
		, typename... FieldsT >
	class IOStructInstanceHelperT
		: public MixedStructInstanceHelperT< FlagT
			, StructNameT
			, ast::type::MemoryLayout::eC
			, FieldsT... >
	{
		using MyHelper = MixedStructInstanceHelperT< FlagT
			, StructNameT
			, ast::type::MemoryLayout::eC
			, FieldsT... >;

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
		IOStructInstanceHelperT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true )
			: MyHelper{ writer, std::move( expr ), enabled }
		{
		}

		using MyHelper::getMember;
		using MyHelper::getMemberArray;
	};
}
#endif

#endif
