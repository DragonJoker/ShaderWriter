/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TessellationEvaluationWriter_H___
#define ___SDW_TessellationEvaluationWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
namespace sdw
{
	/**
	*\name
	*	Tessellation evaluation shader.
	*/
	/**@{*/
	/**
	*\brief
	*	Holds per vertex input data for a tessellation evaluation shader.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TessEvalDataInT
		: InputT< EntryPoint::eTessellationEvaluation, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eTessellationEvaluation, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation evaluation input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessEvalDataInT( ShaderWriter & writer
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

		//! patch in gl_PerVertex gl_in[gl_MaxPatchVertices];
		PerVertex vtx;
	};

	/**
	*\brief
	*	Holds the input patch vertices for a tessellation evaluation shader.
	*\tparam DataT
	*	The user defined input data type.
	*\tparam InputVerticesT
	*	The number of input patch vertices.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, uint32_t InputVerticesT >
	struct TessEvalListInT
		: Array< TessEvalDataInT< DataT > >
	{
		static constexpr ast::var::Flag FlagT = TessEvalDataInT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the tessellation evaluation input array variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] ordering
		*	The primitives vertex ordering.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		TessEvalListInT( ShaderWriter & writer
			, ast::type::PatchDomain domain
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation evaluation input array variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessEvalListInT( ShaderWriter & writer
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
	*	Holds global input data for a tessellation evaluation shader.
	*/
	struct TessEvalMainIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the main input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit TessEvalMainIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the main input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API TessEvalMainIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the main input struct type.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		//! in int gl_PatchVerticesIn;
		Int32 patchVerticesIn;
		//! in int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;
	};

	/**
	*\brief
	*	Holds per patch input data for a tessellation evaluation shader.
	*\tparam DataT
	*	The user defined patch data type.
	*\tparam DomainT
	*	The patch domain.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::PatchDomain DomainT >
	struct TessPatchInT
		: PatchInT< DataT >
	{
		static constexpr ast::var::Flag FlagT = PatchInT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the patch input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] patchLocation
		*	The patch variable location.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		TessPatchInT( ShaderWriter & writer
			, uint32_t patchLocation
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the patch input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessPatchInT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the patch struct type, adding the builtin members (tessellation levels sized from DomainT, tessellation coordinates) if they are not already present.
		*\param[in] cache
		*	The types cache.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*\return
		*	The type.
		*/
		template< typename ... ParamsT >
		static ast::type::TypePtr makeType( ast::type::TypesCache & cache
			, ParamsT && ... params );

		//! patch out float gl_TessLevelOuter[];
		Array< Float > tessLevelOuter;
		//! patch out float gl_TessLevelInner[];
		Array< Float > tessLevelInner;
		//! in vec3 gl_TessCoord;
		Vec3 tessCoord;
	};

	/**
	*\brief
	*	Tessellation evaluation shader patch input, for isolines domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using IsolinesTessPatchInT = TessPatchInT< DataT, ast::type::PatchDomain::eIsolines >;
	/**
	*\brief
	*	Tessellation evaluation shader patch input, for triangles domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesTessPatchInT = TessPatchInT< DataT, ast::type::PatchDomain::eTriangles >;
	/**
	*\brief
	*	Tessellation evaluation shader patch input, for quads domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using QuadsTessPatchInT = TessPatchInT< DataT, ast::type::PatchDomain::eQuads >;

	/**
	*\brief
	*	Holds output data for a tessellation evaluation shader.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TessEvalDataOutT
		: OutputT< EntryPoint::eTessellationEvaluation, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eTessellationEvaluation, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the tessellation evaluation output variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		explicit TessEvalDataOutT( ShaderWriter & writer
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation evaluation output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessEvalDataOutT( ShaderWriter & writer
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

		//! out gl_PerVertex;
		PerVertex vtx;
	};

	/**
	*\brief
	*	The tessellation evaluation shader main function signature.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*\tparam DomainT
	*	The patch domain.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT
		, ast::type::PatchDomain DomainT
		, template< ast::var::Flag FlagT > typename OutT >
	using TessEvalMainFuncT = std::function< void( TessEvalMainIn
		, TessEvalListInT< InT, MaxPointsT >
		, TessPatchInT< PatchT, DomainT >
		, TessEvalDataOutT< OutT > ) >;
	/**
	*\brief
	*	The tessellation evaluation shader main function signature, for isolines domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT
		, template< ast::var::Flag FlagT > typename OutT >
	using IsolinesTessEvalMainFuncT = std::function< void( TessEvalMainIn
		, TessEvalListInT< InT, MaxPointsT >
		, IsolinesTessPatchInT< PatchT >
		, TessEvalDataOutT< OutT > ) >;
	/**
	*\brief
	*	The tessellation evaluation shader main function signature, for triangles domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT
		, template< ast::var::Flag FlagT > typename OutT >
	using TrianglesTessEvalMainFuncT = std::function< void( TessEvalMainIn
		, TessEvalListInT< InT, MaxPointsT >
		, TrianglesTessPatchInT< PatchT >
		, TessEvalDataOutT< OutT > ) >;
	/**
	*\brief
	*	The tessellation evaluation shader main function signature, for quads domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT
		, template< ast::var::Flag FlagT > typename OutT >
	using QuadsTessEvalMainFuncT = std::function< void( TessEvalMainIn
		, TessEvalListInT< InT, MaxPointsT >
		, QuadsTessPatchInT< PatchT >
		, TessEvalDataOutT< OutT > ) >;

	/**
	*\brief
	*	Shader writer for tessellation evaluation shaders.
	*/
	class TessellationEvaluationWriter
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
		SDW_API explicit TessellationEvaluationWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a tessellation evaluation or traditional graphics builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit TessellationEvaluationWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit TessellationEvaluationWriter( ShaderAllocator * allocator = nullptr )
			: TessellationEvaluationWriter{ uint32_t( 0u ), allocator }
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
		explicit TessellationEvaluationWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: TessellationEvaluationWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a tessellation evaluation or traditional graphics builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		TessellationEvaluationWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: TessellationEvaluationWriter{ builder, uint32_t( flag ) }
		{
		}
		
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam DomainT
		*	The patch domain.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] patchLocation
		*	The patch input variable location.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] ordering
		*	The primitives vertex ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, ast::type::PatchDomain DomainT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, TessEvalMainFuncT< InT, MaxPointsT, PatchT, DomainT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] patchLocation
		*	The patch input variable location.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] ordering
		*	The primitives vertex ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, IsolinesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] patchLocation
		*	The patch input variable location.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] ordering
		*	The primitives vertex ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, TrianglesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] patchLocation
		*	The patch input variable location.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] ordering
		*	The primitives vertex ordering.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, QuadsTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );

		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] listIn
		*	The input patch vertices.
		*\param[in] patchIn
		*	The patch input.
		*\param[out] out
		*	The shader output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessEvalListInT< InT, MaxPointsT > listIn
			, IsolinesTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, IsolinesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] listIn
		*	The input patch vertices.
		*\param[in] patchIn
		*	The patch input.
		*\param[out] out
		*	The shader output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessEvalListInT< InT, MaxPointsT > listIn
			, TrianglesTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, TrianglesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader's main function, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] listIn
		*	The input patch vertices.
		*\param[in] patchIn
		*	The patch input.
		*\param[out] out
		*	The shader output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessEvalListInT< InT, MaxPointsT > listIn
			, QuadsTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, QuadsTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
	};
	/**@}*/
}

#include "TessellationEvaluationWriter.inl"

#endif
