/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Hash_H___
#define ___SDW_Hash_H___
#pragma once

#include "ShaderAST/Stmt/StmtContainer.hpp"

namespace ast
{
	/**
	*\brief
	*	Computes the hash of a statement, from its content (recursively).
	*\param[in] stmt
	*	The statement.
	*\return
	*	The hash value.
	*/
	SDAST_API size_t getHash( stmt::Stmt const & stmt );
	/**
	*\brief
	*	Combines two hash values.
	*\param[in,out] lhsHash
	*	The hash value, receives the combined hash value.
	*\param[in] rhsHash
	*	The hash value to combine.
	*\return
	*	The combined hash value.
	*/
	SDAST_API size_t hashCombine( size_t & lhsHash
		, size_t rhsHash );
}

#endif
