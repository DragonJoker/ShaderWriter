/*
See LICENSE file in root folder
*/
#ifndef ___SDW_GeometryWriter_H___
#define ___SDW_GeometryWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
namespace sdw
{
	/**
	*\name
	*	Geometry.
	*/
	/**@{*/
	/**
	*	Holds input data for a geometry shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct GeometryDataT
		: InputT< EntryPoint::eGeometry, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eGeometry, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the geometry input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		GeometryDataT( ShaderWriter & writer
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

		PerVertex vtx;	//!< in gl_PerVertex builtins (gl_in[]: position, pointSize, clipDistance, cullDistance).
	};
	/**
	*	Holds global input data for a geometry shader.
	*/
	struct GeometryIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the geometry global input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit GeometryIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the geometry global input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API GeometryIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the geometry global input struct type.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		//! in int gl_PrimitiveIDIn;
		Int32 const primitiveID;
		//! in int gl_InvocationID / SV_OutputControlPointID;
		Int32 const invocationID;
	};
	/**
	*	Holds vertex input data for a geometry shader.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, type::InputLayout LayoutT >
	struct GeometryListT
		: Array< GeometryDataT< DataT > >
	{
		static constexpr ast::var::Flag FlagT = GeometryDataT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the geometry input array variable in the shader, using LayoutT input layout.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit GeometryListT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the geometry input array variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		GeometryListT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the per vertex I/O struct type.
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
	};

	/**
	*\brief
	*	Geometry shader input, for point list primitives.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using PointListT = GeometryListT< DataT, ast::type::InputLayout::ePointList >;
	/**
	*\brief
	*	Geometry shader input, for line list primitives.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LineListT = GeometryListT< DataT, ast::type::InputLayout::eLineList >;
	/**
	*\brief
	*	Geometry shader input, for triangle list primitives.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TriangleListT = GeometryListT< DataT, ast::type::InputLayout::eTriangleList >;
	/**
	*\brief
	*	Geometry shader input, for line list with adjacency primitives.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LineListWithAdjT = GeometryListT< DataT, ast::type::InputLayout::eLineListWithAdjacency >;
	/**
	*\brief
	*	Geometry shader input, for triangle list with adjacency primitives.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TriangleListWithAdjT = GeometryListT< DataT, ast::type::InputLayout::eTriangleListWithAdjacency >;

	using PointList = PointListT< VoidT >;	//!< Geometry shader input, for point list primitives, without user data.
	using LineList = LineListT< VoidT >;	//!< Geometry shader input, for line list primitives, without user data.
	using TriangleList = TriangleListT< VoidT >;	//!< Geometry shader input, for triangle list primitives, without user data.
	using LineListWithAdj = LineListWithAdjT< VoidT >;	//!< Geometry shader input, for line list with adjacency primitives, without user data.
	using TriangleListWithAdj = TriangleListWithAdjT< VoidT >;	//!< Geometry shader input, for triangle list with adjacency primitives, without user data.

	/**
	*	Holds data and functions to append primitives to the stream or restart it.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, type::OutputLayout LayoutT >
	struct GeometryOutT
		: public OutputT< EntryPoint::eGeometry, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eGeometry, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the geometry output variable in the shader, using LayoutT output layout.
		*\param[in] writer
		*	The shader writer.
		*\param[in] count
		*	The maximum number of output vertices.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		GeometryOutT( ShaderWriter & writer
			, uint32_t count
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the geometry output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		GeometryOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Appends the current vertex to the output stream (EmitVertex).
		*/
		void append();
		/**
		*\brief
		*	Ends the current primitive and restarts the strip (EndPrimitive).
		*/
		void restartStrip();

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
		//! out int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;
		//! out int gl_Layer / SV_RenderTargetArrayIndex;
		Int32 layer;
		//! out int gl_ViewportIndex / SV_ViewportArrayIndex;
		Int32 viewportIndex;
	};

	/**
	*\brief
	*	Geometry shader output stream, for point list primitives.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using PointStreamT = GeometryOutT< DataT, type::OutputLayout::ePointList >;
	/**
	*\brief
	*	Geometry shader output stream, for line strip primitives.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using LineStreamT = GeometryOutT< DataT, type::OutputLayout::eLineStrip >;
	/**
	*\brief
	*	Geometry shader output stream, for triangle strip primitives.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TriangleStreamT = GeometryOutT< DataT, type::OutputLayout::eTriangleStrip >;

	using PointStream = PointStreamT< VoidT >;	//!< Geometry shader output stream, for point list primitives, without user data.
	using LineStream = LineStreamT< VoidT >;	//!< Geometry shader output stream, for line strip primitives, without user data.
	using TriangleStream = TriangleStreamT< VoidT >;	//!< Geometry shader output stream, for triangle strip primitives, without user data.

	/**
	*\brief
	*	The geometry shader main function signature.
	*\tparam InputArrT
	*	The input primitive type (one of the *ListT aliases).
	*\tparam OutStreamT
	*	The output stream type (one of the *StreamT aliases).
	*/
	template< typename InputArrT, typename OutStreamT >
	using GeometryMainFuncT = std::function< void( GeometryIn, InputArrT, OutStreamT ) >;

	/**
	*\brief
	*	Shader writer for geometry shaders.
	*/
	class GeometryWriter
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
		SDW_API explicit GeometryWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a geometry or traditional graphics builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit GeometryWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit GeometryWriter( ShaderAllocator * allocator = nullptr )
			: GeometryWriter{ uint32_t( 0u ), allocator }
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
		explicit GeometryWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: GeometryWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a geometry or traditional graphics builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		GeometryWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: GeometryWriter{ builder, uint32_t( flag ) }
		{
		}
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the geometry shader's main function.
		*\tparam MaxPrimCountT
		*	The maximum number of output vertices.
		*\tparam InputArrT
		*	The input primitive type.
		*\tparam OutStreamT
		*	The output stream type.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< uint32_t MaxPrimCountT, typename InputArrT, typename OutStreamT >
		void implementMainT( GeometryMainFuncT< InputArrT, OutStreamT > const & function );

		/**
		*\brief
		*	Implements the geometry shader's main function.
		*\tparam InputArrT
		*	The input primitive type.
		*\tparam OutStreamT
		*	The output stream type.
		*\param[in] in
		*	The shader input primitive.
		*\param[in,out] out
		*	The shader output stream.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< typename InputArrT, typename OutStreamT >
		void implementMainT( InputArrT in
			, OutStreamT out
			, GeometryMainFuncT< InputArrT, OutStreamT > const & function );
		/**@}*/
		/**
		*\name
		*	Stream Output declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a geometry stream output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] streamIndex
		*	The geometry stream index.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declStreamOutput( std::string name
			, uint32_t location
			, uint32_t streamIndex
			, bool enabled = true );
		/**
		*\brief
		*	Declares a geometry stream output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] streamIndex
		*	The geometry stream index.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declStreamOutput( std::string name
			, uint32_t location
			, uint32_t streamIndex
			, uint64_t attributes
			, bool enabled = true );
		/**
		*\brief
		*	Declares a geometry stream output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] streamIndex
		*	The geometry stream index.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declStreamOutputArray( std::string name
			, uint32_t location
			, uint32_t streamIndex
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a geometry stream output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] location
		*	The variable location.
		*\param[in] streamIndex
		*	The geometry stream index.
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
		Array< T > declStreamOutputArray( std::string name
			, uint32_t location
			, uint32_t streamIndex
			, uint32_t dimension
			, uint64_t attributes
			, bool enabled = true );
		/**@}*/
	};
	/**@}*/
}

#include "GeometryWriter.inl"

#endif
