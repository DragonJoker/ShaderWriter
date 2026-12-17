/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TessellationControlWriter_H___
#define ___SDW_TessellationControlWriter_H___

#include "ShaderWriter/EntryPointWriter.hpp"
#include "ShaderWriter/Intrinsics/Intrinsics.hpp"

namespace sdw
{
	/**
	*\name
	*	Tessellation Control.
	*/
	/**@{*/
	/**
	*\brief
	*	Holds per vertex input data for a tessellation control shader.
	*\tparam DataT
	*	The user defined input data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	struct TessControlDataInT
		: InputT< EntryPoint::eTessellationControl, DataT >
	{
		static constexpr ast::var::Flag FlagT = InputT< EntryPoint::eTessellationControl, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation control input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessControlDataInT( ShaderWriter & writer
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

		//patch in gl_PerVertex gl_in[gl_MaxPatchVertices];
		PerVertex vtx;	//!< in gl_PerVertex gl_in[gl_MaxPatchVertices] builtins.
	};

	/**
	*\brief
	*	Holds the input patch vertices for a tessellation control shader.
	*\tparam DataT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, uint32_t MaxPointsT >
	struct TessControlListInT
		: Array< TessControlDataInT< DataT > >
	{
		static constexpr ast::var::Flag FlagT = TessControlDataInT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the tessellation control input array variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] fromEntryPoint
		*	Unused by the current implementation.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		TessControlListInT( ShaderWriter & writer
			, bool fromEntryPoint
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation control input array variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessControlListInT( ShaderWriter & writer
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

		static constexpr uint32_t MaxPoints = MaxPointsT;	//!< The number of input patch vertices.
	};

	/**
	*\brief
	*	Tessellation control shader input, without user data.
	*/
	using TessControlListIn = TessControlListInT< VoidT, 0u >;

	/**
	*\brief
	*	Holds global input data for a tessellation control shader's patch routine.
	*/
	struct TessControlPatchRoutineIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the patch routine input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit TessControlPatchRoutineIn( ShaderWriter & writer );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the patch routine input variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		SDW_API TessControlPatchRoutineIn( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the patch routine input struct type.
		*\param[in] cache
		*	The types cache.
		*\return
		*	The type.
		*/
		SDW_API static ast::type::StructPtr makeType( ast::type::TypesCache & cache );

		//in int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;	//!< in int gl_PrimitiveID / SV_PrimitiveID.
	};

