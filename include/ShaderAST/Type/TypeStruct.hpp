/*
See LICENSE file in root folder
*/
#ifndef ___AST_TypeStruct_H___
#define ___AST_TypeStruct_H___
#pragma once

#include "TypeArray.hpp"

#include "ShaderAST/Var/FlagHolder.hpp"

#include <vector>

namespace ast::type
{
	/**
	*\brief
	*	Memory layout rules used to compute struct members offsets, sizes and alignments.
	*/
	enum class MemoryLayout
	{
		eStd140,//!< std140 layout (vec4 padded arrays and structs).
		eStd430,//!< std430 layout.
		eC,//!< C layout: naive (tightly packed) sizes, alignment of 1.
		eScalar,//!< Scalar block layout.
		eShaderRecord,//!< Shader record buffer layout.
	};

	/**
	*\brief
	*	Builds the name of a builtin struct member.
	*\param[in] builtin
	*	The builtin.
	*\param[in] index
	*	The builtin index, Struct::UndefinedIndex if none.
	*\return
	*	The builtin name, suffixed with \p index when it is defined.
	*/
	SDAST_API std::string getRealName( Builtin builtin
		, uint32_t index );

	/**
	*\brief
	*	Base class for struct types (Kind::eStruct, or Kind::eRayDesc), holding a list of members.
	*/
	class Struct
		: public Type
	{
		friend class TypesCache;

	public:
		static constexpr uint32_t NotFound = ~0u;//!< Returned by findMember when the member doesn't exist.
		static constexpr uint32_t InvalidLocation = ~0u;//!< Location value for members without location.
		static constexpr uint32_t UndefinedIndex = ~0u;//!< Builtin index value for non indexed builtins.

		/**
		*\brief
		*	A struct member description.
		*/
		struct Member
		{
			Member() = default;
			/**
			*\brief
			*	Constructor for a builtin member, its name is computed from the builtin.
			*\param[in] ptype
			*	The member type.
			*\param[in] pbuiltin
			*	The builtin.
			*\param[in] pbuiltinIndex
			*	The builtin index.
			*/
			Member( TypePtr ptype
				, Builtin pbuiltin
				, uint32_t pbuiltinIndex = UndefinedIndex )
				: type{ std::move( ptype ) }
				, builtin{ pbuiltin }
				, name{ getRealName( pbuiltin, pbuiltinIndex ) }
				, builtinIndex{ pbuiltinIndex }
			{
			}

			/**
			*\brief
			*	Constructor for a named member.
			*\param[in] ptype
			*	The member type.
			*\param[in] pname
			*	The member name.
			*\param[in] poffset
			*	The member offset in the struct.
			*\param[in] psize
			*	The member size.
			*\param[in] parrayStride
			*	The member array stride (0 if not an array).
			*/
			Member( TypePtr ptype
				, std::string pname
				, uint32_t poffset
				, uint32_t psize
				, uint32_t parrayStride )
				: type{ std::move( ptype ) }
				, name{ std::move( pname ) }
				, offset{ poffset }
				, size{ psize }
				, arrayStride{ parrayStride }
			{
			}

			/**
			*\brief
			*	Constructor for a named member with a location.
			*\param[in] ptype
			*	The member type.
			*\param[in] pname
			*	The member name.
			*\param[in] poffset
			*	The member offset in the struct.
			*\param[in] psize
			*	The member size.
			*\param[in] parrayStride
			*	The member array stride (0 if not an array).
			*\param[in] plocation
			*	The member location.
			*/
			Member( TypePtr ptype
				, std::string pname
				, uint32_t poffset
				, uint32_t psize
				, uint32_t parrayStride
				, uint32_t plocation )
				: type{ std::move( ptype ) }
				, name{ std::move( pname ) }
				, offset{ poffset }
				, size{ psize }
				, arrayStride{ parrayStride }
				, location{ plocation }
			{
			}

			TypePtr type{};//!< The member type.
			Builtin builtin{};//!< The builtin, Builtin::eNone for user defined members.
			std::string name{};//!< The member name.
			uint32_t offset{};//!< The member offset in the struct.
			uint32_t size{};//!< The member size.
			uint32_t arrayStride{};//!< The member array stride.
			uint32_t location{ InvalidLocation };//!< The member location (for IO structs).
			uint32_t builtinIndex{ UndefinedIndex };//!< The builtin index, for indexed builtins.
		};

	private:
		SDAST_API Struct( TypesCache & typesCache
			, Struct * parent
			, uint32_t index
			, StructPtr copy );
		SDAST_API Struct( TypesCache & typesCache
			, Struct & parent
			, uint32_t index
			, StructPtr copy );

	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] layout
		*	The struct memory layout.
		*\param[in] name
		*	The struct name.
		*\param[in] flag
		*	The IO flags (shader/patch input/output, per task, ...).
		*\param[in] kind
		*	The type kind (Kind::eStruct or Kind::eRayDesc).
		*\param[in] entryPoint
		*	The shader stage, for IO structs.
		*\param[in] explicitLayout
		*	Tells if the struct requires an explicit memory layout.
		*/
		SDAST_API Struct( TypesCache & typesCache
			, MemoryLayout layout
			, std::string name
			, var::Flag flag
			, Kind kind = Kind::eStruct
			, EntryPoint entryPoint = EntryPoint::eNone
			, bool explicitLayout = false );

