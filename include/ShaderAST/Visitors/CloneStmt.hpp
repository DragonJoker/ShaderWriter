/*
See LICENSE file in root folder
*/
#ifndef ___SDW_CloneStmt_H___
#define ___SDW_CloneStmt_H___
#pragma once

#include "ShaderAST/Stmt/StmtVisitor.hpp"

namespace ast
{
	/**
	*\brief
	*	Statement visitor creating a deep copy of statements, through a StmtCache and an ExprCache.
	*/
	class StmtCloner
		: public stmt::Visitor
	{
	public:
		/**
		*\brief
		*	Clones the content of a statements container.
		*\param[in] stmtCache
		*	The cache used to create the cloned statements.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[in] stmt
		*	The container to clone.
		*\return
		*	A new container holding the cloned statements.
		*/
		SDAST_API static stmt::ContainerPtr submit( stmt::StmtCache & stmtCache
			, expr::ExprCache & exprCache
			, stmt::Container const & stmt );
		/**
		*\brief
		*	Clones a statement.
		*\param[in] stmtCache
		*	The cache used to create the cloned statements.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[in] stmt
		*	The statement to clone (must not be null).
		*\return
		*	The cloned statement, \p nullptr if the cloning produced nothing.
		*/
		SDAST_API static stmt::StmtPtr submit( stmt::StmtCache & stmtCache
			, expr::ExprCache & exprCache
			, stmt::Stmt const * stmt );

	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The cache used to create the cloned statements.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[in,out] result
		*	The container receiving the cloned statements.
		*/
		SDAST_API explicit StmtCloner( stmt::StmtCache & stmtCache
			, expr::ExprCache & exprCache
			, stmt::ContainerPtr & result );
		~StmtCloner()noexcept override = default;

	protected:
		/**
		*\brief
		*	Clones an expression (the default implementation uses ExprCloner).
		*\param[in] expr
		*	The expression to clone.
		*\return
		*	The cloned expression.
		*/
		SDAST_API virtual expr::ExprPtr doSubmit( expr::Expr const & expr );
		/**
		*\brief
		*	Clones an expression, if not null.
		*\param[in] expr
		*	The expression to clone, may be null.
		*\return
		*	The cloned expression, \p nullptr if \p expr is null.
		*/
		SDAST_API expr::ExprPtr doSubmit( expr::Expr const * expr );

		/**
		*\name
		*	Statement visitors, each one clones the visited statement into the current container (or into the if/switch statement being cloned).
		*/
		/**@{*/
		/**
		*\brief
		*	Clones each statement of the container into the current container.
		*\param[in] cont
		*	The visited statement.
		*/
		SDAST_API void visitContainerStmt( stmt::Container const * cont )override;
		/**
		*\brief
		*	Adds a clone of the AccelerationStructureDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitAccelerationStructureDeclStmt( stmt::AccelerationStructureDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Break statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitBreakStmt( stmt::Break const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the BufferReferenceDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitBufferReferenceDeclStmt( stmt::BufferReferenceDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Continue statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitContinueStmt( stmt::Continue const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the ConstantBufferDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitConstantBufferDeclStmt( stmt::ConstantBufferDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Demote statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitDemoteStmt( stmt::Demote const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the TerminateInvocation statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitTerminateInvocationStmt( stmt::TerminateInvocation const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the PushConstantsBufferDecl statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitPushConstantsBufferDeclStmt( stmt::PushConstantsBufferDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Comment statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitCommentStmt( stmt::Comment const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Compound statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitCompoundStmt( stmt::Compound const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the DispatchMesh statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitDispatchMeshStmt( stmt::DispatchMesh const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the DoWhile statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitDoWhileStmt( stmt::DoWhile const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the ElseIf block, with its content, to the If statement being cloned.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitElseIfStmt( stmt::ElseIf const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Else block, with its content, to the If statement being cloned.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitElseStmt( stmt::Else const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the For statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitForStmt( stmt::For const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the FragmentLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitFragmentLayoutStmt( stmt::FragmentLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the FunctionDecl statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitFunctionDeclStmt( stmt::FunctionDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the HitAttributeVariableDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitHitAttributeVariableDeclStmt( stmt::HitAttributeVariableDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the If statement, with its content and its else-if and else blocks, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitIfStmt( stmt::If const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the ImageDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitImageDeclStmt( stmt::ImageDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the IgnoreIntersection statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitIgnoreIntersectionStmt( stmt::IgnoreIntersection const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InOutCallableDataVariableDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInOutCallableDataVariableDeclStmt( stmt::InOutCallableDataVariableDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InOutRayPayloadVariableDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInOutRayPayloadVariableDeclStmt( stmt::InOutRayPayloadVariableDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InOutVariableDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInOutVariableDeclStmt( stmt::InOutVariableDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the SpecialisationConstantDecl statement to the root container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSpecialisationConstantDeclStmt( stmt::SpecialisationConstantDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InputComputeLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInputComputeLayoutStmt( stmt::InputComputeLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InputGeometryLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInputGeometryLayoutStmt( stmt::InputGeometryLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the OutputGeometryLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitOutputGeometryLayoutStmt( stmt::OutputGeometryLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the OutputMeshLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitOutputMeshLayoutStmt( stmt::OutputMeshLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the InputTessellationEvaluationLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitInputTessellationEvaluationLayoutStmt( stmt::InputTessellationEvaluationLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the OutputTessellationControlLayout statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitOutputTessellationControlLayoutStmt( stmt::OutputTessellationControlLayout const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the PerVertexDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitPerVertexDeclStmt( stmt::PerVertexDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Return statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitReturnStmt( stmt::Return const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the SampledImageDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSampledImageDeclStmt( stmt::SampledImageDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the CombinedImageDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitCombinedImageDeclStmt( stmt::CombinedImageDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the SamplerDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSamplerDeclStmt( stmt::SamplerDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the ShaderBufferDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitShaderBufferDeclStmt( stmt::ShaderBufferDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Simple statement to the current container, if the clone of its expression is not null.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSimpleStmt( stmt::Simple const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the StructureDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitStructureDeclStmt( stmt::StructureDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the case (or default) block, with its content, to the Switch statement being cloned.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSwitchCaseStmt( stmt::SwitchCase const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the Switch statement, with its cases, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitSwitchStmt( stmt::Switch const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the TerminateRay statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitTerminateRayStmt( stmt::TerminateRay const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the VariableDecl statement to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitVariableDeclStmt( stmt::VariableDecl const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the While statement, with its content, to the current container.
		*\param[in] stmt
		*	The visited statement.
		*/
		SDAST_API void visitWhileStmt( stmt::While const * stmt )override;
		/**
		*\brief
		*	Adds a clone of the PreprocExtension statement to the current container.
		*\param[in] preproc
		*	The visited statement.
		*/
		SDAST_API void visitPreprocExtension( stmt::PreprocExtension const * preproc )override;
		/**
		*\brief
		*	Adds a clone of the PreprocVersion statement to the current container.
		*\param[in] preproc
		*	The visited statement.
		*/
		SDAST_API void visitPreprocVersion( stmt::PreprocVersion const * preproc )override;
		/**@}*/

	protected:
		/**
		*\brief
		*	The cache used to create the cloned statements.
		*/
		stmt::StmtCache & m_stmtCache;
		/**
		*\brief
		*	The cache used to create the cloned expressions.
		*/
		expr::ExprCache & m_exprCache;
		/**
		*\brief
		*	The container receiving the cloned statements.
		*/
		stmt::ContainerPtr & m_result;
		/**
		*\brief
		*	The container currently receiving the cloned statements.
		*/
		stmt::Container * m_current;
		/**
		*\brief
		*	The stack of the if statements being cloned.
		*/
		std::vector< stmt::If * > m_ifStmts;
		/**
		*\brief
		*	The stack of the switch statements being cloned.
		*/
		std::vector< stmt::Switch * > m_switchStmts;
	};
}

#endif
