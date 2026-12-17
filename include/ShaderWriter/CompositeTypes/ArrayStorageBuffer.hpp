/*
See LICENSE file in root folder
*/
#ifndef ___SDW_ArrayStorageBuffer_H___
#define ___SDW_ArrayStorageBuffer_H___

#include "ShaderWriter/BaseTypes/UInt.hpp"
#include "ShaderWriter/Helpers.hpp"

#include <ShaderAST/BoInfo.hpp>
#include <ShaderAST/Stmt/StmtShaderBufferDecl.hpp>

namespace sdw
{
	/**
	*\brief
	*	Wraps a storage buffer whose only member is an unsized array of InstanceT ("data").
	*\tparam InstanceT
	*	The array element type.
	*/
	template< typename InstanceT >
	struct ArrayStorageBufferT
		: public Value
	{
	public:
		SDW_DeclValue( , ArrayStorageBufferT );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The buffer expression (must reference a storage buffer variable).
		*\param[in] enabled
		*	Tells if the buffer is enabled.
		*/
		ArrayStorageBufferT( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\name
		*	Array element access.
		*/
		/**@{*/
		/**
		*\brief
		*	Accesses an element of the buffer's data array, using a constant index.
		*\param[in] index
		*	The element index.
		*\return
		*	The element at the given index.
		*/
		ReturnWrapperT< InstanceT > operator[]( uint32_t index )const;
		/**
		*\brief
		*	Accesses an element of the buffer's data array, using a shader index.
		*\param[in] index
		*	The element index.
		*\return
		*	The element at the given index.
		*/
		ReturnWrapperT< InstanceT > operator[]( UInt32 const & index )const;
		/**@}*/

		/**
		*\brief
		*	Creates (or retrieves) the storage buffer type, named \p name + "Type",
		*	with an unsized "data" array member of InstanceT.
		*\param[in] cache
		*	The types cache.
		*\param[in] name
		*	The buffer name.
		*\param[in] layout
		*	The buffer memory layout.
		*\param[in] params
		*	The parameters forwarded to InstanceT::makeType.
		*\return
		*	The storage buffer type.
		*/
		template< typename ... ParamsT >
		static type::StorageBufferPtr makeType( type::TypesCache & cache
			, std::string const & name
			, type::MemoryLayout layout
			, ParamsT && ... params );

	private:
		expr::ExprPtr makeMbrSelect( std::string_view name )const;

	private:
		ShaderBuilder & m_builder;
		type::StorageBuffer * m_buffer;
		type::TypePtr m_dataType;
		var::VariablePtr m_var;
	};

	/**
	*\brief
	*	Creates an expression from an array storage buffer.
	*\param[in] value
	*	The buffer.
	*\return
	*	A copy of the buffer's expression.
	*/
	template< typename InstanceT >
	expr::ExprPtr makeExpr( ArrayStorageBufferT< InstanceT > const & value );

	/**
	*\brief
	*	Array of array storage buffers.
	*/
	template< typename InstanceT >
	struct Array< ArrayStorageBufferT< InstanceT > >
		: public Value
	{
		using ValueT = ArrayStorageBufferT< InstanceT >;//!< The element type.
		SDW_DeclValue( , Array );

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The array expression.
		*\param[in] enabled
		*	Tells if the array is enabled.
		*/
		Array( ShaderWriter & writer
			, expr::ExprPtr expr
			, bool enabled );

		/**
		*\name
		*	Array access.
		*/
		/**@{*/
		/**
		*\brief
		*	Accesses a buffer of the array, using a shader integer value.
		*\param[in] offset
		*	The buffer index.
		*\return
		*	The buffer at the given index.
		*/
		template< ast::type::Kind KindT >
		ValueT operator[]( IntegerValue< KindT > const & offset )const;
		/**
		*\brief
		*	Accesses a buffer of the array, using a signed constant index.
		*\param[in] offset
		*	The buffer index.
		*\return
		*	The buffer at the given index.
		*/
		ValueT operator[]( int32_t offset )const;
		/**
		*\brief
		*	Accesses a buffer of the array, using an unsigned constant index.
		*\param[in] offset
		*	The buffer index.
		*\return
		*	The buffer at the given index.
		*/
		ValueT operator[]( uint32_t offset )const;
		/**@}*/
	};
}

#include "ArrayStorageBuffer.inl"

#endif
