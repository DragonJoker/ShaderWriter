/*
See LICENSE file in root folder
*/
#ifndef ___SDW_MixedStructHelper_H___
#define ___SDW_MixedStructHelper_H___

#include "ShaderWriter/CompositeTypes/StructHelper.hpp"

#if SDW_EnableStructHelper

namespace sdw
{
	/**
	*\brief
	*	Describes a non array shader input/output structure field, with a location.
	*\tparam FieldTypeT
	*	The field type.
	*\tparam FieldNameT
	*	The field name.
	*\tparam LocationT
	*	The field location.
	*/
	template< typename FieldTypeT
		, StringLiteralT FieldNameT
		, uint32_t LocationT >
	struct IOStructFieldT
	{
		using TypeT = FieldTypeT;
		static constexpr std::string_view Name = FieldNameT.value; //!< The field name.
		static constexpr uint32_t Location = LocationT; //!< The field location.
		static constexpr uint32_t ArraySize = type::NotArray; //!< The field array size.

		/**
		*\brief
		*	Declares the field in the given holder.
		*\param[in,out] h
		*	The holder (structure being declared).
		*/
		template< typename HolderT >
		static void decl( HolderT & h )
		{
			h.template declMember< TypeT >( std::string( Name ), LocationT );
		}

		/**
		*\brief
		*	Retrieves the field from the given holder.
		*\param[in] h
		*	The holder.
		*\return
		*	The field member.
		*/
		template< typename HolderT >
		static auto get( HolderT & h )
		{
			return h.template getMember< TypeT >( Name );
		}
	};

	/**
	*\brief
	*	Describes an array shader input/output structure field, with a location.
	*\tparam FieldTypeT
	*	The field element type.
	*\tparam FieldNameT
	*	The field name.
	*\tparam LocationT
	*	The field location.
	*\tparam ArraySizeT
	*	The array size.
	*/
	template< typename FieldTypeT
		, StringLiteralT FieldNameT
		, uint32_t LocationT
		, uint32_t ArraySizeT >
	struct IOStructFieldArrayT
	{
		using TypeT = FieldTypeT;
		static constexpr std::string_view Name = FieldNameT.value; //!< The field name.
		static constexpr uint32_t Location = LocationT; //!< The field location.
		static constexpr uint32_t ArraySize = ArraySizeT; //!< The field array size.

		/**
		*\brief
		*	Declares the field in the given holder.
		*\param[in,out] h
		*	The holder (structure being declared).
		*/
		template< typename HolderT >
		static void decl( HolderT & h )
		{
			h.template declMember< TypeT >( std::string( Name ), LocationT, ArraySize );
		}

		/**
		*\brief
		*	Retrieves the field from the given holder.
		*\param[in] h
		*	The holder.
		*\return
		*	The field array member.
		*/
		template< typename HolderT >
		static auto get( HolderT & h )
		{
			return h.template getMemberArray< TypeT >( Name );
		}
	};