	public:
		/**
		*\brief
		*	Retrieves a member by index.
		*\param[in] index
		*	The member index.
		*\return
		*	The member.
		*/
		SDAST_API Member getMember( uint32_t index )const;
		/**
		*\brief
		*	Retrieves a member by name.
		*\param[in] name
		*	The member name.
		*\return
		*	The member, throws if it is not found.
		*/
		SDAST_API Member getMember( std::string_view name )const;
		/**
		*\brief
		*	Looks for a member by name.
		*\param[in] name
		*	The member name.
		*\return
		*	The member index, NotFound if not found.
		*/
		SDAST_API uint32_t findMember( std::string_view name )const;
		/**
		*\brief
		*	Retrieves a builtin member.
		*\param[in] builtin
		*	The builtin.
		*\param[in] index
		*	The builtin index.
		*\return
		*	The member, throws if it is not found.
		*/
		SDAST_API Member getMember( Builtin builtin
			, uint32_t index = UndefinedIndex )const;
		/**
		*\brief
		*	Looks for a builtin member.
		*\param[in] builtin
		*	The builtin.
		*\param[in] index
		*	The builtin index.
		*\return
		*	The member index, NotFound if not found.
		*/
		SDAST_API uint32_t findMember( Builtin builtin
			, uint32_t index = UndefinedIndex )const;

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
			return findMember( name ) != NotFound;
		}

		/**
		*\brief
		*	Tells if a builtin member exists.
		*\param[in] builtin
		*	The builtin.
		*\param[in] index
		*	The builtin index.
		*\return
		*	\p true if the member exists.
		*/
		bool hasMember( Builtin builtin
			, uint32_t index = UndefinedIndex )const
		{
			return findMember( builtin, index ) != NotFound;
		}

		/**
		*\brief
		*	Retrieves the struct name.
		*\return
		*	The name.
		*/
		std::string const & getName()const noexcept
		{
			return m_name;
		}

		/**
		*\brief
		*	Retrieves the members count.
		*\return
		*	The number of members.
		*/
		size_t size()const noexcept
		{
			return m_members.size();
		}

		/**
		*\brief
		*	Tells if the struct has no member.
		*\return
		*	\p true if the members list is empty.
		*/
		bool empty()const noexcept
		{
			return m_members.empty();
		}

		/**
		*\brief
		*	Retrieves an iterator to the first member.
		*\return
		*	The members list begin iterator.
		*/
		auto begin()const noexcept
		{
			return m_members.begin();
		}

		/**
		*\brief
		*	Retrieves an iterator past the last member.
		*\return
		*	The members list end iterator.
		*/
		auto end()const noexcept
		{
			return m_members.end();
		}

		/**
		*\brief
		*	Retrieves the first member.
		*\return
		*	A copy of the first member.
		*/
		auto front()const noexcept
		{
			return m_members.front();
		}

		/**
		*\brief
		*	Retrieves the last member.
		*\return
		*	A copy of the last member.
		*/
		auto back()const noexcept
		{
			return m_members.back();
		}

		/**
		*\brief
		*	Retrieves the struct memory layout.
		*\return
		*	The memory layout.
		*/
		MemoryLayout getMemoryLayout()const noexcept
		{
			return m_layout;
		}

		/**
		*\brief
		*	Retrieves the IO flags.
		*\return
		*	The flags, as a combination of var::Flag.
		*/
		uint64_t getFlag()const noexcept
		{
			return uint64_t( m_flag );
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::eShaderInput flag.
		*\return
		*	\p true for a shader input struct.
		*/
		bool isShaderInput()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::eShaderInput );
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::eShaderOutput flag.
		*\return
		*	\p true for a shader output struct.
		*/
		bool isShaderOutput()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::eShaderOutput );
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::ePatchInput flag.
		*\return
		*	\p true for a patch input struct.
		*/
		bool isPatchInput()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::ePatchInput );
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::ePatchOutput flag.
		*\return
		*	\p true for a patch output struct.
		*/
		bool isPatchOutput()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::ePatchOutput );
		}

		/**
		*\brief
		*	Tells if the struct is a shader or patch input.
		*\return
		*	\p true for an input struct.
		*/
		bool isInput()const noexcept
		{
			return isShaderInput() || isPatchInput();
		}

		/**
		*\brief
		*	Tells if the struct is a shader or patch output.
		*\return
		*	\p true for an output struct.
		*/
		bool isOutput()const noexcept
		{
			return isShaderOutput() || isPatchOutput();
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::ePerTaskNV flag.
		*\return
		*	\p true for a per task (NV) struct.
		*/
		bool isPerTaskNV()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::ePerTaskNV );
		}

		/**
		*\brief
		*	Tells if the struct has the var::Flag::ePerTask flag.
		*\return
		*	\p true for a per task struct.
		*/
		bool isPerTask()const noexcept
		{
			return hasFlag( getFlag(), var::Flag::ePerTask );
		}

		/**
		*\brief
		*	Retrieves the shader stage the struct is bound to.
		*\return
		*	The entry point, EntryPoint::eNone for non IO structs.
		*/
		EntryPoint getEntryPoint()const noexcept
		{
			return m_entryPoint;
		}

		/**
		*\brief
		*	Tells if the struct is an IOStruct.
		*\return
		*	\p false.
		*/
		virtual bool isIOStruct()const noexcept
		{
			return false;
		}

	protected:
		/**
		*\brief
		*	Looks up a member by name, and computes the data needed to add it.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\return
		*	The member type size in the struct layout, the member offset, \p true if the member already exists, and the member index.
		*/
		std::tuple< uint32_t, uint32_t, bool, uint32_t > doLookupMember( std::string_view name
			, TypePtr type );
		/**
		*\brief
		*	Appends a member and updates the members offsets.
		*\param[in] member
		*	The member to add.
		*/
		void doAddMember( Member const & member );

	private:
		void doCopyMembers( Struct const & rhs );
		void doUpdateOffsets();

	private:
		std::string m_name;
		std::vector< Member > m_members;
		MemoryLayout m_layout;
		var::Flag m_flag{};
		EntryPoint m_entryPoint;
	};

	/**
	*\brief
	*	Regular (non IO) struct type.
	*/
	class BaseStruct
		: public Struct
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] layout
		*	The struct memory layout.
		*\param[in] name
		*	The struct name.
		*\param[in] kind
		*	The type kind.
		*\param[in] explicitLayout
		*	Tells if the struct requires an explicit memory layout.
		*/
		SDAST_API BaseStruct( TypesCache & typesCache
			, MemoryLayout layout
			, std::string name
			, Kind kind
			, bool explicitLayout );

	public:
		/**
		*\brief
		*	Constructor, for a Kind::eStruct type.
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] layout
		*	The struct memory layout.
		*\param[in] name
		*	The struct name.
		*\param[in] explicitLayout
		*	Tells if the struct requires an explicit memory layout.
		*/
		SDAST_API BaseStruct( TypesCache & typesCache
			, MemoryLayout layout
			, std::string name
			, bool explicitLayout );

		/**
		*\brief
		*	Declares a builtin member.
		*\remarks
		*	\p type must not be a struct type.
		*\param[in] builtin
		*	The builtin.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] index
		*	The builtin index.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( Builtin builtin
			, TypePtr type
			, uint32_t arraySize
			, uint32_t index = UndefinedIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a named member, IO struct types are converted to their base struct equivalent.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( std::string name
			, TypePtr type
			, uint32_t arraySize
			, bool enabled = true );
		/**
		*\brief
		*	Declares a builtin member of a basic type.
		*\param[in] builtin
		*	The builtin.
		*\param[in] kind
		*	The member type kind.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] index
		*	The builtin index.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( Builtin builtin
			, Kind kind
			, uint32_t arraySize
			, uint32_t index = UndefinedIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a named member of a basic type.
		*\param[in] name
		*	The member name.
		*\param[in] kind
		*	The member type kind.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( std::string name
			, Kind kind
			, uint32_t arraySize
			, bool enabled = true );

		/**
		*\brief
		*	Retrieves the IO struct equivalent of this struct, filling it with this struct's members if it is empty.
		*\param[in] entryPoint
		*	The shader stage.
		*\param[in] flag
		*	The IO flags.
		*\param[in] baseLocation
		*	The location of the first member, the following ones being incremented.
		*\return
		*	The IO struct.
		*/
		SDAST_API IOStructPtr getIOStruct( EntryPoint entryPoint, var::Flag flag, uint32_t baseLocation )const;

		/**
		*\brief
		*	Declares a named non array member.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		std::tuple< Member, bool, uint32_t > declMember( std::string name
			, TypePtr type
			, bool enabled = true )
		{
			return declMember( std::move( name )
				, std::move( type )
				, NotArray
				, enabled );
		}

		/**
		*\brief
		*	Declares a named non array member of a basic type.
		*\param[in] name
		*	The member name.
		*\param[in] kind
		*	The member type kind.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		std::tuple< Member, bool, uint32_t > declMember( std::string name
			, Kind kind
			, bool enabled = true )
		{
			return declMember( std::move( name )
				, kind
				, NotArray
				, enabled );
		}

	private:
		std::tuple< Member, bool, uint32_t > doCreateMember( TypePtr type
			, std::string name );
		std::tuple< Member, bool, uint32_t > doCreateMember( TypePtr type
			, Builtin builtin
			, uint32_t index );
	};

	/**
	*\brief
	*	Shader stage input/output struct type, whose members can have locations.
	*/
	class IOStruct
		: public Struct
	{
	public:
		/**
		*\brief
		*	Constructor, the struct name is \p name suffixed by getNameSuffix().
		*\param[in] typesCache
		*	The types cache owning this type.
		*\param[in] layout
		*	The struct memory layout.
		*\param[in] name
		*	The base struct name.
		*\param[in] entryPoint
		*	The shader stage.
		*\param[in] flag
		*	The IO flags.
		*\param[in] explicitLayout
		*	Tells if the struct requires an explicit memory layout.
		*/
		SDAST_API IOStruct( TypesCache & typesCache
			, MemoryLayout layout
			, std::string name
			, EntryPoint entryPoint
			, var::Flag flag
			, bool explicitLayout = false );

		/**
		*\brief
		*	Declares a builtin member.
		*\remarks
		*	\p type must not be a struct type.
		*\param[in] builtin
		*	The builtin.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] index
		*	The builtin index.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( Builtin builtin
			, TypePtr type
			, uint32_t arraySize
			, uint32_t index = UndefinedIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a named member, base struct types are converted to their IO struct equivalent.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] location
		*	The member location.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( std::string name
			, TypePtr type
			, uint32_t arraySize
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a builtin member of a basic type.
		*\param[in] builtin
		*	The builtin.
		*\param[in] kind
		*	The member type kind.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] index
		*	The builtin index.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( Builtin builtin
			, Kind kind
			, uint32_t arraySize
			, uint32_t index = UndefinedIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a named member of a basic type.
		*\param[in] name
		*	The member name.
		*\param[in] kind
		*	The member type kind.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\param[in] location
		*	The member location.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		SDAST_API std::tuple< Member, bool, uint32_t > declMember( std::string name
			, Kind kind
			, uint32_t arraySize
			, uint32_t location
			, bool enabled = true );

		/**
		*\brief
		*	Retrieves the base struct equivalent of this struct, filling it with this struct's members if it is empty.
		*\param[in] layout
		*	The base struct memory layout.
		*\return
		*	The base struct.
		*/
		SDAST_API BaseStructPtr getBaseStruct( MemoryLayout layout )const;

		/**
		*\brief
		*	Builds the IO struct name suffix from the shader stage and IO flags.
		*\param[in] entryPoint
		*	The shader stage.
		*\param[in] flag
		*	The IO flags.
		*\return
		*	The entry point name, followed by "Patch" for patch IO, then "Output" or "Input".
		*/
		SDAST_API static std::string getNameSuffix( ast::EntryPoint entryPoint
			, var::Flag flag );

		/**
		*\brief
		*	Declares a named non array member.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] location
		*	The member location.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		std::tuple< Member, bool, uint32_t > declMember( std::string name
			, TypePtr type
			, uint32_t location
			, bool enabled = true )
		{
			return declMember( std::move( name )
				, std::move( type )
				, NotArray
				, location
				, enabled );
		}

		/**
		*\brief
		*	Declares a named non array member of a basic type.
		*\param[in] name
		*	The member name.
		*\param[in] kind
		*	The member type kind.
		*\param[in] location
		*	The member location.
		*\param[in] enabled
		*	If \p false, the member is not declared.
		*\return
		*	The member, \p true if it was added (\p false if it already existed or is disabled), and the member index.
		*/
		std::tuple< Member, bool, uint32_t > declMember( std::string name
			, Kind kind
			, uint32_t location
			, bool enabled = true )
		{
			return declMember( std::move( name )
				, kind
				, NotArray
				, location
				, enabled );
		}

		/**
		*\brief
		*	Tells if the struct is an IOStruct.
		*\return
		*	\p true.
		*/
		bool isIOStruct()const noexcept override
		{
			return true;
		}

	private:
		std::tuple< Member, bool, uint32_t > doCreateMember( TypePtr type
			, std::string name
			, uint32_t location );
		std::tuple< Member, bool, uint32_t > doCreateMember( TypePtr type
			, Builtin builtin
			, uint32_t index );

	private:
		std::string m_baseName;
	};

	/**
	*\brief
	*	Ray description struct type (Kind::eRayDesc), with Origin, TMin, Direction and TMax members.
	*/
	struct RayDesc
		: public BaseStruct
	{
		/**
		*\brief
		*	Constructor, declares the members.
		*\param[in] typesCache
		*	The types cache owning this type.
		*/
		SDAST_API explicit RayDesc( TypesCache & typesCache );
	};

	using RayDescPtr = RayDesc *;//!< Pointer to a RayDesc.

	/**
	*\brief
	*	Retrieves the struct type wrapped in a type.
	*\remarks
	*	Unwraps pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*\param[in] type
	*	The type.
	*\return
	*	The struct type, \p nullptr if none was found.
	*/
	SDAST_API type::Struct const * getStructType( type::Type const & type );
	/**
	*\brief
	*	Retrieves the struct type wrapped in a type.
	*\remarks
	*	Unwraps pointers, ray tracing wrappers, shader stage IO types and buffer types.
	*\param[in] type
	*	The type.
	*\return
	*	The struct type, \p nullptr if none was found.
	*/
	SDAST_API type::StructPtr getStructType( type::TypePtr type );

	/**
	*\brief
	*	Computes the hash of a base struct type from its components.
	*\param[in] layout
	*	The memory layout.
	*\param[in] name
	*	The struct name.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( MemoryLayout layout
		, std::string const & name
		, bool explicitLayout );
	/**
	*\brief
	*	Computes the hash of an IO struct type from its components.
	*\param[in] layout
	*	The memory layout.
	*\param[in] name
	*	The struct name.
	*\param[in] entryPoint
	*	The shader stage.
	*\param[in] flag
	*	The IO flags.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( MemoryLayout layout
		, std::string const & name
		, EntryPoint entryPoint
		, var::Flag flag
		, bool explicitLayout );
	/**
	*\brief
	*	Computes the hash of a struct member type from its components.
	*\param[in] type
	*	The non member type.
	*\param[in] parent
	*	The parent struct.
	*\param[in] mbrIndex
	*	The member index.
	*\return
	*	The combined hash.
	*/
	SDAST_API size_t getHash( TypePtr type
		, StructPtr parent
		, uint32_t mbrIndex );

	/**
	*\brief
	*	Compares two struct types.
	*\param[in] lhs,rhs
	*	The struct types to compare.
	*\return
	*	\p true if the types are equal as Type, have the same flags, and their members have equal types.
	*/
	SDAST_API bool operator==( Struct const & lhs, Struct const & rhs );

	/**
	*\brief
	*	Computes the size of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The size, in bytes.
	*/
	SDAST_API uint32_t getSize( Type const & type
		, MemoryLayout layout );
	/**
	*\brief
	*	Computes the size of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The size, in bytes.
	*/
	SDAST_API uint32_t getSize( TypePtr type
		, MemoryLayout layout );
	/**
	*\brief
	*	Computes the alignment of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The alignment, in bytes (1 for MemoryLayout::eC).
	*/
	SDAST_API uint32_t getAlignment( Type const & type
		, MemoryLayout layout );
	/**
	*\brief
	*	Computes the alignment of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The alignment, in bytes (1 for MemoryLayout::eC).
	*/
	SDAST_API uint32_t getAlignment( TypePtr type
		, MemoryLayout layout );
	/**
	*\brief
	*	Computes the array stride of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The array stride, in bytes (1 if \p type is not an array).
	*/
	SDAST_API uint32_t getArrayStride( Type const & type
		, MemoryLayout layout );
	/**
	*\brief
	*	Computes the array stride of a type in a memory layout.
	*\param[in] type
	*	The type.
	*\param[in] layout
	*	The memory layout.
	*\return
	*	The array stride, in bytes (1 if \p type is not an array).
	*/
	SDAST_API uint32_t getArrayStride( TypePtr type
		, MemoryLayout layout );
	/**
	*\brief
	*	Tells if a struct type ends with a runtime sized array member.
	*\param[in] type
	*	The type.
	*\return
	*	\p true if \p type is a struct whose last member is an array of UnknownArraySize.
	*/
	SDAST_API bool hasRuntimeArray( TypePtr type );
	/**
	*\brief
	*	Retrieves the explicit layout equivalent of a type (see TypesCache::getExplicitLayoutType).
	*\param[in] typesCache
	*	The types cache.
	*\param[in] type
	*	The type.
	*\return
	*	The explicit layout type.
	*/
	SDAST_API TypePtr getExplicitLayoutType( TypesCache & typesCache, TypePtr type );
	/**
	*\brief
	*	Retrieves a basic type from the cache (see TypesCache::getBasicType).
	*\param[in] typesCache
	*	The types cache.
	*\param[in] kind
	*	The type kind.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The basic type.
	*/
	SDAST_API TypePtr getBasicType( TypesCache & typesCache, Kind kind, bool explicitLayout );
	/**
	*\brief
	*	Retrieves a struct type from the cache (see TypesCache::getStruct).
	*\param[in] typesCache
	*	The types cache.
	*\param[in] layout
	*	The memory layout.
	*\param[in] name
	*	The struct name.
	*\param[in] explicitLayout
	*	The explicit layout status.
	*\return
	*	The struct type.
	*/
	SDAST_API BaseStructPtr getStruct( TypesCache & typesCache, MemoryLayout layout, std::string const & name, bool explicitLayout );

	/**
	*\brief
	*	Helper wrapping an explicit layout base struct, used as the content of uniform and storage buffers.
	*/
	struct InterfaceBlock
	{
		/**
		*\brief
		*	Constructor, retrieves an explicit layout struct from the cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] layout
		*	The memory layout.
		*\param[in] name
		*	The struct name.
		*/
		InterfaceBlock( TypesCache & typesCache
			, MemoryLayout layout
			, std::string const & name )
			: m_type{ getType( typesCache, layout, name ) }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] dataType
		*	The wrapped struct type.
		*/
		explicit InterfaceBlock( BaseStructPtr dataType )
			: m_type{ std::move( dataType ) }
		{
		}

		/**
		*\brief
		*	Retrieves the struct name.
		*\return
		*	The name.
		*/
		std::string const & getName()const noexcept
		{
			return m_type->getName();
		}

		/**
		*\brief
		*	Registers a member of a basic type, with explicit layout.
		*\tparam Kind
		*	The member type kind (boolean types are rejected at compile time).
		*\param[in] name
		*	The member name.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\return
		*	The member type, \p true if the member was added (\p false if it already existed), and the member index.
		*/
		template< Kind Kind >
		std::tuple< TypePtr, bool, uint32_t > registerMember( std::string name
			, uint32_t arraySize = ast::type::NotArray )
		{
			static_assert( Kind != Kind::eBoolean, "Can't put a boolean type inside an interface block" );
			static_assert( Kind != Kind::eVec2B, "Can't put a boolean type inside an interface block" );
			static_assert( Kind != Kind::eVec3B, "Can't put a boolean type inside an interface block" );
			static_assert( Kind != Kind::eVec4B, "Can't put a boolean type inside an interface block" );
			return registerMember( std::move( name )
				, getBasicType( m_type->getTypesCache(), Kind, true )
				, arraySize );
		}

		/**
		*\brief
		*	Registers a member, using the explicit layout equivalent of the given type.
		*\param[in] name
		*	The member name.
		*\param[in] type
		*	The member type.
		*\param[in] arraySize
		*	The member array size (NotArray if not an array).
		*\return
		*	The member type, \p true if the member was added (\p false if it already existed), and the member index.
		*/
		std::tuple< TypePtr, bool, uint32_t > registerMember( std::string name
			, TypePtr type
			, uint32_t arraySize = ast::type::NotArray )
		{
			auto [mbr, added, index] = m_type->declMember( std::move( name )
				, getExplicitLayoutType( m_type->getTypesCache(), type )
				, arraySize );
			return { mbr.type, added, index };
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
			return m_type->findMember( name );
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
			return m_type->hasMember( name );
		}

		/**
		*\brief
		*	Retrieves a member type by name.
		*\param[in] name
		*	The member name.
		*\return
		*	The member type, throws if not found.
		*/
		TypePtr getMember( std::string_view name )const
		{
			return m_type->getMember( name ).type;
		}

		/**
		*\brief
		*	Retrieves a member type by index.
		*\param[in] index
		*	The member index.
		*\return
		*	The member type.
		*/
		TypePtr getMember( uint32_t index )const
		{
			return m_type->getMember( index ).type;
		}

		/**
		*\brief
		*	Retrieves the wrapped struct type.
		*\return
		*	The struct type.
		*/
		BaseStructPtr getType()const noexcept
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves an explicit layout struct from the cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] layout
		*	The memory layout.
		*\param[in] name
		*	The struct name.
		*\return
		*	The struct type.
		*/
		static BaseStructPtr getType( TypesCache & typesCache
			, MemoryLayout layout
			, std::string const & name )
		{
			return getStruct( typesCache, layout, name, true );
		}

	private:
		BaseStructPtr m_type{};
	};
}

#endif
