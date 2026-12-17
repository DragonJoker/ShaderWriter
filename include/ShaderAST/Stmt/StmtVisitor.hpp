/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtVisitor_H___
#define ___AST_StmtVisitor_H___
#pragma once

#include "PreprocExtension.hpp"
#include "PreprocVersion.hpp"
#include "StmtAccelerationStructureDecl.hpp"
#include "StmtBreak.hpp"
#include "StmtBufferReferenceDecl.hpp"
#include "StmtComment.hpp"
#include "StmtCompound.hpp"
#include "StmtContainer.hpp"
#include "StmtContinue.hpp"
#include "StmtConstantBufferDecl.hpp"
#include "StmtDemote.hpp"
#include "StmtDispatchMesh.hpp"
#include "StmtDoWhile.hpp"
#include "StmtElse.hpp"
#include "StmtElseIf.hpp"
#include "StmtFor.hpp"
#include "StmtFragmentLayout.hpp"
#include "StmtFunctionDecl.hpp"
#include "StmtHitAttributeVariableDecl.hpp"
#include "StmtIf.hpp"
#include "StmtImageDecl.hpp"
#include "StmtIgnoreIntersection.hpp"
#include "StmtInOutCallableDataVariableDecl.hpp"
#include "StmtInOutRayPayloadVariableDecl.hpp"
#include "StmtInOutVariableDecl.hpp"
#include "StmtInputComputeLayout.hpp"
#include "StmtInputGeometryLayout.hpp"
#include "StmtInputTessellationEvaluationLayout.hpp"
#include "StmtOutputGeometryLayout.hpp"
#include "StmtOutputMeshLayout.hpp"
#include "StmtOutputTessellationControlLayout.hpp"
#include "StmtPerVertexDecl.hpp"
#include "StmtPushConstantsBufferDecl.hpp"
#include "StmtReturn.hpp"
#include "StmtSampledImageDecl.hpp"
#include "StmtCombinedImageDecl.hpp"
#include "StmtSamplerDecl.hpp"
#include "StmtShaderBufferDecl.hpp"
#include "StmtSimple.hpp"
#include "StmtSpecialisationConstantDecl.hpp"
#include "StmtStructureDecl.hpp"
#include "StmtSwitchCase.hpp"
#include "StmtSwitch.hpp"
#include "StmtTerminateInvocation.hpp"
#include "StmtTerminateRay.hpp"
#include "StmtVariableDecl.hpp"
#include "StmtWhile.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Statement visitor interface, one visit function per statement class.
	*/
	class Visitor
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*/
		Visitor()noexcept = default;

	public:
		/**
		*\brief
		*	Destructor.
		*/
		virtual ~Visitor()noexcept = default;

		/**
		*\brief
		*	Visits an AccelerationStructureDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitAccelerationStructureDeclStmt( AccelerationStructureDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Break statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitBreakStmt( Break const * stmt ) = 0;
		/**
		*\brief
		*	Visits a BufferReferenceDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitBufferReferenceDeclStmt( BufferReferenceDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Comment statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitCommentStmt( Comment const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Compound statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitCompoundStmt( Compound const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Container statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitContainerStmt( Container const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Continue statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitContinueStmt( Continue const * stmt ) = 0;
		/**
		*\brief
		*	Visits a ConstantBufferDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitConstantBufferDeclStmt( ConstantBufferDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Demote statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitDemoteStmt( Demote const * stmt ) = 0;
		/**
		*\brief
		*	Visits a DispatchMesh statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitDispatchMeshStmt( DispatchMesh const * stmt ) = 0;
		/**
		*\brief
		*	Visits a TerminateInvocation statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitTerminateInvocationStmt( TerminateInvocation const * stmt ) = 0;
		/**
		*\brief
		*	Visits a DoWhile statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitDoWhileStmt( DoWhile const * stmt ) = 0;
		/**
		*\brief
		*	Visits an ElseIf statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitElseIfStmt( ElseIf const * stmt ) = 0;
		/**
		*\brief
		*	Visits an Else statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitElseStmt( Else const * stmt ) = 0;
		/**
		*\brief
		*	Visits a For statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitForStmt( For const * stmt ) = 0;
		/**
		*\brief
		*	Visits a FragmentLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitFragmentLayoutStmt( FragmentLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits a FunctionDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitFunctionDeclStmt( FunctionDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a HitAttributeVariableDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitHitAttributeVariableDeclStmt( HitAttributeVariableDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits an If statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitIfStmt( If const * stmt ) = 0;
		/**
		*\brief
		*	Visits an ImageDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitImageDeclStmt( ImageDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits an IgnoreIntersection statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitIgnoreIntersectionStmt( IgnoreIntersection const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InOutCallableDataVariableDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInOutCallableDataVariableDeclStmt( InOutCallableDataVariableDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InOutRayPayloadVariableDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInOutRayPayloadVariableDeclStmt( InOutRayPayloadVariableDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InOutVariableDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInOutVariableDeclStmt( InOutVariableDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InputComputeLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInputComputeLayoutStmt( InputComputeLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InputGeometryLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInputGeometryLayoutStmt( InputGeometryLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits an InputTessellationEvaluationLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitInputTessellationEvaluationLayoutStmt( InputTessellationEvaluationLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits an OutputGeometryLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitOutputGeometryLayoutStmt( OutputGeometryLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits an OutputMeshLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitOutputMeshLayoutStmt( OutputMeshLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits an OutputTessellationControlLayout statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitOutputTessellationControlLayoutStmt( OutputTessellationControlLayout const * stmt ) = 0;
		/**
		*\brief
		*	Visits a PerVertexDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitPerVertexDeclStmt( PerVertexDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a PushConstantsBufferDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitPushConstantsBufferDeclStmt( PushConstantsBufferDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Return statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitReturnStmt( Return const * stmt ) = 0;
		/**
		*\brief
		*	Visits a CombinedImageDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitCombinedImageDeclStmt( CombinedImageDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a SampledImageDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSampledImageDeclStmt( SampledImageDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a SamplerDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSamplerDeclStmt( SamplerDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a ShaderBufferDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitShaderBufferDeclStmt( ShaderBufferDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Simple statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSimpleStmt( Simple const * stmt ) = 0;
		/**
		*\brief
		*	Visits a SpecialisationConstantDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSpecialisationConstantDeclStmt( SpecialisationConstantDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a StructureDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitStructureDeclStmt( StructureDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a SwitchCase statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSwitchCaseStmt( SwitchCase const * stmt ) = 0;
		/**
		*\brief
		*	Visits a Switch statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitSwitchStmt( Switch const * stmt ) = 0;
		/**
		*\brief
		*	Visits a TerminateRay statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitTerminateRayStmt( TerminateRay const * stmt ) = 0;
		/**
		*\brief
		*	Visits a VariableDecl statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitVariableDeclStmt( VariableDecl const * stmt ) = 0;
		/**
		*\brief
		*	Visits a While statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitWhileStmt( While const * stmt ) = 0;
		/**
		*\brief
		*	Visits a PreprocExtension statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitPreprocExtension( PreprocExtension const * stmt ) = 0;
		/**
		*\brief
		*	Visits a PreprocVersion statement.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API virtual void visitPreprocVersion( PreprocVersion const * stmt ) = 0;
	};

	/**
	*\brief
	*	Statement visitor with empty default implementations.
	*	Leaf statements are ignored, compound statements visit their sub-statements,
	*	and If statements also visit their else-if and else blocks.
	*/
	class SimpleVisitor
		: public Visitor
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*/
		SimpleVisitor()noexcept = default;

	public:
		/**
		*\brief
		*	Destructor.
		*/
		~SimpleVisitor()noexcept override = default;

		/**
		*\name
		*	Statements visit functions.
		*/
		/**@{*/
		/**
		*\brief
		*	Visits an AccelerationStructureDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitAccelerationStructureDeclStmt( AccelerationStructureDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a Break statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitBreakStmt( Break const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a BufferReferenceDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitBufferReferenceDeclStmt( BufferReferenceDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a Comment statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitCommentStmt( Comment const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a Compound statement, visiting its content through visitContainerStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitCompoundStmt( Compound const * stmt )override
		{
			visitContainerStmt( stmt );
		}

		/**
		*\brief
		*	Visits a Container statement, making each of its sub-statements accept this visitor.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitContainerStmt( Container const * stmt )override
		{
			for ( auto & subStmt : *stmt )
			{
				subStmt->accept( this );
			}
		}

		/**
		*\brief
		*	Visits a Continue statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitContinueStmt( Continue const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a ConstantBufferDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitConstantBufferDeclStmt( ConstantBufferDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a Demote statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitDemoteStmt( Demote const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a DispatchMesh statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitDispatchMeshStmt( DispatchMesh const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a TerminateInvocation statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitTerminateInvocationStmt( TerminateInvocation const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a DoWhile statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitDoWhileStmt( DoWhile const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits an ElseIf statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitElseIfStmt( ElseIf const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits an Else statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitElseStmt( Else const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a For statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitForStmt( For const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a FragmentLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitFragmentLayoutStmt( FragmentLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a FunctionDecl statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitFunctionDeclStmt( FunctionDecl const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a HitAttributeVariableDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitHitAttributeVariableDeclStmt( HitAttributeVariableDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an If statement: visits its content through visitCompoundStmt, then makes its else-if and else blocks accept this visitor.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitIfStmt( If const * stmt )override
		{
			visitCompoundStmt( stmt );

			for ( auto & elseIf : stmt->getElseIfList() )
			{
				elseIf->accept( this );
			}

			if ( stmt->getElse() )
			{
				stmt->getElse()->accept( this );
			}
		}

		/**
		*\brief
		*	Visits an ImageDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitImageDeclStmt( ImageDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an IgnoreIntersection statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitIgnoreIntersectionStmt( IgnoreIntersection const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InOutCallableDataVariableDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInOutCallableDataVariableDeclStmt( InOutCallableDataVariableDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InOutRayPayloadVariableDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInOutRayPayloadVariableDeclStmt( InOutRayPayloadVariableDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InOutVariableDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInOutVariableDeclStmt( InOutVariableDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InputComputeLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInputComputeLayoutStmt( InputComputeLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InputGeometryLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInputGeometryLayoutStmt( InputGeometryLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an InputTessellationEvaluationLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitInputTessellationEvaluationLayoutStmt( InputTessellationEvaluationLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an OutputGeometryLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitOutputGeometryLayoutStmt( OutputGeometryLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an OutputMeshLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitOutputMeshLayoutStmt( OutputMeshLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits an OutputTessellationControlLayout statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitOutputTessellationControlLayoutStmt( OutputTessellationControlLayout const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a PerVertexDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitPerVertexDeclStmt( PerVertexDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a PushConstantsBufferDecl statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitPushConstantsBufferDeclStmt( PushConstantsBufferDecl const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a Return statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitReturnStmt( Return const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a CombinedImageDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitCombinedImageDeclStmt( CombinedImageDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a SampledImageDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSampledImageDeclStmt( SampledImageDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a SamplerDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSamplerDeclStmt( SamplerDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a ShaderBufferDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitShaderBufferDeclStmt( ShaderBufferDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a Simple statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSimpleStmt( Simple const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a SpecialisationConstantDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSpecialisationConstantDeclStmt( SpecialisationConstantDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a StructureDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitStructureDeclStmt( StructureDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a SwitchCase statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSwitchCaseStmt( SwitchCase const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a Switch statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitSwitchStmt( Switch const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a TerminateRay statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitTerminateRayStmt( TerminateRay const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a VariableDecl statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitVariableDeclStmt( VariableDecl const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a While statement, visiting its content through visitCompoundStmt.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitWhileStmt( While const * stmt )override
		{
			visitCompoundStmt( stmt );
		}

		/**
		*\brief
		*	Visits a PreprocExtension statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitPreprocExtension( PreprocExtension const * stmt )override
		{
		}

		/**
		*\brief
		*	Visits a PreprocVersion statement, does nothing.
		*\param[in] stmt
		*	The visited statement.
		*/
		void visitPreprocVersion( PreprocVersion const * stmt )override
		{
		}
		/**@}*/
	};
}

#endif
