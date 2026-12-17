/*
See LICENSE file in root folder
*/
#ifndef ___SDW_TraditionalGraphicsWriter_H___
#define ___SDW_TraditionalGraphicsWriter_H___

#include "ShaderWriter/GeometryWriter.hpp"
#include "ShaderWriter/GraphicsPipelineWriter.hpp"
#include "ShaderWriter/TessellationControlWriter.hpp"
#include "ShaderWriter/TessellationEvaluationWriter.hpp"
#include "ShaderWriter/VertexWriter.hpp"

namespace sdw
{
	/**
	*\brief
	*	Writer for a whole traditional graphics pipeline (vertex, tessellation, geometry and fragment shaders).
	*/
	class TraditionalGraphicsWriter
		: public GraphicsPipelineWriter
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit TraditionalGraphicsWriter( ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a traditional graphics builder, otherwise an ast::Exception is thrown).
		*/
		SDW_API explicit TraditionalGraphicsWriter( ShaderBuilder & builder );
		using GraphicsPipelineWriter::implementEntryPoint;
		using GraphicsPipelineWriter::implementEntryPointT;
#pragma region Vertex Shader
		/**
		*\name
		*	Vertex Shader.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the vertex shader entry point.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		SDW_API void implementEntryPoint( VertexMainFuncT< VoidT, VoidT > const & function );

		/**
		*\brief
		*	Implements the vertex shader entry point.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( VertexMainFuncT< InT, OutT > const & function );

		/**
		*\brief
		*	Implements the vertex shader entry point.
		*\tparam InT
		*	The user defined input data type.
		*\tparam OutT
		*	The user defined output data type.
		*\param[in] in
		*	The vertex shader input.
		*\param[out] out
		*	The vertex shader output.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( VertexInT< InT > in
			, VertexOutT< OutT > out
			, VertexMainFuncT< InT, OutT > const & function );
		/**@}*/
#pragma endregion
#pragma region Geometry Shader
		// Geometry Shader.
#pragma region Entry point declaration
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the geometry shader entry point.
		*\tparam MaxPrimCountT
		*	The maximum number of output vertices.
		*\tparam InputArrT
		*	The input primitive type.
		*\tparam OutStreamT
		*	The output stream type.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< uint32_t MaxPrimCountT, typename InputArrT, typename OutStreamT >
		void implementEntryPointT( GeometryMainFuncT< InputArrT, OutStreamT > const & function );

		/**
		*\brief
		*	Implements the geometry shader entry point.
		*\tparam InputArrT
		*	The input primitive type.
		*\tparam OutStreamT
		*	The output stream type.
		*\param[in] in
		*	The geometry shader input primitive.
		*\param[in,out] out
		*	The geometry shader output stream.
		*\param[in] function
		*	The function holding the entry point's code.
		*/
		template< typename InputArrT, typename OutStreamT >
		void implementEntryPointT( InputArrT in
			, OutStreamT out
			, GeometryMainFuncT< InputArrT, OutStreamT > const & function );
		/**@}*/
#pragma endregion
#pragma region Stream Output declaration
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
#pragma endregion
#pragma endregion
#pragma region Tessellation Control Shader
		// Tessellation Control Shader.
#pragma region Patch routine declaration
		/**
		*\name
		*	Patch routine declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the tessellation control shader patch routine (the per patch function).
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
		*	Implements the tessellation control shader patch routine, for isolines domain.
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
		*	Implements the tessellation control shader patch routine, for triangles domain.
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
		*	Implements the tessellation control shader patch routine, for quads domain.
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
		*	Implements the tessellation control shader patch routine, for isolines domain.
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
		*	Implements the tessellation control shader patch routine, for triangles domain.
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
		*	Implements the tessellation control shader patch routine, for quads domain.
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
#pragma endregion
#pragma region Entry point declaration
		/**
		*\name
		*	Entry point declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the tessellation control shader entry point.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT
			, ast::type::PatchDomain DomainT >
		void implementEntryPointT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, TessControlMainFuncT< InT, MaxPointsT, OutT, DomainT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader entry point, for isolines domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, IsolinesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader entry point, for triangles domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, TrianglesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader entry point, for quads domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( ast::type::Partitioning partitioning
			, ast::type::OutputTopology topology
			, ast::type::PrimitiveOrdering vertexOrder
			, uint32_t outputVertices
			, QuadsTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );

		/**
		*\brief
		*	Implements the tessellation control shader entry point, for isolines domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessControlListInT< InT, MaxPointsT > in
			, IsolinesTessControlListOutT< OutT > out
			, IsolinesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader entry point, for triangles domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessControlListInT< InT, MaxPointsT > in
			, TrianglesTessControlListOutT< OutT > out
			, TrianglesTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation control shader entry point, for quads domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessControlListInT< InT, MaxPointsT > in
			, QuadsTessControlListOutT< OutT > out
			, QuadsTessControlMainFuncT< InT, MaxPointsT, OutT > const & function );
		/**@}*/
#pragma endregion
		/**
		*\brief
		*	Writes a barrier() call.
		*/
		void barrier()
		{
			sdw::barrier( *this );
		}
#pragma endregion
#pragma region Tessellation Evaluation Shader
		/**
		*\name
		*	Tessellation Evaluation Shader.
		*/
		/**@{*/
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, ast::type::PatchDomain DomainT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, TessEvalMainFuncT< InT, MaxPointsT, PatchT, DomainT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for isolines domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, IsolinesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for triangles domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, TrianglesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for quads domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( uint32_t patchLocation
			, ast::type::Partitioning partitioning
			, ast::type::PrimitiveOrdering ordering
			, QuadsTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );

		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for isolines domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessEvalListInT< InT, MaxPointsT > listIn
			, IsolinesTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, IsolinesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for triangles domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessEvalListInT< InT, MaxPointsT > listIn
			, TrianglesTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, TrianglesTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**
		*\brief
		*	Implements the tessellation evaluation shader entry point, for quads domain.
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
		*	The function holding the entry point's code.
		*/
		template< template< ast::var::Flag FlagT > typename InT
			, uint32_t MaxPointsT
			, template< ast::var::Flag FlagT > typename PatchT
			, template< ast::var::Flag FlagT > typename OutT >
		void implementEntryPointT( TessEvalListInT< InT, MaxPointsT > listIn
			, QuadsTessPatchInT< PatchT > patchIn
			, TessEvalDataOutT< OutT > out
			, QuadsTessEvalMainFuncT< InT, MaxPointsT, PatchT, OutT > const & function );
		/**@}*/
#pragma endregion
	};
}

#include "TraditionalGraphicsWriter.inl"

#endif
