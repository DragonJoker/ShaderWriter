/*
See LICENSE file in root folder
*/
#ifndef ___AST_Variable_H___
#define ___AST_Variable_H___
#pragma once

#include "ShaderAST/Type/Type.hpp"
#include "ShaderAST/Var/FlagHolder.hpp"

namespace ast::var
{
	/**
	*\brief
	*	A shader variable (or function), identified by its ID, with a name, a type, flags, and an optional outer variable (for members).
	*/
	class Variable
		: public FlagHolder
	{
	public:
		/**
		*\brief
		*	Constructor.
		*	Adds var::Flag::eMember if \p outer is not null, and var::Flag::eUniform and var::Flag::eConstant for opaque types.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] outer
		*	The outer variable, may be null.
		*\param[in] type
		*	The variable type.
		*\param[in] flags
		*	The variable flags (combination of var::Flag).
		*/
		SDAST_API Variable( EntityName nameId
			, VariablePtr outer
			, type::TypePtr type
			, uint64_t flags );
		/**
		*\brief
		*	Built-in variable constructor.
		*	Adds var::Flag::eBuiltin, the name is the built-in name, prefixed with "In" and/or "Out" for shader inputs/outputs.
		*\param[in] id
		*	The variable ID.
		*\param[in] builtin
		*	The built-in.
		*\param[in] type
		*	The variable type.
		*\param[in] flags
		*	The variable flags (combination of var::Flag).
		*/
		SDAST_API Variable( uint32_t id
			, Builtin builtin
			, type::TypePtr type
			, uint64_t flags );

		/**
		*\brief
		*	Constructor, without flags.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] outer
		*	The outer variable, may be null.
		*\param[in] type
		*	The variable type.
		*/
		Variable( EntityName nameId
			, VariablePtr outer
			, type::TypePtr type )
			: Variable{ std::move( nameId ), std::move( outer ), std::move( type ), 0ULL }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] outer
		*	The outer variable, may be null.
		*\param[in] type
		*	The variable type.
		*\param[in] flag
		*	The variable flag.
		*/
		Variable( EntityName nameId
			, VariablePtr outer
			, type::TypePtr type
			, Flag flag )
			: Variable{ std::move( nameId ), std::move( outer ), std::move( type ), uint64_t( flag ) }
		{
		}

		/**
		*\brief
		*	Constructor, for a non member variable without flags.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] type
		*	The variable type.
		*/
		Variable( EntityName nameId
			, type::TypePtr type )
			: Variable{ std::move( nameId ), nullptr, std::move( type ), 0ULL }
		{
		}

		/**
		*\brief
		*	Constructor, for a non member variable.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] type
		*	The variable type.
		*\param[in] flag
		*	The variable flag.
		*/
		Variable( EntityName nameId
			, type::TypePtr type
			, Flag flag )
			: Variable{ std::move( nameId ), nullptr, std::move( type ), uint64_t( flag ) }
		{
		}

		/**
		*\brief
		*	Constructor, for a non member variable.
		*\param[in] nameId
		*	The variable ID and name.
		*\param[in] type
		*	The variable type.
		*\param[in] flags
		*	The variable flags (combination of var::Flag).
		*/
		Variable( EntityName nameId
			, type::TypePtr type
			, uint64_t flags )
			: Variable{ std::move( nameId ), nullptr, std::move( type ), flags }
		{
		}

		/**
		*\brief
		*	Retrieves the full name of the variable.
		*\return
		*	The name prefixed with the outer variable's name ("outer.name") for member variables, the name otherwise.
		*/
		SDAST_API std::string getFullName()const;

		/**
		*\brief
		*	Retrieves the variable type.
		*\return
		*	The type.
		*/
		type::TypePtr getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Replaces the variable type.
		*\param[in] type
		*	The new type.
		*/
		void updateType( type::TypePtr type )
		{
			m_type = type;
		}

