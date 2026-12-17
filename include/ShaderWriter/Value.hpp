/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Value_H___
#define ___SDW_Value_H___

#include "ShaderWriter/BaseTypes/ReturnWrapper.hpp"
#include "ShaderWriter/BaseTypes/Defaulted.hpp"

#include <ShaderAST/Expr/ExprLiteral.hpp>

namespace sdw
{
	/**
	*\brief
	*	Base class for every shader value handled by ShaderWriter.
	*	Holds the AST expression representing the value, the writer it belongs to, and an "enabled" flag.
	*	When disabled, statements involving the value are not written.
	*/
	struct Value
	{
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer the value belongs to.
		*\param[in] expr
		*	The expression representing the value.
		*\param[in] enabled
		*	Tells whether the value is enabled (written to the shader).
		*/
		SDW_API Value( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\brief
		*	Destructor.
		*/
		SDW_API virtual ~Value();
		/**
		*\brief
		*	Move constructor.
		*\remarks
		*	Clones the expression of rhs, then clears rhs' expression and enabled status.
		*\param[in] rhs
		*	The moved value.
		*/
		SDW_API Value( Value && rhs )noexcept;
		/**
		*\brief
		*	Copy constructor, clones the expression of rhs.
		*\param[in] rhs
		*	The copied value.
		*/
		SDW_API Value( Value const & rhs );
		/**
		*\brief
		*	Move assignment operator.
		*\remarks
		*	If both values are enabled and this value's expression is not constant, writes an assignment statement to the shader.
		*\param[in] rhs
		*	The moved value.
		*\return
		*	A reference to this value.
		*/
		SDW_API Value & operator=( Value && rhs )noexcept;
		/**
		*\brief
		*	Copy assignment operator.
		*\remarks
		*	If both values are enabled and this value's expression is not constant, writes an assignment statement to the shader.
		*\param[in] rhs
		*	The copied value.
		*\return
		*	A reference to this value.
		*/
		SDW_API Value & operator=( Value const & rhs );

		/**
		*\brief
		*	Replaces the expression held by this value.
		*\param[in] expr
		*	The new expression.
		*/
		SDW_API void updateExpr( expr::ExprPtr expr );

		/**
		*\brief
		*	Retrieves the shader builder.
		*\return
		*	The shader builder of the writer this value belongs to.
		*/
		SDW_API ast::ShaderBuilder & getBuilder()const;
		/**
		*\brief
		*	Retrieves the value's type.
		*\return
		*	The type of the held expression.
		*/
		SDW_API virtual type::TypePtr getType()const;
		/**
		*\brief
		*	Retrieves the value's expression.
		*\return
		*	The held expression.
		*/
		SDW_API virtual expr::Expr const * getExpr()const;

		/**
		*\brief
		*	Retrieves the shader writer.
		*\return
		*	The shader writer this value belongs to.
		*/
		ShaderWriter * getWriter()const
		{
			return m_writer;
		}

		/**
		*\brief
		*	Tells whether the value is enabled.
		*\return
		*	true if the value is enabled (written to the shader).
		*/
		bool isEnabled()const
		{
			return m_enabled;
		}

		/**
		*\brief
		*	Adds a cast to OutputT's type to the given expression, when needed.
		*\remarks
		*	The cast is added if the expression's type kind differs from OutputT's, its component type differs too, and CountT is greater than its component count.
		*\tparam OutputT
		*	The target type.
		*\tparam CountT
		*	The components count expected by the constructor.
		*\param[in] op
		*	The source expression.
		*\return
		*	The resulting expression.
		*/
		template< typename OutputT, size_t CountT >
		static expr::ExprPtr ctorCast( expr::ExprPtr op )
		{
			auto result = std::move( op );

			if ( result->getType()->getKind() != typeEnumV< OutputT >
				&& ( typeEnumV< OutputT > != getComponentType( result->getType()->getKind() ) )
				&& ( CountT > getComponentCount( result->getType()->getKind() ) ) )
			{
				auto & cache = result->getTypesCache();
				result = sdw::makeCast( cache.getBasicType( typeEnumV< OutputT > )
					, std::move( result ) );
			}

			return result;
		}

		/**
		*\brief
		*	Adds a cast to OutputT's type to the given value's expression, when needed.
		*\tparam OutputT
		*	The target type.
		*\tparam CountT
		*	The components count expected by the constructor.
		*\param[in] op
		*	The source value.
		*\return
		*	The resulting value.
		*/
		template< typename OutputT, size_t CountT >
		static Value ctorCast( Value op )
		{
			return Value{ *op.m_writer
				, ctorCast< OutputT, CountT >( std::move( op.m_expr ) )
				, op.isEnabled() };
		}

	protected:
		expr::ExprPtr m_expr; //!< The expression representing the value.
		ShaderWriter * m_writer{}; //!< The shader writer the value belongs to.
		bool m_enabled; //!< Tells whether the value is enabled.
	};

