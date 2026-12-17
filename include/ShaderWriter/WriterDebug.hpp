/*
See LICENSE file in root folder
*/
#ifndef ___SDW_WriterDebug_H___
#define ___SDW_WriterDebug_H___

#include "ShaderWriterPrerequisites.hpp"

namespace sdw
{
	/**
	*\brief
	*	Writes the preprocessed statements in a debug text form.
	*\param[in] preprocessResult
	*	The result of the shader preprocessing.
	*\return
	*	The debug text (see ast::debug::displayStatements).
	*/
	SDW_API std::string writePreprocessedDebug( ast::PreprocessResult const & preprocessResult );
}

#endif