		/**
		*\brief
		*	Retrieves the variable name.
		*\return
		*	The name.
		*/
		std::string const & getName()const
		{
			return m_nameId.name;
		}

		/**
		*\brief
		*	Retrieves the variable ID and name.
		*\return
		*	The entity name.
		*/
		EntityName const & getEntityName()const
		{
			return m_nameId;
		}

		/**
		*\brief
		*	Retrieves the outer variable.
		*\return
		*	The outer variable, null for non member variables.
		*/
		VariablePtr getOuter()const
		{
			return m_outer;
		}

		/**
		*\brief
		*	Retrieves the outer variable, or its own outer variable if it is itself a member variable (goes up two levels at most).
		*\return
		*	The variable.
		*/
		VariablePtr getOutermost()const
		{
			if ( m_outer->isMemberVar() )
			{
				return m_outer->getOuter();
			}

			return m_outer;
		}

		/**
		*\brief
		*	Tells if the variable is a member variable.
		*\return
		*	\p true if it has var::Flag::eMember and an outer variable.
		*/
		bool isMemberVar()const
		{
			AST_Assert( hasFlag( Flag::eMember ) == bool( m_outer ) );
			return hasFlag( Flag::eMember )
				&& m_outer;
		}

		/**
		*\brief
		*	Retrieves the variable ID.
		*\return
		*	The ID.
		*/
		uint32_t getId()const
		{
			return m_nameId.id;
		}

		/**
		*\brief
		*	Retrieves the built-in.
		*\return
		*	The built-in, Builtin::eNone if the variable is not a built-in.
		*/
		Builtin getBuiltin()const
		{
			return ( isBuiltin()
				? m_builtin
				: Builtin::eNone );
		}