	/**
	*\brief
	*	Helper to declare a structured type from a compile time list of fields,
	*	which can mix located (IO) fields and regular fields.
	*\remarks
	*	The constructor declares each field in order, then calls end().
	*\tparam StructT
	*	The base class providing the declMember/getMember/end functions.
	*\tparam LayoutT
	*	The memory layout.
	*\tparam FieldsT
	*	The structure fields.
	*/
	template< typename StructT
		, ast::type::MemoryLayout LayoutT
		, typename... FieldsT >
	class MixedStructHelperT
		: public StructT
	{
		static_assert( sizeof...( FieldsT ) > 0
			, "A structure must have at least one field" );

		struct EndType {};

		using StructT::declMember;
		using StructT::declStructMember;
		using StructT::end;
		using StructT::getMember;
		using StructT::getMemberArray;

	public:
		/**
		*\brief
		*	Retrieves a field description from its name (compile time error if the field doesn't exist).
		*\tparam FieldNameT
		*	The field name.
		*\return
		*	A default constructed instance of the matching field description.
		*/
		template< StringLiteralT FieldNameT >
		constexpr static auto getFieldByName()
		{
			return doGetFieldByName< FieldNameT, FieldsT..., EndType >();
		}

		/**
		*\brief
		*	The field description type matching the given name.
		*/
		template< StringLiteralT FieldNameT >
		using Field = decltype( getFieldByName< FieldNameT >() );

		/**
		*\brief
		*	Retrieves a member from its field name.
		*\tparam FieldNameT
		*	The field name.
		*\return
		*	The member (or member array).
		*/
		template< StringLiteralT FieldNameT >
		auto getMember()const
		{
			return Field< FieldNameT >::template get< StructT >( *this );
		}

	protected:
		/**
		*\brief
		*	Constructor, declares all the fields then ends the structure declaration.
		*\param[in] params
		*	The parameters forwarded to StructT's constructor.
		*/
		template< typename ... ParamsT >
		explicit MixedStructHelperT( ParamsT && ... params )
			: StructT{ std::forward< ParamsT >( params )... }
		{
			( FieldsT::template decl< StructT >( *this ), ... );
			end();
		}

	private:
		template< StringLiteralT FieldNameT, typename FieldU, typename... FieldsU >
		constexpr static auto doGetFieldByName()
		{
			static_assert( ! std::is_same_v<FieldU, EndType>, "That field does not exist in this structure" );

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

	/**
	*\name
	*	Non array IO field description aliases, for each supported type.
	*/
	/**@{*/
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOBooleanField = IOStructFieldT< Boolean, FieldNameT, LocationT >;	//!< IO struct field of type Boolean.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOHalfField = IOStructFieldT< Half, FieldNameT, LocationT >;	//!< IO struct field of type Half.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOFloatField = IOStructFieldT< Float, FieldNameT, LocationT >;	//!< IO struct field of type Float.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODoubleField = IOStructFieldT< Double, FieldNameT, LocationT >;	//!< IO struct field of type Double.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOInt8Field = IOStructFieldT< Int8, FieldNameT, LocationT >;	//!< IO struct field of type Int8.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOInt16Field = IOStructFieldT< Int16, FieldNameT, LocationT >;	//!< IO struct field of type Int16.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOInt32Field = IOStructFieldT< Int32, FieldNameT, LocationT >;	//!< IO struct field of type Int32.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOInt64Field = IOStructFieldT< Int64, FieldNameT, LocationT >;	//!< IO struct field of type Int64.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUInt8Field = IOStructFieldT< UInt8, FieldNameT, LocationT >;	//!< IO struct field of type UInt8.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUInt16Field = IOStructFieldT< UInt16, FieldNameT, LocationT >;	//!< IO struct field of type UInt16.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUInt32Field = IOStructFieldT< UInt32, FieldNameT, LocationT >;	//!< IO struct field of type UInt32.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUInt64Field = IOStructFieldT< UInt64, FieldNameT, LocationT >;	//!< IO struct field of type UInt64.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOVec2Field = IOStructFieldT< Vec2, FieldNameT, LocationT >;	//!< IO struct field of type Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOVec3Field = IOStructFieldT< Vec3, FieldNameT, LocationT >;	//!< IO struct field of type Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOVec4Field = IOStructFieldT< Vec4, FieldNameT, LocationT >;	//!< IO struct field of type Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODVec2Field = IOStructFieldT< DVec2, FieldNameT, LocationT >;	//!< IO struct field of type DVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODVec3Field = IOStructFieldT< DVec3, FieldNameT, LocationT >;	//!< IO struct field of type DVec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODVec4Field = IOStructFieldT< DVec4, FieldNameT, LocationT >;	//!< IO struct field of type DVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOHVec2Field = IOStructFieldT< HVec2, FieldNameT, LocationT >;	//!< IO struct field of type HVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOHVec4Field = IOStructFieldT< HVec4, FieldNameT, LocationT >;	//!< IO struct field of type HVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI8Vec2Field = IOStructFieldT< I8Vec2, FieldNameT, LocationT >;	//!< IO struct field of type I8Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI8Vec3Field = IOStructFieldT< I8Vec3, FieldNameT, LocationT >;	//!< IO struct field of type I8Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI8Vec4Field = IOStructFieldT< I8Vec4, FieldNameT, LocationT >;	//!< IO struct field of type I8Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI16Vec2Field = IOStructFieldT< I16Vec2, FieldNameT, LocationT >;	//!< IO struct field of type I16Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI16Vec3Field = IOStructFieldT< I16Vec3, FieldNameT, LocationT >;	//!< IO struct field of type I16Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI16Vec4Field = IOStructFieldT< I16Vec4, FieldNameT, LocationT >;	//!< IO struct field of type I16Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI32Vec2Field = IOStructFieldT< I32Vec2, FieldNameT, LocationT >;	//!< IO struct field of type I32Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI32Vec3Field = IOStructFieldT< I32Vec3, FieldNameT, LocationT >;	//!< IO struct field of type I32Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI32Vec4Field = IOStructFieldT< I32Vec4, FieldNameT, LocationT >;	//!< IO struct field of type I32Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI64Vec2Field = IOStructFieldT< I64Vec2, FieldNameT, LocationT >;	//!< IO struct field of type I64Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI64Vec3Field = IOStructFieldT< I64Vec3, FieldNameT, LocationT >;	//!< IO struct field of type I64Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOI64Vec4Field = IOStructFieldT< I64Vec4, FieldNameT, LocationT >;	//!< IO struct field of type I64Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU8Vec2Field = IOStructFieldT< U8Vec2, FieldNameT, LocationT >;	//!< IO struct field of type U8Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU8Vec3Field = IOStructFieldT< U8Vec3, FieldNameT, LocationT >;	//!< IO struct field of type U8Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU8Vec4Field = IOStructFieldT< U8Vec4, FieldNameT, LocationT >;	//!< IO struct field of type U8Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU16Vec2Field = IOStructFieldT< U16Vec2, FieldNameT, LocationT >;	//!< IO struct field of type U16Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU16Vec3Field = IOStructFieldT< U16Vec3, FieldNameT, LocationT >;	//!< IO struct field of type U16Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU16Vec4Field = IOStructFieldT< U16Vec4, FieldNameT, LocationT >;	//!< IO struct field of type U16Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU32Vec2Field = IOStructFieldT< U32Vec2, FieldNameT, LocationT >;	//!< IO struct field of type U32Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU32Vec3Field = IOStructFieldT< U32Vec3, FieldNameT, LocationT >;	//!< IO struct field of type U32Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU32Vec4Field = IOStructFieldT< U32Vec4, FieldNameT, LocationT >;	//!< IO struct field of type U32Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU64Vec2Field = IOStructFieldT< U64Vec2, FieldNameT, LocationT >;	//!< IO struct field of type U64Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU64Vec3Field = IOStructFieldT< U64Vec3, FieldNameT, LocationT >;	//!< IO struct field of type U64Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOU64Vec4Field = IOStructFieldT< U64Vec4, FieldNameT, LocationT >;	//!< IO struct field of type U64Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOBVec2Field = IOStructFieldT< BVec2, FieldNameT, LocationT >;	//!< IO struct field of type BVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOBVec3Field = IOStructFieldT< BVec3, FieldNameT, LocationT >;	//!< IO struct field of type BVec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOBVec4Field = IOStructFieldT< BVec4, FieldNameT, LocationT >;	//!< IO struct field of type BVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat2Field = IOStructFieldT< Mat2, FieldNameT, LocationT >;	//!< IO struct field of type Mat2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat2x2Field = IOStructFieldT< Mat2x2, FieldNameT, LocationT >;	//!< IO struct field of type Mat2x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat2x3Field = IOStructFieldT< Mat2x3, FieldNameT, LocationT >;	//!< IO struct field of type Mat2x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat2x4Field = IOStructFieldT< Mat2x4, FieldNameT, LocationT >;	//!< IO struct field of type Mat2x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat3Field = IOStructFieldT< Mat3, FieldNameT, LocationT >;	//!< IO struct field of type Mat3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat3x3Field = IOStructFieldT< Mat3x3, FieldNameT, LocationT >;	//!< IO struct field of type Mat3x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat3x2Field = IOStructFieldT< Mat3x2, FieldNameT, LocationT >;	//!< IO struct field of type Mat3x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat3x4Field = IOStructFieldT< Mat3x4, FieldNameT, LocationT >;	//!< IO struct field of type Mat3x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat4Field = IOStructFieldT< Mat4, FieldNameT, LocationT >;	//!< IO struct field of type Mat4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat4x4Field = IOStructFieldT< Mat4x4, FieldNameT, LocationT >;	//!< IO struct field of type Mat4x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat4x2Field = IOStructFieldT< Mat4x2, FieldNameT, LocationT >;	//!< IO struct field of type Mat4x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOMat4x3Field = IOStructFieldT< Mat4x3, FieldNameT, LocationT >;	//!< IO struct field of type Mat4x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat2Field = IOStructFieldT< DMat2, FieldNameT, LocationT >;	//!< IO struct field of type DMat2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat2x2Field = IOStructFieldT< DMat2x2, FieldNameT, LocationT >;	//!< IO struct field of type DMat2x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat2x3Field = IOStructFieldT< DMat2x3, FieldNameT, LocationT >;	//!< IO struct field of type DMat2x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat2x4Field = IOStructFieldT< DMat2x4, FieldNameT, LocationT >;	//!< IO struct field of type DMat2x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat3Field = IOStructFieldT< DMat3, FieldNameT, LocationT >;	//!< IO struct field of type DMat3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat3x2Field = IOStructFieldT< DMat3x2, FieldNameT, LocationT >;	//!< IO struct field of type DMat3x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat3x3Field = IOStructFieldT< DMat3x3, FieldNameT, LocationT >;	//!< IO struct field of type DMat3x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat3x4Field = IOStructFieldT< DMat3x4, FieldNameT, LocationT >;	//!< IO struct field of type DMat3x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat4Field = IOStructFieldT< DMat4, FieldNameT, LocationT >;	//!< IO struct field of type DMat4.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat4x2Field = IOStructFieldT< DMat4x2, FieldNameT, LocationT >;	//!< IO struct field of type DMat4x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat4x3Field = IOStructFieldT< DMat4x3, FieldNameT, LocationT >;	//!< IO struct field of type DMat4x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IODMat4x4Field = IOStructFieldT< DMat4x4, FieldNameT, LocationT >;	//!< IO struct field of type DMat4x4.

	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOIntField = IOInt32Field< FieldNameT, LocationT >;	//!< Alias to IOInt32Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUIntField = IOUInt32Field< FieldNameT, LocationT >;	//!< Alias to IOUInt32Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOIVec2Field = IOI32Vec2Field< FieldNameT, LocationT >;	//!< Alias to IOI32Vec2Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOIVec3Field = IOI32Vec3Field< FieldNameT, LocationT >;	//!< Alias to IOI32Vec3Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOIVec4Field = IOI32Vec4Field< FieldNameT, LocationT >;	//!< Alias to IOI32Vec4Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUVec2Field = IOU32Vec2Field< FieldNameT, LocationT >;	//!< Alias to IOU32Vec2Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUVec3Field = IOU32Vec3Field< FieldNameT, LocationT >;	//!< Alias to IOU32Vec3Field.
	template< StringLiteralT FieldNameT, uint32_t LocationT > using IOUVec4Field = IOU32Vec4Field< FieldNameT, LocationT >;	//!< Alias to IOU32Vec4Field.
	/**@}*/

	/**
	*\name
	*	Array IO field description aliases, for each supported type.
	*/
	/**@{*/
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOBooleanArrayField = IOStructFieldArrayT< Boolean, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Boolean.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOHalfArrayField = IOStructFieldArrayT< Half, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Half.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOFloatArrayField = IOStructFieldArrayT< Float, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Float.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODoubleArrayField = IOStructFieldArrayT< Double, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Double.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOInt8ArrayField = IOStructFieldArrayT< Int8, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Int8.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOInt16ArrayField = IOStructFieldArrayT< Int16, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Int16.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOInt32ArrayField = IOStructFieldArrayT< Int32, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Int32.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOInt64ArrayField = IOStructFieldArrayT< Int64, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Int64.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUInt8ArrayField = IOStructFieldArrayT< UInt8, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type UInt8.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUInt32ArrayField = IOStructFieldArrayT< UInt32, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type UInt32.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUInt64ArrayField = IOStructFieldArrayT< UInt64, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type UInt64.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOVec2ArrayField = IOStructFieldArrayT< Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOVec3ArrayField = IOStructFieldArrayT< Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOVec4ArrayField = IOStructFieldArrayT< Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODVec2ArrayField = IOStructFieldArrayT< DVec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODVec3ArrayField = IOStructFieldArrayT< DVec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DVec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODVec4ArrayField = IOStructFieldArrayT< DVec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOHVec2ArrayField = IOStructFieldArrayT< HVec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type HVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOHVec4ArrayField = IOStructFieldArrayT< HVec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type HVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI8Vec2ArrayField = IOStructFieldArrayT< I8Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I8Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI8Vec3ArrayField = IOStructFieldArrayT< I8Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I8Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI8Vec4ArrayField = IOStructFieldArrayT< I8Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I8Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI16Vec2ArrayField = IOStructFieldArrayT< I16Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I16Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI16Vec3ArrayField = IOStructFieldArrayT< I16Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I16Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI16Vec4ArrayField = IOStructFieldArrayT< I16Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I16Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI32Vec2ArrayField = IOStructFieldArrayT< I32Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I32Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI32Vec3ArrayField = IOStructFieldArrayT< I32Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I32Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI32Vec4ArrayField = IOStructFieldArrayT< I32Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I32Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI64Vec2ArrayField = IOStructFieldArrayT< I64Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I64Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI64Vec3ArrayField = IOStructFieldArrayT< I64Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I64Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOI64Vec4ArrayField = IOStructFieldArrayT< I64Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type I64Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU8Vec2ArrayField = IOStructFieldArrayT< U8Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U8Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU8Vec3ArrayField = IOStructFieldArrayT< U8Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U8Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU8Vec4ArrayField = IOStructFieldArrayT< U8Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U8Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU16Vec2ArrayField = IOStructFieldArrayT< U16Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U16Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU16Vec3ArrayField = IOStructFieldArrayT< U16Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U16Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU16Vec4ArrayField = IOStructFieldArrayT< U16Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U16Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU32Vec2ArrayField = IOStructFieldArrayT< U32Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U32Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU32Vec3ArrayField = IOStructFieldArrayT< U32Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U32Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU32Vec4ArrayField = IOStructFieldArrayT< U32Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U32Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU64Vec2ArrayField = IOStructFieldArrayT< U64Vec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U64Vec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU64Vec3ArrayField = IOStructFieldArrayT< U64Vec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U64Vec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOU64Vec4ArrayField = IOStructFieldArrayT< U64Vec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type U64Vec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOBVec2ArrayField = IOStructFieldArrayT< BVec2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type BVec2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOBVec3ArrayField = IOStructFieldArrayT< BVec3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type BVec3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOBVec4ArrayField = IOStructFieldArrayT< BVec4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type BVec4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat2ArrayField = IOStructFieldArrayT< Mat2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat2x2ArrayField = IOStructFieldArrayT< Mat2x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat2x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat2x3ArrayField = IOStructFieldArrayT< Mat2x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat2x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat2x4ArrayField = IOStructFieldArrayT< Mat2x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat2x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat3ArrayField = IOStructFieldArrayT< Mat3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat3x3ArrayField = IOStructFieldArrayT< Mat3x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat3x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat3x2ArrayField = IOStructFieldArrayT< Mat3x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat3x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat3x4ArrayField = IOStructFieldArrayT< Mat3x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat3x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat4ArrayField = IOStructFieldArrayT< Mat4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat4x4ArrayField = IOStructFieldArrayT< Mat4x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat4x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat4x2ArrayField = IOStructFieldArrayT< Mat4x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat4x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOMat4x3ArrayField = IOStructFieldArrayT< Mat4x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type Mat4x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat2ArrayField = IOStructFieldArrayT< DMat2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat2x2ArrayField = IOStructFieldArrayT< DMat2x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat2x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat2x3ArrayField = IOStructFieldArrayT< DMat2x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat2x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat2x4ArrayField = IOStructFieldArrayT< DMat2x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat2x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat3ArrayField = IOStructFieldArrayT< DMat3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat3x2ArrayField = IOStructFieldArrayT< DMat3x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat3x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat3x3ArrayField = IOStructFieldArrayT< DMat3x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat3x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat3x4ArrayField = IOStructFieldArrayT< DMat3x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat3x4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat4ArrayField = IOStructFieldArrayT< DMat4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat4.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat4x2ArrayField = IOStructFieldArrayT< DMat4x2, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat4x2.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat4x3ArrayField = IOStructFieldArrayT< DMat4x3, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat4x3.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IODMat4x4ArrayField = IOStructFieldArrayT< DMat4x4, FieldNameT, LocationT, ArraySizeT >;	//!< IO struct array field of type DMat4x4.

	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOIntArrayField = IOInt32ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOInt32ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUIntArrayField = IOUInt32ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOUInt32ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOIVec2ArrayField = IOI32Vec2ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOI32Vec2ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOIVec3ArrayField = IOI32Vec3ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOI32Vec3ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOIVec4ArrayField = IOI32Vec4ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOI32Vec4ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUVec2ArrayField = IOU32Vec2ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOU32Vec2ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUVec3ArrayField = IOU32Vec3ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOU32Vec3ArrayField.
	template< StringLiteralT FieldNameT, uint32_t LocationT, uint32_t ArraySizeT > using IOUVec4ArrayField = IOU32Vec4ArrayField< FieldNameT, LocationT, ArraySizeT >;	//!< Alias to IOU32Vec4ArrayField.
	/**@}*/
}

#endif

#endif
