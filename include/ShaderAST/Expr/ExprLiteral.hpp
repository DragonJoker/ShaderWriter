/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprLiteral_H___
#define ___AST_ExprLiteral_H___
#pragma once

#include "Expr.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	The literal value types.
	*/
	enum class LiteralType
	{
		eBool,
		eInt8,
		eInt16,
		eInt32,
		eInt64,
		eUInt8,
		eUInt16,
		eUInt32,
		eUInt64,
		eFloat,
		eDouble,
	};

	/**
	*\brief
	*	Gives, for a literal type, the matching type::Kind (\p typeKind) and C++ value type (\p type).
	*\tparam T
	*	The literal type.
	*/
	template< LiteralType T >
	struct LiteralValueTraits;

	/**
	*\name
	*	LiteralValueTraits specialisations, one per LiteralType value.
	*/
	/**@{*/
	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eBool: type::Kind::eBoolean and bool.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eBool >
	{
		static type::Kind constexpr typeKind{ type::Kind::eBoolean };	//!< The type kind matching the literal type.
		using type = bool;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eInt8: type::Kind::eInt8 and int8_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eInt8 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eInt8 };	//!< The type kind matching the literal type.
		using type = int8_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eInt16: type::Kind::eInt16 and int16_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eInt16 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eInt16 };	//!< The type kind matching the literal type.
		using type = int16_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eInt32: type::Kind::eInt32 and int32_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eInt32 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eInt32 };	//!< The type kind matching the literal type.
		using type = int32_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eInt64: type::Kind::eInt64 and int64_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eInt64 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eInt64 };	//!< The type kind matching the literal type.
		using type = int64_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eUInt8: type::Kind::eUInt8 and uint8_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eUInt8 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eUInt8 };	//!< The type kind matching the literal type.
		using type = uint8_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eUInt16: type::Kind::eUInt16 and uint16_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eUInt16 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eUInt16 };	//!< The type kind matching the literal type.
		using type = uint16_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eUInt32: type::Kind::eUInt32 and uint32_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eUInt32 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eUInt32 };	//!< The type kind matching the literal type.
		using type = uint32_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eUInt64: type::Kind::eUInt64 and uint64_t.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eUInt64 >
	{
		static type::Kind constexpr typeKind{ type::Kind::eUInt64 };	//!< The type kind matching the literal type.
		using type = uint64_t;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eFloat: type::Kind::eFloat and float.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eFloat >
	{
		static type::Kind constexpr typeKind{ type::Kind::eFloat };	//!< The type kind matching the literal type.
		using type = float;	//!< The C++ value type matching the literal type.
	};

	/**
	*\brief
	*	LiteralValueTraits specialisation for LiteralType::eDouble: type::Kind::eDouble and double.
	*/
	template<>
	struct LiteralValueTraits< LiteralType::eDouble >
	{
		static type::Kind constexpr typeKind{ type::Kind::eDouble };	//!< The type kind matching the literal type.
		using type = double;	//!< The C++ value type matching the literal type.
	};
	/**@}*/

	/**
	*\brief
	*	The C++ value type for a literal type.
	*\tparam T
	*	The literal type.
	*/
	template< LiteralType T >
	using LiteralValueType = typename LiteralValueTraits< T >::type;
	/**
	*\brief
	*	The type::Kind for a literal type.
	*\tparam T
	*	The literal type.
	*/
	template< LiteralType T >
	inline type::Kind constexpr literalValueKind = LiteralValueTraits< T >::typeKind;

	/**
	*\name
	*	C++ value types for each literal type.
	*/
	/**@{*/
	using LitBool = LiteralValueType< LiteralType::eBool >;	//!< C++ value type of LiteralType::eBool literals (bool).
	using LitInt8 = LiteralValueType< LiteralType::eInt8 >;	//!< C++ value type of LiteralType::eInt8 literals (int8_t).
	using LitInt16 = LiteralValueType< LiteralType::eInt16 >;	//!< C++ value type of LiteralType::eInt16 literals (int16_t).
	using LitInt32 = LiteralValueType< LiteralType::eInt32 >;	//!< C++ value type of LiteralType::eInt32 literals (int32_t).
	using LitInt64 = LiteralValueType< LiteralType::eInt64 >;	//!< C++ value type of LiteralType::eInt64 literals (int64_t).
	using LitUInt8 = LiteralValueType< LiteralType::eUInt8 >;	//!< C++ value type of LiteralType::eUInt8 literals (uint8_t).
	using LitUInt16 = LiteralValueType< LiteralType::eUInt16 >;	//!< C++ value type of LiteralType::eUInt16 literals (uint16_t).
	using LitUInt32 = LiteralValueType< LiteralType::eUInt32 >;	//!< C++ value type of LiteralType::eUInt32 literals (uint32_t).
	using LitUInt64 = LiteralValueType< LiteralType::eUInt64 >;	//!< C++ value type of LiteralType::eUInt64 literals (uint64_t).
	using LitFloat32 = LiteralValueType< LiteralType::eFloat >;	//!< C++ value type of LiteralType::eFloat literals (float).
	using LitFloat64 = LiteralValueType< LiteralType::eDouble >;	//!< C++ value type of LiteralType::eDouble literals (double).
	/**@}*/

	/**
	*\brief
	*	Literal (constant value) expression.
	*/
	class Literal
		: public Expr
	{
	public:
		/**
		*\brief
		*	The literal value storage.
		*/
		union Value
		{
			LitBool boolv;//!< Boolean value.
			LitInt8 int8v;//!< 8 bits signed integer value.
			LitInt16 int16v;//!< 16 bits signed integer value.
			LitInt32 int32v;//!< 32 bits signed integer value.
			LitInt64 int64v;//!< 64 bits signed integer value.
			LitUInt8 uint8v;//!< 8 bits unsigned integer value.
			LitUInt16 uint16v;//!< 16 bits unsigned integer value.
			LitUInt32 uint32v;//!< 32 bits unsigned integer value.
			LitUInt64 uint64v;//!< 64 bits unsigned integer value.
			LitFloat32 floatv;//!< 32 bits floating point value.
			LitFloat64 doublev;//!< 64 bits floating point value.
		};

	private:
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, bool value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, int8_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, int16_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, int32_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, int64_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, uint8_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, uint16_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, uint32_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, uint64_t value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, float value );
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, type::TypePtr type, double value );

	public:
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, bool value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, int8_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, int16_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, int32_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, int64_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, uint8_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, uint16_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, uint32_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, uint64_t value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, float value );
		/**
		*\brief
		*	Constructor; the type is deduced from the value type.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] typesCache
		*	The types cache.
		*\param[in] value
		*	The literal value.
		*/
		SDAST_API Literal( ExprCache & exprCache, type::TypesCache & typesCache, double value );

		/**
		*\brief
		*	Copy constructor, into the given expressions cache.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] rhs
		*	The copied literal.
		*/
		SDAST_API Literal( ExprCache & exprCache, Literal const & rhs );

		/**
		*\brief
		*	Calls the visitor's visitLiteralExpr function on this expression.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Creates a new literal, converting this literal value to another literal type.
		*\param[in] type
		*	The target literal type.
		*\return
		*	The converted literal.
		*/
		SDAST_API LiteralPtr castTo( LiteralType type )const;

		/**
		*\brief
		*	Retrieves the literal type.
		*\return
		*	The literal type.
		*/
		inline LiteralType getLiteralType()const
		{
			return m_valueType;
		}

		/**
		*\brief
		*	Retrieves the literal value (asserts that the literal type is \p T).
		*\tparam T
		*	The literal type.
		*\return
		*	The value.
		*/
		template< LiteralType T >
		LiteralValueType< T > getValue()const;

	private:
		LiteralType m_valueType;
		Value m_value;
	};

	/**
	*\brief
	*	Converts a value to the C++ value type of a literal type.
	*\tparam TargetT
	*	The target literal type.
	*\tparam SourceT
	*	The source value type.
	*\param[in] v
	*	The value.
	*\return
	*	The converted value.
	*/
	template< expr::LiteralType TargetT, typename SourceT >
	expr::LiteralValueType< TargetT > convert( SourceT const & v );
	/**
	*\brief
	*	Applies a binary operator on two literals.
	*\tparam OperatorT
	*	The operator.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	template< template< typename TypeT > typename OperatorT >
	expr::LiteralPtr replaceLiterals( type::TypesCache & typesCache
		, expr::Literal const & lhs
		, expr::Literal const & rhs );
	/**
	*\brief
	*	Retrieves the value of a literal expression (throws if \p expr is not a literal).
	*\tparam T
	*	The literal type.
	*\param[in] expr
	*	The expression.
	*\return
	*	The value.
	*/
	template< LiteralType T >
	LiteralValueType< T > getLiteralValue( Expr const & expr );

	/**
	*\brief
	*	Computes the bitwise NOT of a literal.
	*\param[in] operand
	*	The operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator~( Literal const & operand );
	/**
	*\brief
	*	Computes the bitwise OR of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator|( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the bitwise AND of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator&( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the bitwise XOR of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator^( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the logical NOT of a literal.
	*\param[in] operand
	*	The operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator!( Literal const & operand );
	/**
	*\brief
	*	Computes the logical OR of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator||( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the logical AND of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator&&( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the negation of a literal.
	*\param[in] operand
	*	The operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator-( Literal const & operand );
	/**
	*\brief
	*	Computes the addition of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator+( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the subtraction of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator-( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the multiplication of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator*( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the division of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator/( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the modulo of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator%( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the left shift of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator<<( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the right shift of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator>>( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the equality comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator==( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the inequality comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator!=( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the less than comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator<( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the less or equal comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator<=( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the greater than comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator>( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the greater or equal comparison of two literals.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr operator>=( Literal const & lhs, Literal const & rhs );
	/**
	*\brief
	*	Computes the value of a literal incremented by one.
	*\param[in] op
	*	The operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr preInc( Literal const & op );
	/**
	*\brief
	*	Computes the value of a literal decremented by one.
	*\param[in] op
	*	The operand.
	*\return
	*	The resulting literal.
	*/
	SDAST_API LiteralPtr preDec( Literal const & op );

	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, bool value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, int8_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, int16_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, int32_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, int64_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, uint8_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, uint16_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, uint32_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, uint64_t value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, float value );
	/**
	*\brief
	*	Creates a literal expression, through the expressions cache.
	*\param[in] exprCache
	*	The expressions cache.
	*\param[in] typesCache
	*	The types cache.
	*\param[in] value
	*	The literal value.
	*\return
	*	The literal expression.
	*/
	SDAST_API LiteralPtr makeLiteral( ExprCache & exprCache, type::TypesCache & typesCache, double value );
}

#include "ExprLiteral.inl"

#endif
