/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Hash_H___
#define ___SDW_Hash_H___
#pragma once

#include "ShaderAST/Stmt/StmtContainer.hpp"

namespace ast
{
	SDAST_API size_t getHash( stmt::Stmt const & stmt );
	SDAST_API size_t hashCombine( size_t & lhsHash
		, size_t rhsHash );
}

#endif
