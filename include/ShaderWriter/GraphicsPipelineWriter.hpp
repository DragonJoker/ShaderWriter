/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GraphicsPipelineWriter_H___
#define ___SDW_GraphicsPipelineWriter_H___

#include "ShaderWriter/FragmentWriter.hpp"
#include "ShaderWriter/PipelineWriter.hpp"

namespace sdw
{
	/**
	*\brief
	*	Base class for graphics pipeline writers, handles the fragment shader entry point.
	*/
	class GraphicsPipelineWriter
		: public PipelineWriter
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The shader stage.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit GraphicsPipelineWriter( ast::ShaderStage type
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a traditional graphics or modern graphics builder, otherwise an ast::Exception is thrown).
		*/
		SDW_API explicit GraphicsPipelineWriter( ShaderBuilder & builder );
		/**
		*\brief
		*	Destructor.
		*/
		SDW_API ~GraphicsPipelineWriter()noexcept;

	public:
#pragma region Fragment Shader
		// Fragment Shader.
#pragma region Entry point declaration
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the fragment shader entry point, with upper left origin, half pixel center, and no invocation ordering.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		SDW_API void implementEntryPoint( FragmentMainFuncT< VoidT, VoidT > const & function );
		/**
		*\brief
		*	Implements the fragment shader entry point.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment shader invocation ordering.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		SDW_API void implementEntryPoint( ast::FragmentOrigin origin
			, ast::FragmentCenter center
			, ast::InvocationOrdering ordering
			, FragmentMainFuncT< VoidT, VoidT > const & function );

		/**
		*\brief
		*	Implements the fragment shader entry point, with upper left origin, half pixel center, and no invocation ordering.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( FragmentMainFuncT< InT, OutT > const & function );
		/**
		*\brief
		*	Implements the fragment shader entry point.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment shader invocation ordering.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( ast::FragmentOrigin origin
			, ast::FragmentCenter center
			, ast::InvocationOrdering ordering
			, FragmentMainFuncT< InT, OutT > const & function );

		/**
		*\brief
		*	Implements the fragment shader entry point.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The fragment shader input.
		*\param[out] out
		*	The fragment shader output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( FragmentInT< InT > in
			, FragmentOutT< OutT > out
			, FragmentMainFuncT< InT, OutT > const & function );

		// Allows shaders to specify that full quads must be spawned for a fragment shader,
		// enabling quad operations to always be well defined.
		/**
		*\brief
		*	Requires full quads to be spawned for the fragment shader, so that quad operations are always well defined.
		*/
		void enableFullQuads()noexcept
		{
			addFlag( ast::EntryPoint::eFragment, ast::stmt::FunctionFlag::eFullQuads );
		}
		/**@}*/
#pragma endregion
#pragma region Blend Output declaration
		/**
		*\name
		*	Blend Output declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a fragment shader blend output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] blendIndex
		*	The blend index (for dual source blending).
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declBlendOutput( std::string name
			, uint32_t location
			, uint32_t blendIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a fragment shader blend output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] blendIndex
		*	The blend index (for dual source blending).
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declBlendOutput( std::string name
			, uint32_t location
			, uint32_t blendIndex
			, uint64_t attributes
			, bool enabled = true );
		/**
		*\brief
		*	Declares a fragment shader blend output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] blendIndex
		*	The blend index (for dual source blending).
		*\param[in] dimension
		*	The array dimension.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declBlendOutputArray( std::string name
			, uint32_t location
			, uint32_t blendIndex
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a fragment shader blend output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] blendIndex
		*	The blend index (for dual source blending).
		*\param[in] dimension
		*	The array dimension.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declBlendOutputArray( std::string name
			, uint32_t location
			, uint32_t blendIndex
			, uint32_t dimension
			, uint64_t attributes
			, bool enabled = true );
		/**@}*/
#pragma endregion
#pragma region Shader Interlock declaration
		/**
		*\name
		*	Shader Interlock declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Writes a beginInvocationInterlock() call (fragment shader interlock).
		*/
		SDW_API void beginInvocationInterlock();
		/**
		*\brief
		*	Writes an endInvocationInterlock() call (fragment shader interlock).
		*/
		SDW_API void endInvocationInterlock();
		/**@}*/
#pragma endregion
#pragma endregion
	};
}

#include "GraphicsPipelineWriter.inl"

#endif
