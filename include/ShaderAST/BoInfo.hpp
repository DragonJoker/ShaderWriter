/*
See LICENSE file in root folder
*/
#ifndef ___AST_BoInfo_H___
#define ___AST_BoInfo_H___
#pragma once

#include "ShaderAST/Type/TypeAccelerationStructure.hpp"
#include "ShaderAST/Type/TypeArray.hpp"
#include "ShaderAST/Type/TypeCache.hpp"
#include "ShaderAST/Type/TypeStruct.hpp"

namespace ast
{
	/**
	*\brief
	*	Push constants buffer information (its interface block type).
	*/
	using PcbInfo = type::InterfaceBlock;
	/**
	*\brief
	*	Uniform buffer information (type and descriptor binding).
	*/
	using UboInfo = DescriptorInfoT< type::UniformBuffer >;
	/**
	*\brief
	*	Storage buffer information (type and descriptor binding).
	*/
	using SsboInfo = DescriptorInfoT< type::StorageBuffer >;
	/**
	*\brief
	*	Shader record buffer information (type and descriptor binding).
	*/
	using ShaderRecordInfo = DescriptorInfoT< type::BaseStruct >;

	/**
	*\brief
	*	Acceleration structure information (type and descriptor binding).
	*/
	struct AccStructInfo
		: DescriptorInfoT< type::AccelerationStructure >
	{
		/**
		*\brief
		*	Default constructor, creates an invalid info (null type, binding and set set to ~0u).
		*/
		AccStructInfo()
			: DescriptorInfoT{ nullptr, { ~0u, ~0u } }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] ptype
		*	The acceleration structure type.
		*\param[in] bind
		*	The descriptor binding point.
		*\param[in] set
		*	The descriptor set.
		*/
		AccStructInfo( type::AccelerationStructurePtr ptype
			, uint32_t bind
			, uint32_t set )
			: DescriptorInfoT{ ptype, { bind, set } }
		{
		}

		/**
		*\brief
		*	Checks the validity of the info.
		*\return
		*	\p true if the type is not null.
		*/
		bool isValid()const
		{
			return type != nullptr;
		}
	};
}

#endif
