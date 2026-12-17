/*
See LICENSE file in root folder
*/
#ifndef ___SDW_StructInstance_H___
#define ___SDW_StructInstance_H___

#include "ShaderWriter/Value.hpp"
#include "ShaderWriter/CompositeTypes/StructHelper.hpp"

#include <ShaderAST/Type/TypeStruct.hpp>

namespace sdw
{
	/**
	*\brief
	*	Creates a zero initialisation expression for the given type
	*	(recursing through arrays and structures).
	*\param[in] type
	*	The type.
	*\return
	*	The zero value expression.
	*/
	SDW_API ast::expr::ExprPtr getZeroValue( ast::type::TypePtr type );
	/**
	*\name
	*	Builtin member accessors.
	*\remarks
	*	Each function calls instance.getMember< T >( builtin ) (or getMemberArray) for the matching type.
	*/
	/**@{*/
	/**
	*\brief
	*	Retrieves a builtin member of type Boolean from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Boolean getBoolMember( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Int8 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Int8 getInt8Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Int16 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Int16 getInt16Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Int32 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Int32 getInt32Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Int64 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Int64 getInt64Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Int32 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Int32 getIntMember( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type UInt8 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API UInt8 getUInt8Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type UInt16 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API UInt16 getUInt16Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type UInt32 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API UInt32 getUInt32Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type UInt64 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API UInt64 getUInt64Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type UInt32 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API UInt32 getUIntMember( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Float from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Float getFloatMember( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Vec2 getVec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Vec3 getVec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Vec4 getVec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U8Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U8Vec2 getU8Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U8Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U8Vec3 getU8Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U8Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U8Vec4 getU8Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U16Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U16Vec2 getU16Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U16Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U16Vec3 getU16Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U16Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U16Vec4 getU16Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec2 getU32Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec3 getU32Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec4 getU32Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U64Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U64Vec2 getU64Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U64Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U64Vec3 getU64Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U64Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U64Vec4 getU64Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec2 getUVec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec3 getUVec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type U32Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API U32Vec4 getUVec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I8Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I8Vec2 getI8Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I8Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I8Vec3 getI8Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I8Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I8Vec4 getI8Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I16Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I16Vec2 getI16Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I16Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I16Vec3 getI16Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I16Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I16Vec4 getI16Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec2 getI32Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec3 getI32Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec4 getI32Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I64Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I64Vec2 getI64Vec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I64Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I64Vec3 getI64Vec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I64Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I64Vec4 getI64Vec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec2 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec2 getIVec2Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec3 getIVec3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type I32Vec4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API I32Vec4 getIVec4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Mat4x3 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Mat4x3 getMat4x3Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member of type Mat3x4 from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member.
	*/
	SDW_API Mat3x4 getMat3x4Member( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of Int32, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< Int32 > getIntMemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of UInt32, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< UInt32 > getUIntMemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of Float, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< Float > getFloatMemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of Vec4, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< Vec4 > getVec4MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of I32Vec2, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< I32Vec2 > getIVec2MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of I32Vec3, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< I32Vec3 > getIVec3MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of I32Vec4, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< I32Vec4 > getIVec4MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of U32Vec2, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< U32Vec2 > getUVec2MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of U32Vec3, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< U32Vec3 > getUVec3MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of U32Vec4, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< U32Vec4 > getUVec4MemberArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of arrays of Int32, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< Array< Int32 > > getIntMemberArrayArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**
	*\brief
	*	Retrieves a builtin member, as an array of arrays of Float, from a structure instance.
	*\param[in] instance
	*	The structure instance.
	*\param[in] builtin
	*	The builtin.
	*\return
	*	The member array.
	*/
	SDW_API Array< Array< Float > > getFloatMemberArrayArray( StructInstance const & instance
		, ast::Builtin builtin );
	/**@}*/

	/**
	*\brief
	*	Base class for structure type values.
	*/
	class StructInstance
		: public Value
	{
	public:
		SDW_DeclValue( SDW_INL_API, StructInstance );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The instance expression (must be of structure type).
		*\param[in] enabled
		*	Tells if the instance is enabled.
		*/
		SDW_API StructInstance( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\param[in] name
		*	The member name.
		*\return
		*	\p true if the structure has a member with the given name.
		*/
		bool hasMember( std::string_view name )const;
		/**
		*\brief
		*	Retrieves a member from its name.
		*\remarks
		*	For shader input/output structures, registers the matching shader input/output.
		*	If the member is not found, throws an ast::Exception, unless the structure
		*	has flags or \p optional is \p true, in which case a disabled dummy value is returned.
		*\param[in] name
		*	The member name.
		*\param[in] optional
		*	Tells if the member is optional.
		*\return
		*	The member.
		*/
		template< typename T >
		T getMember( std::string_view name
			, bool optional = false )const;
		/**
		*\brief
		*	Retrieves an optional member from its name.
		*\param[in] name
		*	The member name.
		*\param[in] optionalValue
		*	The value used when the member is not available.
		*\return
		*	The member, wrapped with its default value.
		*/
		template< ValueT T >
		DefaultedT< T > getMember( std::string_view name
			, T optionalValue )const;
		/**
		*\brief
		*	Retrieves an array member from its name.
		*\remarks
		*	Same behaviour as getMember.
		*\param[in] name
		*	The member name.
		*\param[in] optional
		*	Tells if the member is optional.
		*\return
		*	The member array.
		*/
		template< typename T >
		Array< T > getMemberArray( std::string_view name
			, bool optional = false )const;
		/**
		*\brief
		*	Retrieves an optional array member from its name.
		*\param[in] name
		*	The member name.
		*\param[in] optionalValue
		*	The value used when the member is not available.
		*\return
		*	The member array, wrapped with its default value.
		*/
		template< ValueT T >
		DefaultedT< Array< T > > getMemberArray( std::string_view name
			, Array< T > optionalValue )const;
		/**
		*\param[in] builtin
		*	The builtin.
		*\return
		*	\p true if the structure has a member for the given builtin.
		*/
		bool hasMember( ast::Builtin builtin );
		/**
		*\brief
		*	Retrieves a builtin member.
		*\param[in] builtin
		*	The builtin.
		*\return
		*	The member.
		*/
		template< typename T >
		T getMember( ast::Builtin builtin )const;
		/**
		*\brief
		*	Retrieves a builtin array member.
		*\param[in] builtin
		*	The builtin.
		*\return
		*	The member array.
		*/
		template< typename T >
		Array< T > getMemberArray( ast::Builtin builtin )const;

	protected:
		/**
		*\brief
		*	Creates an initialisation expression for the given structure type.
		*\remarks
		*	If \p rhs is null, all members are zero initialised.
		*	If \p rhs has the same type, its expression is returned.
		*	Otherwise, members are initialised from \p rhs members with the same name,
		*	or zero initialised when not found.
		*\param[in] type
		*	The structure type.
		*\param[in] rhs
		*	The source instance (can be null).
		*\return
		*	The initialisation expression.
		*/
		SDW_API static ast::expr::ExprPtr makeInitExpr( ast::type::StructPtr type
			, StructInstance const * rhs );

	private:
		ast::expr::ExprPtr doGetMember( uint32_t mbrIndex )const;

	private:
		type::StructPtr m_type{};
	};
}

/**
*\brief
*	Declares the constructors and assignment operators of a StructInstance derived class.
*\remarks
*	Declares a converting constructor from any StructInstance (members are copied by name,
*	see StructInstance::makeInitExpr), construction and assignment from ReturnWrapperT,
*	and defaulted copy/move operations and destructor.
*\param expdecl
*	The export declaration specifier.
*\param name
*	The class name.
*/
#define SDW_DeclStructInstance( expdecl, name )\
	template< typename ... ParamsT >\
	name( sdw::StructInstance const & rhs\
		, ParamsT && ... params )\
		: name{ *rhs.getWriter()\
			, sdw::StructInstance::makeInitExpr( name::makeType( sdw::findTypesCache( rhs ), std::forward< ParamsT >( params )... ), &rhs )\
			, rhs.isEnabled() }\
	{\
	}\
	expdecl name( sdw::ReturnWrapperT< name > const & rhs )\
		: name{ findWriterMandat( rhs )\
			, makeExpr( findWriterMandat( rhs ), rhs )\
			, rhs.isEnabled() }\
	{\
	}\
	expdecl name & operator=( sdw::ReturnWrapperT< name > const & rhs )\
	{\
		sdw::StructInstance::operator=( rhs );\
		return *this;\
	}\
	expdecl name & operator=( name const & rhs ) = default;\
	expdecl name & operator=( name && rhs )noexcept = default;\
	expdecl name( name const & rhs ) = default;\
	expdecl name( name && rhs )noexcept = default;\
	expdecl ~name()noexcept override = default

#include "StructInstance.inl"
#include "StructInstanceHelper.hpp"

#endif