	private:
		EntityName m_nameId;
		VariablePtr m_outer;
		type::TypePtr m_type{};
		Builtin m_builtin;
	};

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, VariablePtr outer
		, type::TypePtr type )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, outer
			, type
			, Flag::eNone );
	}

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, VariablePtr outer
		, type::TypePtr type
		, Flag flag )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, outer
			, type
			, uint64_t( flag ) );
	}

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\param[in] flags
	*	The variable flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, VariablePtr outer
		, type::TypePtr type
		, uint64_t flags )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, outer
			, type
			, flags );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] type
	*	The variable type.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, type::TypePtr type )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, type
			, Flag::eNone );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] type
	*	The variable type.
	*\param[in] flags
	*	The variable flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, type::TypePtr type
		, uint64_t flags )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, type
			, flags );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] nameId
	*	The variable ID and name.
	*\param[in] type
	*	The variable type.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( EntityName nameId
		, type::TypePtr type
		, Flag flag )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, type
			, uint64_t( flag ) );
	}

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] id
	*	The variable ID.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, VariablePtr outer
		, type::TypePtr type
		, std::string name )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, outer
			, type
			, Flag::eNone );
	}

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] id
	*	The variable ID.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, VariablePtr outer
		, type::TypePtr type
		, std::string name
		, Flag flag )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, outer
			, type
			, uint64_t( flag ) );
	}

	/**
	*\brief
	*	Creates a variable, member of \p outer (var::Flag::eMember is added if \p outer is not null).
	*\param[in] id
	*	The variable ID.
	*\param[in] outer
	*	The outer variable, may be null.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\param[in] flags
	*	The variable flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, VariablePtr outer
		, type::TypePtr type
		, std::string name
		, uint64_t flags )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, outer
			, type
			, flags );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] id
	*	The variable ID.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, type::TypePtr type
		, std::string name )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, type
			, Flag::eNone );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] id
	*	The variable ID.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\param[in] flags
	*	The variable flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, type::TypePtr type
		, std::string name
		, uint64_t flags )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, type
			, flags );
	}

	/**
	*\brief
	*	Creates a variable.
	*\param[in] id
	*	The variable ID.
	*\param[in] type
	*	The variable type.
	*\param[in] name
	*	The variable name.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeVariable( uint32_t id
		, type::TypePtr type
		, std::string name
		, Flag flag )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, type
			, uint64_t( flag ) );
	}

	/**
	*\brief
	*	Creates a built-in variable (adds var::Flag::eBuiltin).
	*\param[in] id
	*	The variable ID.
	*\param[in] builtin
	*	The built-in.
	*\param[in] type
	*	The variable type.
	*\param[in] flag
	*	The variable flag.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeBuiltin( uint32_t id
		, Builtin builtin
		, type::TypePtr type
		, Flag flag )
	{
		return std::make_shared< Variable >( id
			, builtin
			, type
			, uint64_t( flag ) | uint64_t( Flag::eBuiltin ) );
	}

	/**
	*\brief
	*	Creates a built-in variable (adds var::Flag::eBuiltin).
	*\param[in] id
	*	The variable ID.
	*\param[in] builtin
	*	The built-in.
	*\param[in] type
	*	The variable type.
	*\param[in] flags
	*	The variable flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeBuiltin( uint32_t id
		, Builtin builtin
		, type::TypePtr type
		, uint64_t flags )
	{
		return std::make_shared< Variable >( id
			, builtin
			, type
			, flags | uint64_t( Flag::eBuiltin ) );
	}

	/**
	*\brief
	*	Creates a function variable (adds var::Flag::eFunction).
	*\param[in] id
	*	The variable ID.
	*\param[in] type
	*	The function type.
	*\param[in] name
	*	The function name.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeFunction( uint32_t id
		, type::FunctionPtr type
		, std::string name )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, type
			, Flag::eFunction );
	}

	/**
	*\brief
	*	Creates a function variable (adds var::Flag::eFunction).
	*\param[in] id
	*	The variable ID.
	*\param[in] type
	*	The function type.
	*\param[in] name
	*	The function name.
	*\param[in] flags
	*	Additional flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeFunction( uint32_t id
		, type::FunctionPtr type
		, std::string name
		, uint64_t flags )
	{
		return std::make_shared< Variable >( EntityName{ id, std::move( name ) }
			, type
			, flags | uint64_t( Flag::eFunction ) );
	}

	/**
	*\brief
	*	Creates a function variable (adds var::Flag::eFunction).
	*\param[in] nameId
	*	The function ID and name.
	*\param[in] type
	*	The function type.
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeFunction( EntityName nameId
		, type::FunctionPtr type )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, type
			, Flag::eFunction );
	}

	/**
	*\brief
	*	Creates a function variable (adds var::Flag::eFunction).
	*\param[in] nameId
	*	The function ID and name.
	*\param[in] type
	*	The function type.
	*\param[in] flags
	*	Additional flags (combination of var::Flag).
	*\return
	*	The created variable.
	*/
	inline VariablePtr makeFunction( EntityName nameId
		, type::FunctionPtr type
		, uint64_t flags )
	{
		return std::make_shared< Variable >( std::move( nameId )
			, type
			, flags | uint64_t( Flag::eFunction ) );
	}

	/**
	*\brief
	*	Retrieves the outermost variable, going up through the outer variables recursively.
	*\param[in] var
	*	The variable.
	*\return
	*	The outermost variable (\p var itself if it is not a member variable).
	*/
	inline VariablePtr getOutermost( VariablePtr var )
	{
		if ( var->isMemberVar() )
		{
			return getOutermost( var->getOuter() );
		}

		return var;
	}

	/**
	*\brief
	*	Equality operator.
	*\param[in] lhs
	*	The left hand variable.
	*\param[in] rhs
	*	The right hand variable.
	*\return
	*	Non zero if both pointers are equal, or if both are not null and have the same ID.
	*/
	inline uint32_t operator==( VariablePtr const & lhs
		, VariablePtr const & rhs )
	{
		return ( lhs.get() == rhs.get() )
			|| ( lhs != nullptr
				&& rhs != nullptr
				&& lhs->getId() == rhs->getId() );
	}
}

#endif
