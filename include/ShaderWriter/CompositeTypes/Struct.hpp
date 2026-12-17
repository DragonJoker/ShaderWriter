/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Struct_H___
#define ___SDW_Struct_H___

#include "StructInstance.hpp"

#include <ShaderAST/Stmt/StmtStructureDecl.hpp>

namespace sdw
{
	/**
	*\brief
	*	Structure type declaration helper.
	*/
	class Struct
	{
	public:
		/**
		*\brief
		*	Constructor, creates (or retrieves) the structure type from the types cache.
		*\remarks
		*	Members are then declared with declMember, and the declaration is emitted by end().
		*\param[in] writer
		*	The shader writer.
		*\param[in] name
		*	The structure type name.
		*\param[in] layout
		*	The structure memory layout.
		*/
		SDW_API Struct( ShaderWriter & writer
			, std::string const & name
			, type::MemoryLayout layout = type::MemoryLayout::eStd140 );
		/**
		*\brief
		*	Constructor from an existing structure type, emits the structure declaration.
		*\param[in] writer
		*	The shader writer.
		*\param[in] type
		*	The structure type.
		*/
		SDW_API Struct( ShaderWriter & writer
			, ast::type::BaseStructPtr type );
		/**
		*\brief
		*	Ends the structure declaration (emits the structure declaration statement).
		*/
		SDW_API void end();
		/**
		*\brief
		*	Declares a variable of this structure type.
		*\param[in] name
		*	The variable name.
		*\param[in] enabled
		*	Tells if the variable is enabled (if not, no declaration statement is emitted).
		*\return
		*	The instance.
		*/
		template< typename InstanceT = StructInstance >
		InstanceT getInstance( std::string name
			, bool enabled )const;

		/**
		*\return
		*	The structure type.
		*/
		type::BaseStructPtr getType()const
		{
			return m_type;
		}

		/**
		*\param[in] name
		*	The member name.
		*\return
		*	\p true if the structure has a member with the given name.
		*/
		SDW_API bool hasMember( std::string const & name )const;
		/**
		*\brief
		*	Declares a non array member (boolean types are forbidden).
		*\param[in] name
		*	The member name.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*/
		template< typename ValueT, typename ... ParamsT >
		void declMember( std::string name
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares an array member (boolean types are forbidden).
		*\param[in] name
		*	The member name.
		*\param[in] dimension
		*	The array size.
		*\param[in] params
		*	The parameters forwarded to ValueT::makeType.
		*/
		template< typename ValueT, typename ... ParamsT >
		void declMember( std::string name
			, uint32_t dimension
			, ParamsT && ... params );
		/**
		*\brief
		*	Declares a structure member.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member structure type.
		*/
		SDW_API void declMember( std::string name
			, Struct const & type );

	private:
		ShaderWriter * m_writer{};
		ShaderBuilder * m_builder{};
		type::BaseStructPtr m_type{};
	};

	/**
	*\brief
	*	Shader input/output structure type declaration helper.
	*\remarks
	*	All members are private.
	*\tparam FlagT
	*	The shader input/output flag.
	*/
	template< var::Flag FlagT >
	class IOStructT
	{
	private:
		IOStructT( ShaderWriter & writer
			, ast::EntryPoint entryPoint
			, std::string name );
		IOStructT( ShaderWriter & writer
			, ast::type::IOStructPtr type );
		void end();

		type::IOStructPtr getType()const
		{
			return m_type;
		}

		template< typename ValueT, typename ... ParamsT >
		void declMember( std::string name
			, uint32_t location
			, ParamsT && ... params );
		template< typename ValueT, typename ... ParamsT >
		void declMember( std::string name
			, uint32_t dimension
			, uint32_t location
			, ParamsT && ... params );

	private:
		ShaderWriter * m_writer{};
		ShaderBuilder * m_builder{};
		type::IOStructPtr m_type{};
	};

	using InputStruct = IOStructT< var::Flag::eShaderInput >; //!< Shader input structure.
	using OutputStruct = IOStructT< var::Flag::eShaderOutput >; //!< Shader output structure.
}

#include "Struct.inl"

#endif
