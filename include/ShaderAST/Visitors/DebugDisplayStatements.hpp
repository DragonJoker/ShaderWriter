/*
See LICENSE file in root folder
*/
#ifndef ___AST_DebugStmtVisitor_H___
#define ___AST_DebugStmtVisitor_H___
#pragma once

#include "ShaderAST/Expr/Expr.hpp"
#include "ShaderAST/Stmt/Stmt.hpp"
#include "ShaderAST/Type/Type.hpp"

/**
*\brief
*	Debug helpers, displaying statements as text.
*/
namespace ast::debug
{
	/**
	*\brief
	*	Builds a textual representation of a statement, for debug purposes.
	*\param[in] stmt
	*	The statement.
	*\return
	*	The text.
	*/
	SDAST_API std::string displayStatements( stmt::Stmt const & stmt );
	/**
	*\brief
	*	Builds a textual representation of an expression, for debug purposes.
	*\param[in] expr
	*	The expression.
	*\return
	*	The text.
	*/
	SDAST_API std::string displayExpression( expr::Expr const & expr );
	/**
	*\brief
	*	Retrieves the name of a memory layout.
	*\param[in] value
	*	The memory layout.
	*\return
	*	The name ("Std140", "Std430", "C", "Scalar" or "ShaderRecord").
	*/
	SDAST_API std::string getMemoryLayoutName( type::MemoryLayout value );
	/**
	*\brief
	*	Retrieves the debug name of a type.
	*\param[in] type
	*	The type.
	*\return
	*	The name.
	*/
	SDAST_API std::string getTypeName( type::TypePtr type );
	/**
	*\brief
	*	Retrieves the debug name of a type kind.
	*\param[in] kind
	*	The type kind.
	*\return
	*	The name.
	*/
	SDAST_API std::string getTypeName( type::Kind kind );
	/**
	*\brief
	*	Builds the debug name of an image type (dimension, format, then suffixes).
	*\param[in] format
	*	The image format.
	*\param[in] dim
	*	The image dimension.
	*\param[in] arrayed
	*	Tells if the image is arrayed (adds "Array").
	*\param[in] ms
	*	Tells if the image is multisampled (adds "MS").
	*\return
	*	The name.
	*/
	SDAST_API std::string getImageTypeName( ast::type::ImageFormat format
		, ast::type::ImageDim dim
		, bool arrayed
		, bool ms );
	/**
	*\brief
	*	Builds the debug name of an image type, with its access kind.
	*\param[in] format
	*	The image format.
	*\param[in] access
	*	The image access kind.
	*\param[in] dim
	*	The image dimension.
	*\param[in] arrayed
	*	Tells if the image is arrayed (adds "Array").
	*\param[in] ms
	*	Tells if the image is multisampled (adds "MS").
	*\return
	*	The name.
	*/
	SDAST_API std::string getImageTypeName( ast::type::ImageFormat format
		, ast::type::AccessKind access
		, ast::type::ImageDim dim
		, bool arrayed
		, bool ms );
	/**
	*\brief
	*	Builds the debug name of an image type, with its access kind and sampled state.
	*\param[in] format
	*	The image format.
	*\param[in] access
	*	The image access kind.
	*\param[in] dim
	*	The image dimension.
	*\param[in] sampled
	*	Tells if the image is sampled (adds "Spl", "NSpl" or nothing).
	*\param[in] arrayed
	*	Tells if the image is arrayed (adds "Array").
	*\param[in] ms
	*	Tells if the image is multisampled (adds "MS").
	*\return
	*	The name.
	*/
	SDAST_API std::string getImageTypeName( ast::type::ImageFormat format
		, ast::type::AccessKind access
		, ast::type::ImageDim dim
		, ast::type::Trinary sampled
		, bool arrayed
		, bool ms );
	/**
	*\brief
	*	Builds the debug name of an image type, with its access kind, sampled and depth states.
	*\param[in] format
	*	The image format.
	*\param[in] access
	*	The image access kind.
	*\param[in] dim
	*	The image dimension.
	*\param[in] sampled
	*	Tells if the image is sampled (adds "Spl", "NSpl" or nothing).
	*\param[in] arrayed
	*	Tells if the image is arrayed (adds "Array").
	*\param[in] ms
	*	Tells if the image is multisampled (adds "MS").
	*\param[in] depth
	*	Tells if the image is a depth image (adds "Shadow").
	*\return
	*	The name.
	*/
	SDAST_API std::string getImageTypeName( ast::type::ImageFormat format
		, ast::type::AccessKind access
		, ast::type::ImageDim dim
		, ast::type::Trinary sampled
		, bool arrayed
		, bool ms
		, bool depth );
}

#endif
