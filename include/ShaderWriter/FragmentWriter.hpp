/*
See LICENSE file in root folder
*/
#ifndef ___SDW_FragmentWriter_H___
#define ___SDW_FragmentWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"

namespace sdw
{
	/**
	*\name
	*	Fragment.
	*/
	/**@{*/
	/**
	*\brief
	*	Holds input data for a fragment shader.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct FragmentInT
		: public InputT< EntryPoint::eFragment, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eFragment, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the fragment input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment shader invocation ordering.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		FragmentInT( ShaderWriter & writer
			, ast::FragmentOrigin origin
			, ast::FragmentCenter center
			, ast::InvocationOrdering ordering
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor, registers the fragment input variable in the shader, with upper left origin, half pixel center, and no invocation ordering.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit FragmentInT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the fragment input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		FragmentInT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the I/O struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		//! in vec4 gl_FragCoord / SV_Position;
		Vec4 const fragCoord;
		//! in bool gl_FrontFacing / SV_IsFrontFace;
		Boolean const frontFacing;
		//! in vec2 gl_PointCoord;
		Vec2 const pointCoord;
		//! in int gl_SampleID / SV_SampleIndex;
		Int32 const sampleID;
		//! in vec2 gl_SamplePosition;
		Vec2 const samplePosition;
		//! in int gl_SampleMaskIn[] / SV_Coverage;
		Array< Int32 > const sampleMask;
		//! in float gl_ClipDistance[] / SV_ClipDistance;
		Array < Float > const clipDistance;
		//! in int gl_PrimitiveID / SV_PrimitiveID;
		Int32 const primitiveID;
		//! in int gl_Layer / SV_RenderTargetArrayIndex;
		Int32 const layer;
		//! in int gl_ViewportIndex / SV_ViewportArrayIndex;
		Int32 const viewportIndex;
	};

	/**
	*\brief
	*	Holds output data for a fragment shader.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct FragmentOutT
		: public OutputT< EntryPoint::eFragment, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eFragment, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the fragment output variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit FragmentOutT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the fragment output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		FragmentOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the I/O struct type, adding the builtin members if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::IOStructPtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		//! out float gl_FragDepth / SV_Depth;
		Float fragDepth;
		//! out int gl_SampleMask[] / SV_Coverage;
		Array< Int32 > sampleMask;
	};

	/**
	*\brief
	*	Fragment shader input without user data.
	*/
	using FragmentIn = FragmentInT< VoidT >;
	/**
	*\brief
	*	Fragment shader output without user data.
	*/
	using FragmentOut = FragmentOutT< VoidT >;

	/**
	*\brief
	*	The fragment shader main function signature.
	*\tparam InT
	*	The user defined input data type.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, template< ast::var::Flag FlagT > typename OutT >
	using FragmentMainFuncT = std::function< void( FragmentInT< InT >, FragmentOutT< OutT > ) >;

	/**
	*\brief
	*	Shader writer for fragment shaders.
	*/
	class FragmentWriter
		: public EntryPointWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit FragmentWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a fragment, traditional graphics or modern graphics builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit FragmentWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit FragmentWriter( ShaderAllocator * allocator = nullptr )
			: FragmentWriter{ uint32_t( 0u ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] flag
		*	The entry point function flag.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit FragmentWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: FragmentWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a fragment, traditional graphics or modern graphics builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		FragmentWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: FragmentWriter{ builder, uint32_t( flag ) }
		{
		}
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the fragment shader's main function, with upper left origin, half pixel center, and no invocation ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( FragmentMainFuncT< VoidT, VoidT > const & function );
		/**
		*\brief
		*	Implements the fragment shader's main function.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The fragment shader invocation ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( ast::FragmentOrigin origin
			, ast::FragmentCenter center
			, ast::InvocationOrdering ordering
			, FragmentMainFuncT< VoidT, VoidT > const & function );

		/**
		*\brief
		*	Implements the fragment shader's main function, with upper left origin, half pixel center, and no invocation ordering.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( FragmentMainFuncT< InT, OutT > const & function );
		/**
		*\brief
		*	Implements the fragment shader's main function.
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
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( ast::FragmentOrigin origin
			, ast::FragmentCenter center
			, ast::InvocationOrdering ordering
			, FragmentMainFuncT< InT, OutT > const & function );

		/**
		*\brief
		*	Implements the fragment shader's main function.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The shader input.
		*\param[out] out
		*	The shader output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( FragmentInT< InT > in
			, FragmentOutT< OutT > out
			, FragmentMainFuncT< InT, OutT > const & function );
		/**@}*/
		/**
		*\name
		*	Blend Output declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a blend output variable.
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
		*	Declares a blend output variable.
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
		*	Declares a blend output array variable.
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
		*	Declares a blend output array variable.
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
	};
	/**@}*/
}

#include "FragmentWriter.inl"

#endif
