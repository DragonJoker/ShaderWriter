/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtCache_H___
#define ___AST_StmtCache_H___
#pragma once

#include "ShaderAST/ShaderAllocator.hpp"
#include "ShaderAST/Expr/ExprCache.hpp"
#include "ShaderAST/Stmt/PreprocExtension.hpp"
#include "ShaderAST/Stmt/StmtFunctionDecl.hpp"
#include "ShaderAST/Stmt/StmtPerVertexDecl.hpp"
#include "ShaderAST/Type/TypeGeometryIO.hpp"
#include "ShaderAST/Type/TypeStruct.hpp"
#include "ShaderAST/Type/TypeTessellationControlIO.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Allocates and owns the memory of the statements, through a ShaderAllocatorBlock.
	*/
	class StmtCache
	{
	private:
		StmtCache( StmtCache const & ) = delete;
		StmtCache( StmtCache && ) = delete;
		StmtCache & operator=( StmtCache const & ) = delete;
		StmtCache & operator=( StmtCache && ) = delete;

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] allocator
		*	The allocator used for the statements memory.
		*/
		SDAST_API explicit StmtCache( ShaderAllocatorBlock & allocator );
		/**
		*\brief
		*	Destructor.
		*	All statements allocated by this cache must have been released.
		*/
		SDAST_API ~StmtCache();

		/**
		*\brief
		*	Creates a preprocessor extension directive statement.
		*\param[in] name
		*	The extension name.
		*\param[in] status
		*	The extension status.
		*\return
		*	The created statement.
		*/
		SDAST_API PreprocExtensionPtr makePreprocExtension( std::string name, PreprocExtension::ExtStatus status );
		/**
		*\brief
		*	Creates a preprocessor version directive statement.
		*\param[in] name
		*	The version string.
		*\return
		*	The created statement.
		*/
		SDAST_API PreprocVersionPtr makePreprocVersion( std::string name );
		/**
		*\brief
		*	Creates an acceleration structure declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API AccelerationStructureDeclPtr makeAccelerationStructureDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates a break statement.
		*\param[in] switchCaseBreak
		*	\p true if the break ends a switch case.
		*\return
		*	The created statement.
		*/
		SDAST_API BreakPtr makeBreak( bool switchCaseBreak );
		/**
		*\brief
		*	Creates a buffer reference type declaration statement.
		*\param[in] type
		*	The buffer reference type.
		*\return
		*	The created statement.
		*/
		SDAST_API BufferReferenceDeclPtr makeBufferReferenceDecl( type::TypePtr type );
		/**
		*\brief
		*	Creates a combined image/sampler declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API CombinedImageDeclPtr makeCombinedImageDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates a comment statement.
		*\param[in] text
		*	The comment text.
		*\return
		*	The created statement.
		*/
		SDAST_API CommentPtr makeComment( std::string text );
		/**
		*\brief
		*	Creates an empty compound statement.
		*\return
		*	The created statement.
		*/
		SDAST_API CompoundPtr makeCompound();
		/**
		*\brief
		*	Creates a uniform buffer declaration statement.
		*\param[in] variable
		*	The buffer instance variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API ConstantBufferDeclPtr makeConstantBufferDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates an empty container statement.
		*\return
		*	The created statement.
		*/
		SDAST_API ContainerPtr makeContainer();
		/**
		*\brief
		*	Creates a continue statement.
		*\return
		*	The created statement.
		*/
		SDAST_API ContinuePtr makeContinue();
		/**
		*\brief
		*	Creates a demote to helper invocation statement.
		*\return
		*	The created statement.
		*/
		SDAST_API DemotePtr makeDemote();
		/**
		*\brief
		*	Creates a mesh tasks dispatch statement.
		*\param[in] numGroupsX
		*	The number of work groups on X.
		*\param[in] numGroupsY
		*	The number of work groups on Y.
		*\param[in] numGroupsZ
		*	The number of work groups on Z.
		*\param[in] payload
		*	The payload.
		*\return
		*	The created statement.
		*/
		SDAST_API DispatchMeshPtr makeDispatchMesh( expr::ExprPtr numGroupsX, expr::ExprPtr numGroupsY, expr::ExprPtr numGroupsZ, expr::ExprPtr payload );
		/**
		*\brief
		*	Creates a do-while loop statement.
		*\param[in] ctrlExpr
		*	The loop condition.
		*\return
		*	The created statement.
		*/
		SDAST_API DoWhilePtr makeDoWhile( expr::ExprPtr ctrlExpr );
		/**
		*\brief
		*	Creates an else-if block.
		*\param[in] ctrlExpr
		*	The condition.
		*\return
		*	The created statement.
		*/
		SDAST_API ElseIfPtr makeElseIf( expr::ExprPtr ctrlExpr );
		/**
		*\brief
		*	Creates an else block.
		*\return
		*	The created statement.
		*/
		SDAST_API ElsePtr makeElse();
		/**
		*\brief
		*	Creates a for loop statement.
		*\param[in] initExpr
		*	The initialisation expression.
		*\param[in] ctrlExpr
		*	The loop condition.
		*\param[in] incrExpr
		*	The increment expression.
		*\return
		*	The created statement.
		*/
		SDAST_API ForPtr makeFor( expr::ExprPtr initExpr, expr::ExprPtr ctrlExpr, expr::ExprPtr incrExpr );
		/**
		*\brief
		*	Creates a fragment shader input layout declaration.
		*\param[in] type
		*	The fragment input type.
		*\param[in] origin
		*	The fragment coordinates origin.
		*\param[in] center
		*	The fragment coordinates center.
		*\param[in] ordering
		*	The invocations ordering.
		*\return
		*	The created statement.
		*/
		SDAST_API FragmentLayoutPtr makeFragmentLayout( type::TypePtr type, FragmentOrigin origin, FragmentCenter center, InvocationOrdering ordering );
		/**
		*\brief
		*	Creates a function declaration statement.
		*\param[in] funcVar
		*	The function variable.
		*\param[in] flag
		*	The function flag.
		*\return
		*	The created statement.
		*/
		SDAST_API FunctionDeclPtr makeFunctionDecl( var::VariablePtr funcVar, FunctionFlag flag = {} );
		/**
		*\brief
		*	Creates a function declaration statement.
		*\param[in] funcVar
		*	The function variable.
		*\param[in] flags
		*	A combination of FunctionFlag values.
		*\return
		*	The created statement.
		*/
		SDAST_API FunctionDeclPtr makeFunctionDecl( var::VariablePtr funcVar, uint32_t flags );
		/**
		*\brief
		*	Creates a hit attribute variable declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\return
		*	The created statement.
		*/
		SDAST_API HitAttributeVariableDeclPtr makeHitAttributeVariableDecl( var::VariablePtr variable );
		/**
		*\brief
		*	Creates an if statement.
		*\param[in] ctrlExpr
		*	The condition.
		*\return
		*	The created statement.
		*/
		SDAST_API IfPtr makeIf( expr::ExprPtr ctrlExpr );
		/**
		*\brief
		*	Creates an ignore intersection statement.
		*\return
		*	The created statement.
		*/
		SDAST_API IgnoreIntersectionPtr makeIgnoreIntersection();
		/**
		*\brief
		*	Creates a storage image declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API ImageDeclPtr makeImageDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates a callable data variable declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutCallableDataVariableDeclPtr makeInOutCallableDataVariableDecl( var::VariablePtr variable, uint32_t location );
		/**
		*\brief
		*	Creates a ray payload variable declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutRayPayloadVariableDeclPtr makeInOutRayPayloadVariableDecl( var::VariablePtr variable, uint32_t location );
		/**
		*\brief
		*	Creates a shader input/output variable declaration statement, with stream and blend indices set to 0.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutVariableDeclPtr makeInOutVariableDecl( var::VariablePtr variable, uint32_t location );
		/**
		*\brief
		*	Creates a shader input/output variable declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\param[in] streamIndex
		*	The geometry shader output stream index.
		*\param[in] blendIndex
		*	The fragment shader output blend index.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutVariableDeclPtr makeInOutVariableDecl( var::VariablePtr variable, uint32_t location, uint32_t streamIndex, uint32_t blendIndex );
		/**
		*\brief
		*	Creates a shader input/output variable declaration statement, with a stream index and blend index set to 0.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\param[in] streamIndex
		*	The geometry shader output stream index.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutVariableDeclPtr makeInOutStreamVariableDecl( var::VariablePtr variable, uint32_t location, uint32_t streamIndex = 0u );
		/**
		*\brief
		*	Creates a shader input/output variable declaration statement, with a blend index and stream index set to 0.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The location.
		*\param[in] blendIndex
		*	The fragment shader output blend index.
		*\return
		*	The created statement.
		*/
		SDAST_API InOutVariableDeclPtr makeInOutBlendVariableDecl( var::VariablePtr variable, uint32_t location, uint32_t blendIndex = 0u );
		/**
		*\brief
		*	Creates a compute shader input layout declaration.
		*\param[in] type
		*	The compute input type.
		*\param[in] workGroupsX
		*	The work group size on X.
		*\param[in] workGroupsY
		*	The work group size on Y.
		*\param[in] workGroupsZ
		*	The work group size on Z.
		*\return
		*	The created statement.
		*/
		SDAST_API InputComputeLayoutPtr makeInputComputeLayout( type::TypePtr type, uint32_t workGroupsX, uint32_t workGroupsY, uint32_t workGroupsZ );
		/**
		*\brief
		*	Creates a geometry shader input layout declaration.
		*\param[in] type
		*	The geometry input type.
		*\param[in] layout
		*	The input primitive layout.
		*\return
		*	The created statement.
		*/
		SDAST_API InputGeometryLayoutPtr makeInputGeometryLayout( type::TypePtr type, type::InputLayout layout );
		/**
		*\brief
		*	Creates a tessellation evaluation shader input layout declaration.
		*\param[in] type
		*	The tessellation evaluation input type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] order
		*	The primitive ordering.
		*\return
		*	The created statement.
		*/
		SDAST_API InputTessellationEvaluationLayoutPtr makeInputTessellationEvaluationLayout( type::TypePtr type, type::PatchDomain domain, type::Partitioning partitioning, type::PrimitiveOrdering order );
		/**
		*\brief
		*	Creates a geometry shader output layout declaration.
		*\param[in] type
		*	The geometry output type.
		*\param[in] layout
		*	The output primitive layout.
		*\param[in] primCount
		*	The maximum number of output vertices.
		*\return
		*	The created statement.
		*/
		SDAST_API OutputGeometryLayoutPtr makeOutputGeometryLayout( type::TypePtr type, type::OutputLayout layout, uint32_t primCount );
		/**
		*\brief
		*	Creates a mesh shader output layout declaration.
		*\param[in] type
		*	The mesh output type.
		*\param[in] topology
		*	The output topology.
		*\param[in] maxVertices
		*	The maximum number of output vertices.
		*\param[in] maxPrimitives
		*	The maximum number of output primitives.
		*\return
		*	The created statement.
		*/
		SDAST_API OutputMeshLayoutPtr makeOutputMeshLayout( type::TypePtr type, type::OutputTopology topology, uint32_t maxVertices, uint32_t maxPrimitives );
		/**
		*\brief
		*	Creates a tessellation control shader output layout declaration.
		*\param[in] type
		*	The tessellation control output type.
		*\param[in] domain
		*	The patch domain.
		*\param[in] partitioning
		*	The tessellation partitioning.
		*\param[in] topology
		*	The output topology.
		*\param[in] order
		*	The primitive ordering.
		*\param[in] outputVertices
		*	The number of vertices in the output patch.
		*\return
		*	The created statement.
		*/
		SDAST_API OutputTessellationControlLayoutPtr makeOutputTessellationControlLayout( type::TypePtr type, type::PatchDomain domain, type::Partitioning partitioning, type::OutputTopology topology, type::PrimitiveOrdering order, uint32_t outputVertices );
		/**
		*\brief
		*	Creates a per-vertex builtin block declaration.
		*\param[in] source
		*	The shader stage interface.
		*\param[in] type
		*	The block type.
		*\return
		*	The created statement.
		*/
		SDAST_API PerVertexDeclPtr makePerVertexDecl( PerVertexDecl::Source source, type::TypePtr type );
		/**
		*\brief
		*	Creates an empty push constants buffer declaration.
		*\param[in] name
		*	The buffer name.
		*\param[in] layout
		*	The buffer memory layout.
		*\return
		*	The created statement.
		*/
		SDAST_API PushConstantsBufferDeclPtr makePushConstantsBufferDecl( std::string name, type::MemoryLayout layout );
		/**
		*\brief
		*	Creates a return statement without expression.
		*\return
		*	The created statement.
		*/
		SDAST_API ReturnPtr makeReturn();
		/**
		*\brief
		*	Creates a return statement.
		*\param[in] expr
		*	The returned expression.
		*\return
		*	The created statement.
		*/
		SDAST_API ReturnPtr makeReturn( expr::ExprPtr expr );
		/**
		*\brief
		*	Creates a sampled image declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API SampledImageDeclPtr makeSampledImageDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates a sampler declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API SamplerDeclPtr makeSamplerDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates a storage buffer declaration statement.
		*\param[in] variable
		*	The buffer instance variable.
		*\param[in] bindingPoint
		*	The binding point.
		*\param[in] bindingSet
		*	The descriptor set.
		*\return
		*	The created statement.
		*/
		SDAST_API ShaderBufferDeclPtr makeShaderBufferDecl( var::VariablePtr variable, uint32_t bindingPoint, uint32_t bindingSet );
		/**
		*\brief
		*	Creates an expression statement.
		*\param[in] expr
		*	The expression.
		*\return
		*	The created statement.
		*/
		SDAST_API SimplePtr makeSimple( expr::ExprPtr expr );
		/**
		*\brief
		*	Creates a specialisation constant declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\param[in] location
		*	The constant ID.
		*\param[in] value
		*	The default value.
		*\return
		*	The created statement.
		*/
		SDAST_API SpecialisationConstantDeclPtr makeSpecialisationConstantDecl( var::VariablePtr variable, uint32_t location, expr::LiteralPtr value );
		/**
		*\brief
		*	Creates a structure type declaration statement.
		*\param[in] type
		*	The structure type.
		*\return
		*	The created statement.
		*/
		SDAST_API StructureDeclPtr makeStructureDecl( type::StructPtr type );
		/**
		*\brief
		*	Creates a switch statement.
		*\param[in] testExpr
		*	The tested expression.
		*\return
		*	The created statement.
		*/
		SDAST_API SwitchPtr makeSwitch( expr::SwitchTestPtr testExpr );
		/**
		*\brief
		*	Creates a switch case block.
		*\param[in] label
		*	The case label.
		*\return
		*	The created statement.
		*/
		SDAST_API SwitchCasePtr makeSwitchCase( expr::SwitchCasePtr label );
		/**
		*\brief
		*	Creates a switch default case block.
		*\return
		*	The created statement.
		*/
		SDAST_API SwitchCasePtr makeSwitchDefault();
		/**
		*\brief
		*	Creates a terminate invocation statement.
		*\return
		*	The created statement.
		*/
		SDAST_API TerminateInvocationPtr makeTerminateInvocation();
		/**
		*\brief
		*	Creates a terminate ray statement.
		*\return
		*	The created statement.
		*/
		SDAST_API TerminateRayPtr makeTerminateRay();
		/**
		*\brief
		*	Creates a variable declaration statement.
		*\param[in] variable
		*	The declared variable.
		*\return
		*	The created statement.
		*/
		SDAST_API VariableDeclPtr makeVariableDecl( var::VariablePtr variable );
		/**
		*\brief
		*	Creates a while loop statement.
		*\param[in] ctrlExpr
		*	The loop condition.
		*\return
		*	The created statement.
		*/
		SDAST_API WhilePtr makeWhile( expr::ExprPtr ctrlExpr );

		/**
		*\brief
		*	Allocates memory from the allocator and constructs a statement in place.
		*	The statement constructor receives this cache, followed by \p params.
		*	If the constructor throws an ast::Exception, the memory is released and the exception is rethrown.
		*\tparam StmtT
		*	The statement type.
		*\tparam ParamsT
		*	The constructor parameters types.
		*\param[in] params
		*	The statement constructor parameters, after the cache.
		*\return
		*	The created statement, released through this cache.
		*/
		template< typename StmtT, typename ... ParamsT >
		std::unique_ptr< StmtT, DeleteStmt > makeStmt( ParamsT && ... params )
		{
			auto mem = m_allocator->allocate( sizeof( StmtT ) );
			++m_allocatedStmts;

			try
			{
				return std::unique_ptr< StmtT, DeleteStmt >{ new ( mem )StmtT{ *this, std::forward< ParamsT >( params )... } };
			}
			catch ( ast::Exception & )
			{
				--m_allocatedStmts;
				m_allocator->deallocate( mem, sizeof( StmtT ) );
				throw;
			}
		}

		/**
		*\brief
		*	Retrieves the allocator.
		*\return
		*	The allocator.
		*/
		ShaderAllocatorBlock & getAllocator()const
		{
			return *m_allocator;
		}

	private:
		friend struct DeleteStmt;

		void freeStmt( Stmt * stmt )noexcept;

	private:
		ShaderAllocatorBlock * m_allocator;
		int64_t m_allocatedStmts{};
	};
}

#endif