	/**
	*\brief
	*	Holds global input data for a tessellation control shader's main function.
	*/
	struct TessControlMainIn
		: StructInstance
	{
		static constexpr ast::var::Flag FlagT = ast::var::Flag::eShaderInput;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the main input variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*/
		SDW_API explicit TessControlMainIn( ShaderWriter & writer );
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
		SDW_API TessControlMainIn( ShaderWriter & writer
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

		//in int gl_PrimitiveID / SV_PrimitiveID;
		Int32 primitiveID;	//!< in int gl_PrimitiveID / SV_PrimitiveID.
		//in int gl_InvocationID / SV_OutputControlPointID;
		Int32 invocationID;	//!< in int gl_InvocationID / SV_OutputControlPointID.
	};

	/**
	*\brief
	*	Holds per vertex output data for a tessellation control shader.
	*\tparam DataT
	*	The user defined output data type.
	*\tparam DomainT
	*	The patch domain.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::PatchDomain DomainT >
	struct TessControlListOutT
		: OutputT< EntryPoint::eTessellationControl, DataT >
	{
		static constexpr ast::var::Flag FlagT = OutputT< EntryPoint::eTessellationControl, DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the tessellation control output variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] vertexOrder
		*	The output primitives vertex ordering.
		*\param[in] outputVertices
		*	The number of output patch vertices.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		TessControlListOutT( ShaderWriter & writer
			, ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the tessellation control output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessControlListOutT( ShaderWriter & writer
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

		//out gl_PerVertex gl_out[];
		PerVertex vtx;	//!< out gl_PerVertex gl_out[] builtins.
	};

	/**
	*\brief
	*	Tessellation control shader output, for isolines domain.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using IsolinesTessControlListOutT = TessControlListOutT< DataT, ast::type::PatchDomain::eIsolines >;
	/**
	*\brief
	*	Tessellation control shader output, for triangles domain.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesTessControlListOutT = TessControlListOutT< DataT, ast::type::PatchDomain::eTriangles >;
	/**
	*\brief
	*	Tessellation control shader output, for quads domain.
	*\tparam DataT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using QuadsTessControlListOutT = TessControlListOutT< DataT, ast::type::PatchDomain::eQuads >;

	using IsolinesTessControlListOut = IsolinesTessControlListOutT< VoidT >;	//!< Tessellation control shader output, for isolines domain, without user data.
	using TrianglesTessControlListOut = TrianglesTessControlListOutT< VoidT >;	//!< Tessellation control shader output, for triangles domain, without user data.
	using QuadsTessControlListOut = QuadsTessControlListOutT< VoidT >;	//!< Tessellation control shader output, for quads domain, without user data.

	/**
	*\brief
	*	Holds per patch output data for a tessellation control shader.
	*\tparam DataT
	*	The user defined patch data type.
	*\tparam DomainT
	*	The patch domain.
	*/
	template< template< ast::var::Flag FlagT > typename DataT
		, ast::type::PatchDomain DomainT >
	struct TessPatchOutT
		: PatchOutT< DataT >
	{
		static constexpr ast::var::Flag FlagT = PatchOutT< DataT >::FlagT;	//!< The variable flag of this I/O structure.

		/**
		*\brief
		*	Constructor, registers the patch output variable in the shader.
		*\param[in] writer
		*	The shader writer.
		*\param[in] patchLocation
		*	The patch variable location.
		*\param[in] params
		*	The parameters forwarded to the user data type creation.
		*/
		template< typename ... ParamsT >
		TessPatchOutT( ShaderWriter & writer
			, uint32_t patchLocation
			, ParamsT && ... params );
		/**
		*\brief
		*	Constructor.
		*\param[in] writer
		*	The shader writer.
		*\param[in] expr
		*	The expression holding the patch output variable.
		*\param[in] enabled
		*	Tells if the variable is enabled.
		*/
		TessPatchOutT( ShaderWriter & writer
			, ast::expr::ExprPtr expr
			, bool enabled = true );

		/**
		*\brief
		*	Creates the patch struct type, adding the tessellation levels builtin members (sized from DomainT) if they are not already present.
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

		//! patch out float gl_TessLevelOuter[] /SV_TessFactor;
		Array< Float > tessLevelOuter;
		//! patch out float gl_TessLevelInner[] / SV_InsideTessFactor;
		Array< Float > tessLevelInner;
	};

	/**
	*\brief
	*	Tessellation control shader patch output, for isolines domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using IsolinesTessPatchOutT = TessPatchOutT< DataT, ast::type::PatchDomain::eIsolines >;
	/**
	*\brief
	*	Tessellation control shader patch output, for triangles domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using TrianglesTessPatchOutT = TessPatchOutT< DataT, ast::type::PatchDomain::eTriangles >;
	/**
	*\brief
	*	Tessellation control shader patch output, for quads domain.
	*\tparam DataT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename DataT >
	using QuadsTessPatchOutT = TessPatchOutT< DataT, ast::type::PatchDomain::eQuads >;

	using IsolinesTessPatchOut = IsolinesTessPatchOutT< VoidT >;	//!< Tessellation control shader patch output, for isolines domain, without user data.
	using TrianglesTessPatchOut = TrianglesTessPatchOutT< VoidT >;	//!< Tessellation control shader patch output, for triangles domain, without user data.
	using QuadsTessPatchOut = QuadsTessPatchOutT< VoidT >;	//!< Tessellation control shader patch output, for quads domain, without user data.

	/**
	*\brief
	*	The tessellation control shader patch routine signature.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*\tparam DomainT
	*	The patch domain.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT
		, ast::type::PatchDomain DomainT >
	using TessControlPatchRoutineT = std::function< void( TessControlPatchRoutineIn
		, TessControlListInT< InT, MaxPointsT >
		, TessPatchOutT< PatchT, DomainT > ) >;
	/**
	*\brief
	*	The tessellation control shader patch routine signature, for isolines domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT >
	using IsolinesTessControlPatchRoutineT = std::function< void( TessControlPatchRoutineIn
		, TessControlListInT< InT, MaxPointsT >
		, IsolinesTessPatchOutT< PatchT > ) >;
	/**
	*\brief
	*	The tessellation control shader patch routine signature, for triangles domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT >
	using TrianglesTessControlPatchRoutineT = std::function< void( TessControlPatchRoutineIn
		, TessControlListInT< InT, MaxPointsT >
		, TrianglesTessPatchOutT< PatchT > ) >;
	/**
	*\brief
	*	The tessellation control shader patch routine signature, for quads domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam PatchT
	*	The user defined patch data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename PatchT >
	using QuadsTessControlPatchRoutineT = std::function< void( TessControlPatchRoutineIn
		, TessControlListInT< InT, MaxPointsT >
		, QuadsTessPatchOutT< PatchT > ) >;

	/**
	*\brief
	*	The tessellation control shader main function signature.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam OutT
	*	The user defined output data type.
	*\tparam DomainT
	*	The patch domain.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename OutT
		, ast::type::PatchDomain DomainT >
	using TessControlMainFuncT = std::function< void( TessControlMainIn
		, TessControlListInT< InT, MaxPointsT >
		, TessControlListOutT< OutT, DomainT > ) >;
	/**
	*\brief
	*	The tessellation control shader main function signature, for isolines domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename OutT >
	using IsolinesTessControlMainFuncT = std::function< void( TessControlMainIn
		, TessControlListInT< InT, MaxPointsT >
		, IsolinesTessControlListOutT< OutT > ) >;
	/**
	*\brief
	*	The tessellation control shader main function signature, for triangles domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename OutT >
	using TrianglesTessControlMainFuncT = std::function< void( TessControlMainIn
		, TessControlListInT< InT, MaxPointsT >
		, TrianglesTessControlListOutT< OutT > ) >;
	/**
	*\brief
	*	The tessellation control shader main function signature, for quads domain.
	*\tparam InT
	*	The user defined input data type.
	*\tparam MaxPointsT
	*	The number of input patch vertices.
	*\tparam OutT
	*	The user defined output data type.
	*/
	template< template< ast::var::Flag FlagT > typename InT
		, uint32_t MaxPointsT
		, template< ast::var::Flag FlagT > typename OutT >
	using QuadsTessControlMainFuncT = std::function< void( TessControlMainIn
		, TessControlListInT< InT, MaxPointsT >
		, QuadsTessControlListOutT< OutT > ) >;

	/**
	*\brief
	*	Shader writer for tessellation control shaders.
	*/
	class TessellationControlWriter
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
		SDW_API explicit TessellationControlWriter( uint32_t flags
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a tessellation control or traditional graphics builder, otherwise an ast::Exception is thrown).
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API explicit TessellationControlWriter( ShaderBuilder & builder
			, uint32_t flags = 0 );

		/**
		*\brief
		*	Constructor, without entry point function flags.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		explicit TessellationControlWriter( ShaderAllocator * allocator = nullptr )
			: TessellationControlWriter{ uint32_t( 0u ), allocator }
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
		explicit TessellationControlWriter( ast::stmt::FunctionFlag flag
			, ShaderAllocator * allocator = nullptr )
			: TessellationControlWriter{ uint32_t( flag ), allocator }
		{
		}

		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a tessellation control or traditional graphics builder).
		*\param[in] flag
		*	The entry point function flag.
		*/
		TessellationControlWriter( ShaderBuilder & builder
			, ast::stmt::FunctionFlag flag )
			: TessellationControlWriter{ builder, uint32_t( flag ) }
		{
		}
		/**
		*\name
		*	Patch routine declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the patch routine (the per patch function, called once per patch).
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\tparam DomainT
		*	The patch domain.
		*\param[in] patchLocation
		*	The patch output variable location.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, ast::type::PatchDomain DomainT >
		void implementPatchRoutineT( uint32_t patchLocation
			, TessControlPatchRoutineT< InT, MaxPointsT, PatchT, DomainT > const & function );
		/**
		*\brief
		*	Implements the patch routine, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] patchLocation
		*	The patch output variable location.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( uint32_t patchLocation
			, IsolinesTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );
		/**
		*\brief
		*	Implements the patch routine, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] patchLocation
		*	The patch output variable location.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( uint32_t patchLocation
			, TrianglesTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );
		/**
		*\brief
		*	Implements the patch routine, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] patchLocation
		*	The patch output variable location.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( uint32_t patchLocation
			, QuadsTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );

		/**
		*\brief
		*	Implements the patch routine, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The patch output.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( TessControlListInT< InT, MaxPointsT > in
			, IsolinesTessPatchOutT< PatchT > out
			, IsolinesTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );
		/**
		*\brief
		*	Implements the patch routine, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The patch output.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( TessControlListInT< InT, MaxPointsT > in
			, TrianglesTessPatchOutT< PatchT > out
			, TrianglesTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );
		/**
		*\brief
		*	Implements the patch routine, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam PatchT
		*	The user defined patch data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The patch output.
		*\param[in] function
		*	The function holding the patch routine code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT >
		void implementPatchRoutineT( TessControlListInT< InT, MaxPointsT > in
			, QuadsTessPatchOutT< PatchT > out
			, QuadsTessControlPatchRoutineT< InT, MaxPointsT, PatchT > const & function );
		/**@}*/
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the tessellation control shader's main function.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\tparam DomainT
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] vertexOrder
		*	The output primitives vertex ordering.
		*\param[in] outputVertices
		*	The number of output patch vertices.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT
			, ast::type::PatchDomain DomainT >
		void implementMainT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, TessControlMainFuncT< InT, MaxPointsT, OutT, DomainT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader's main function, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] vertexOrder
		*	The output primitives vertex ordering.
		*\param[in] outputVertices
		*	The number of output patch vertices.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, IsolinesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader's main function, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] vertexOrder
		*	The output primitives vertex ordering.
		*\param[in] outputVertices
		*	The number of output patch vertices.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, TrianglesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader's main function, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] vertexOrder
		*	The output primitives vertex ordering.
		*\param[in] outputVertices
		*	The number of output patch vertices.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, QuadsTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );

		/**
		*\brief
		*	Implements the tessellation control shader's main function, for isolines domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The per vertex output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessControlListInT< InT, MaxPointsT > in
			, IsolinesTessControlListOutT< OutT > out
			, IsolinesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader's main function, for triangles domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The per vertex output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessControlListInT< InT, MaxPointsT > in
			, TrianglesTessControlListOutT< OutT > out
			, TrianglesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader's main function, for quads domain.
		*\tparam InT
		*	The user defined input data type.
		*\tparam MaxPointsT
		*	The number of input patch vertices.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The input patch vertices.
		*\param[out] out
		*	The per vertex output.
		*\param[in] function
		*	The function holding the shader's main code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementMainT( TessControlListInT< InT, MaxPointsT > in
			, QuadsTessControlListOutT< OutT > out
			, QuadsTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**@}*/

		/**
		*\brief
		*	Writes a barrier() call.
		*/
		void barrier()
		{
			sdw::barrier( *this );
		}
	};
	/**@}*/
}

#include "TessellationControlWriter.inl"

#endif