	/**
	*\name
	*	Enabled status of plain C++ values and of the writer: always true.
	*/
	/**@{*/
	/**
	*\brief
	*	A plain bool value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( bool const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain int8_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( int8_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain int16_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( int16_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain int32_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( int32_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain int64_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( int64_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain uint8_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( uint8_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain uint16_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( uint16_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain uint32_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( uint32_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain uint64_t value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( uint64_t const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain float value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( float const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain double value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( double const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain long double value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( long double const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain type::Scope value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( type::Scope const & )
	{
		return true;
	}

	/**
	*\brief
	*	A plain type::MemorySemantics value is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( type::MemorySemantics const & )
	{
		return true;
	}

	/**
	*\brief
	*	The writer is always enabled.
	*\return
	*	true.
	*/
	inline bool isOptionalEnabled( ShaderWriter const & )
	{
		return true;
	}

	/**@}*/
	/**
	*\brief
	*	Tells if the given value is enabled.
	*\param[in] value
	*	The value.
	*\return
	*	value.isEnabled().
	*/
	template< typename ValueT >
	inline bool isOptionalEnabled( ValueT const & value );

	/**
	*\brief
	*	Tells if all the given values are enabled.
	*\param[in] values
	*	The values.
	*\return
	*	true if every value is enabled.
	*/
	template< typename ... ParamsT >
	inline bool areOptionalEnabled( ParamsT const & ... values );

	/**
	*\brief
	*	Retrieves the statements container of the first writer found in the given values.
	*\param[in] values
	*	The values.
	*\return
	*	The container, nullptr if no writer was found.
	*/
	template< typename ... ValuesT >
	inline stmt::Container * findContainer( ValuesT const & ... values );
	/**
	*\brief
	*	Retrieves the first writer found in the given values.
	*\remarks
	*	Plain C++ values report the current writer (see getCurrentWriter).
	*\param[in] values
	*	The values.
	*\return
	*	The writer, nullptr if none was found.
	*/
	template< typename ... ValuesT >
	inline ShaderWriter * findWriter( ValuesT && ... values );
	/**
	*\brief
	*	Retrieves the first writer found in the given values, falling back to the current writer.
	*\param[in] values
	*	The values.
	*\return
	*	The writer.
	*/
	template< typename ... ValuesT >
	inline ShaderWriter & findWriterMandat( ValuesT && ... values );
	/**
	*\brief
	*	Retrieves the expressions cache from the writer found in the given values.
	*\param[in] values
	*	The values.
	*\return
	*	The expressions cache.
	*/
	template< typename ... ValuesT >
	inline ast::expr::ExprCache & findExprCache( ValuesT const & ... values );
	/**
	*\brief
	*	Retrieves the types cache from the writer found in the given values.
	*\remarks
	*	If no writer is found, the types cache of the first value having a type is used.
	*\param[in] values
	*	The values.
	*\return
	*	The types cache.
	*/
	template< typename ... ValuesT >
	inline ast::type::TypesCache & findTypesCache( ValuesT const & ... values );

	/**
	*\brief
	*	Retrieves a dummy expression of the given type, from the writer's builder.
	*\param[in] writer
	*	The shader writer.
	*\param[in] type
	*	The expression type.
	*\return
	*	The dummy expression.
	*/
	SDW_API expr::ExprPtr getDummyExpr( ShaderWriter const & writer
		, type::TypePtr type );
	/**
	*\brief
	*	Creates a copy of the value's expression, using the value's writer.
	*\param[in] variable
	*	The value.
	*\param[in] force
	*	Forwarded to the underlying makeExpr.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( Value const & variable
		, bool force = true );
	/**
	*\brief
	*	Creates a copy of the value's expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] variable
	*	The value.
	*\param[in] force
	*	If false and the value is disabled, a dummy expression is returned instead.
	*\return
	*	The expression.
	*/
	SDW_API expr::ExprPtr makeExpr( ShaderWriter const & writer
		, Value const & variable
		, bool force = true );
	/**
	*\brief
	*	Creates a function argument list holding a copy of the value's expression.
	*\param[in] writer
	*	The shader writer.
	*\param[in] variable
	*	The value.
	*\return
	*	The arguments list.
	*/
	SDW_API expr::ExprList makeFnArg( ShaderWriter const & writer
		, Value const & variable );

