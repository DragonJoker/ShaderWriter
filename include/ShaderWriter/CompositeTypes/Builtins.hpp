/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Builtins_H___
#define ___SDW_Builtins_H___

#include "ShaderWriter/BaseTypes/Array.hpp"
#include "ShaderWriter/BaseTypes/Int.hpp"
#include "ShaderWriter/BaseTypes/Float.hpp"
#include "ShaderWriter/CompositeTypes/PerVertex.hpp"
#include "ShaderWriter/CompositeTypes/StructInstance.hpp"
#include "ShaderWriter/VecTypes/Vec3.hpp"
#include "ShaderWriter/VecTypes/Vec4.hpp"

namespace sdw
{
#pragma region Shader I/O
	/**
	*\name
	*	I/O.
	*/
	/**@{*/
	/**
	*\brief
	*	Placeholder for I/O empty types.
	*/
	template< ast::var::Flag FlagT >
	struct VoidT
		: public StructInstance
	{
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
		VoidT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the empty "SDW_Void" IO structure type.
		*\param[in] cache
		*	The types cache.
		*\param[in] entryPoint
		*	The shader entry point.
		*\return
		*	The IO structure type.
		*/
		static ast::type::IOStructPtr makeIOType( ast::type::TypesCache & cache
			, ast::EntryPoint entryPoint );
	};
	/**
	*\brief
	*	Entry point type.
	*\tparam EntryPointT
	*	The shader entry point.
	*\tparam FlagT
	*	The input/output flag.
	*\tparam DataT
	*	The data type template, instantiated with FlagT.
	*/
	template< ast::EntryPoint EntryPointT
		, ast::var::Flag FlagT
		, template< ast::var::Flag DataFlagT > typename DataT >
	struct EntryTypeT
		: public DataT< FlagT >
	{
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
		EntryTypeT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );
		
		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds input patch data for shaders.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct PatchInT
		: public EntryTypeT< ast::EntryPoint::eTessellationEvaluation, ast::var::Flag::ePatchInput, DataT >
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::ePatchInput; //!< The variable flag.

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
		PatchInT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds output patch data for shaders.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct PatchOutT
		: public EntryTypeT< ast::EntryPoint::eTessellationControl, ast::var::Flag::ePatchOutput, DataT >
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::ePatchOutput; //!< The variable flag.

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
		PatchOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds input data for shaders.
	*/
	template< ast::EntryPoint EntryPointT, template< ast::var::Flag FlagT > typename DataT >
	struct InputT
		: public EntryTypeT< EntryPointT, ast::var::Flag::eShaderInput, DataT >
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput; //!< The variable flag.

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
		InputT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds output data for shaders.
	*/
	template< ast::EntryPoint EntryPointT, template< ast::var::Flag FlagT > typename DataT >
	struct OutputT
		: public EntryTypeT< EntryPointT, ast::var::Flag::eShaderOutput, DataT >
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderOutput; //!< The variable flag.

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
		OutputT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds output data for shaders.
	*\remarks
	*	Uses the ast::var::Flag::ePerTask flag (task payload data).
	*/
	template< ast::EntryPoint EntryPointT
		, ast::var::Flag FlagT
		, template< ast::var::Flag DataFlagT > typename DataT >
	struct PerTaskT
		: public EntryTypeT< EntryPointT, ast::var::Flag::ePerTask, DataT >
	{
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
		PerTaskT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**
	*\brief
	*	Holds output data for shaders.
	*\remarks
	*	Uses the ast::var::Flag::ePerTaskNV flag (NV task payload data).
	*/
	template< ast::EntryPoint EntryPointT
		, ast::var::Flag FlagT
		, template< ast::var::Flag DataFlagT > typename DataT >
	struct PerTaskNVT
		: public EntryTypeT< EntryPointT, ast::var::Flag::ePerTaskNV, DataT >
	{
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
		PerTaskNVT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates (or retrieves) the IO structure type, through DataT< FlagT >::makeIOType.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to DataT< FlagT >::makeIOType.
		*\return
		*	The IO structure type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );
	};
	/**@}*/
#pragma endregion
}

#include "Builtins.inl"

#endif
