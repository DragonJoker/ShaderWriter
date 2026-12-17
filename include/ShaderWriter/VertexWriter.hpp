/*
See LICENSE file in root folder
*/
#ifndef ___SDW_VertexWriter_H___
#define ___SDW_VertexWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"

namespace sdw
{
	/**
	*\name
	*	Vertex.
	*/
	/**@{*/
	/**
	*	Holds input data for a vertex shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct VertexInT
		: public InputT< EntryPoint::eVertex, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eVertex, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the vertex input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit VertexInT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the vertex input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		VertexInT( ShaderWriter & writer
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

		//! in int gl_VertexIndex / SV_VertexID;
		Int32 const vertexIndex;
		//! in int gl_InstanceIndex / SV_InstanceID;
		Int32 const instanceIndex;
		//! in int gl_DrawID;
		Int32 const drawID;
		//! in int gl_BaseVertex;
		Int32 const baseVertex;
		//! in int gl_BaseInstance;
		Int32 const baseInstance;
	};
	/**
	*	Holds per vertex output data.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct VertexOutT
		: public OutputT< EntryPoint::eVertex, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eVertex, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the vertex output variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit VertexOutT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the vertex output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		VertexOutT( ShaderWriter & writer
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

		PerVertex vtx;	//!< out gl_PerVertex builtins (position, pointSize, clipDistance, cullDistance).
	};

	/**
	*\brief
	*	Vertex shader input without user data.
	*/
	using VertexIn = VertexInT< VoidT >;
	/**
	*\brief
	*	Vertex shader output without user data.
	*/
	using VertexOut = VertexOutT< VoidT >;

	/**
	*\brief
	*	The vertex shader main function signature.
	*\tparam InT
	*	The user defined input data type.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, template< ast::var::Flag FlagT > typename OutT >
	using VertexMainFuncT = std::function< void( VertexInT< InT >, VertexOutT< OutT > ) >;

	/**
	*\brief
	*	Shader writer for vertex shaders.
	*/
	class VertexWriter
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
		SDW_API explicit VertexWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a vertex or traditional graphics builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit VertexWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit VertexWriter( ShaderAllocator * allocator = nullptr )
			: VertexWriter{ uint32_t( 0u ), allocator }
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
		explicit VertexWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: VertexWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a vertex or traditional graphics builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		VertexWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: VertexWriter{ builder, uint32_t( flag ) }
		{
		}

		/**
		*\brief
		*	Implements the vertex shader's main function.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		SDW_API void implementMain( VertexMainFuncT< VoidT, VoidT > const & function );

		/**
		*\brief
		*	Implements the vertex shader's main function.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( VertexMainFuncT< InT, OutT > const & function );

		/**
		*\brief
		*	Implements the vertex shader's main function.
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
		void implementMainT( VertexInT< InT > in
			, VertexOutT< OutT > out
			, VertexMainFuncT< InT, OutT > const & function );
	};
	/**@}*/
}

#include "VertexWriter.inl"

#endif