	/**
	*\brief
	*	Writes an assignment operator expression.
	*\remarks
	*	If the operands' C++ types differ and their types don't match, rhs is cast to lhs' type.
	*\tparam ReturnT
	*	The resulting value type.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\param[in] creator
	*	The function creating the expression, from the type and both operands' expressions.
	*\return
	*	The wrapped result.
	*/
	template< typename ReturnT, typename LhsT, typename RhsT, typename CreatorT >
	inline ReturnWrapperT< ReturnT > writeAssignOperator( LhsT const & lhs
		, RhsT const & rhs
		, CreatorT creator );

	/**
	*\brief
	*	Writes an unary operator expression.
	*\tparam ReturnT
	*	The resulting value type.
	*\param[in] operand
	*	The operand.
	*\param[in] creator
	*	The function creating the expression from the operand's expression.
	*\return
	*	The wrapped result.
	*/
	template< typename ReturnT, typename OperandT, typename CreatorT >
	inline ReturnWrapperT< ReturnT > writeUnOperator( OperandT const & operand
		, CreatorT creator );

	/**
	*\brief
	*	Writes a binary operator expression, with ReturnT's type.
	*\tparam ReturnT
	*	The resulting value type.
	*\param[in] lhs
	*	The left hand operand.
	*\param[in] rhs
	*	The right hand operand.
	*\param[in] creator
	*	The function creating the expression, from the type and both operands' expressions.
	*\return
	*	The wrapped result.
	*/
	template< typename ReturnT, typename LhsT, typename RhsT, typename CreatorT >
	inline ReturnWrapperT< ReturnT > writeBinOperator( LhsT const & lhs
		, RhsT const & rhs
		, CreatorT creator );
}

/**
*\brief
*	Declares the defaulted copy/move constructors, assignment operators and destructor of a Value derived class.
*\param[in] expdecl
*	The export declaration prefix (e.g. SDW_API, or nothing).
*\param[in] name
*	The class name.
*/
#define SDW_DeclValueBase( expdecl, name )\
	expdecl name( name && rhs )noexcept = default;\
	expdecl name( name const & rhs ) = default;\
	expdecl name & operator=( name && rhs )noexcept = default;\
	expdecl name & operator=( name const & rhs ) = default;\
	expdecl ~name()override = default

/**
*\brief
*	Declares the constructor and assignment operators from ReturnWrapperT< name >, plus SDW_DeclValueBase.
*\remarks
*	Assignment writes an assignment statement if both values are enabled and the destination expression is not constant.
*\param[in] expdecl
*	The export declaration prefix (e.g. SDW_API, or nothing).
*\param[in] name
*	The class name.
*/
#define SDW_DeclValue( expdecl, name )\
	expdecl name( sdw::ReturnWrapperT< name > const & rhs )\
		: name{ findWriterMandat( rhs )\
			, makeExpr( findWriterMandat( rhs ), rhs )\
			, rhs.isEnabled() }\
	{\
	}\
	expdecl name & operator=( sdw::ReturnWrapperT< name > && rhs )\
	{\
		if ( rhs.isEnabled() && this->isEnabled() && this->m_expr && !this->m_expr->isConstant() )\
		{\
			sdw::ShaderWriter & writer = sdw::findWriterMandat( *this, rhs );\
			sdw::addStmt( writer\
				, sdw::makeSimple( getStmtCache( writer )\
					, sdw::makeAssign( this->getType()\
						, sdw::makeExpr( writer, *this )\
						, std::move( rhs.m_expr ) ) ) );\
		}\
		return *this;\
	}\
	expdecl name & operator=( sdw::ReturnWrapperT< name > const & rhs )\
	{\
		if ( rhs.isEnabled() && this->isEnabled() && this->m_expr && !this->m_expr->isConstant() )\
		{\
			sdw::ShaderWriter & writer = sdw::findWriterMandat( *this, rhs );\
			sdw::addStmt( writer\
				, sdw::makeSimple( getStmtCache( writer )\
					, sdw::makeAssign( this->getType()\
						, sdw::makeExpr( writer, *this )\
						, sdw::makeExpr( writer, rhs ) ) ) );\
		}\
		return *this;\
	}\
	SDW_DeclValueBase( expdecl, name )

#include "Value.inl"

#endif
