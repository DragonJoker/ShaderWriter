/*
See LICENSE file in root folder
*/
#include "ShaderAST/Visitors/Hash.hpp"

#include "ShaderAST/ShaderLog.hpp"
#include "ShaderAST/ShaderStlTypes.hpp"
#include "ShaderAST/Stmt/StmtCache.hpp"
#include "ShaderAST/Visitors/CloneExpr.hpp"
#include "ShaderAST/Visitors/CloneStmt.hpp"
#include "ShaderAST/Visitors/GetExprName.hpp"
#include "ShaderAST/Visitors/SimplifyStatements.hpp"

#include <algorithm>

namespace ast
{
	namespace hash
	{
		static size_t getHash( type::Type const & type )
		{
			return type.getTypesCache().getTypeHash( type );
		}

		static size_t getHash( var::Variable const & var )
		{
			size_t result{};
			type::hashCombineT( result, var.getFlags() );
			type::hashCombineT( result, var.getBuiltin() );
			type::hashCombineT( result, var.getId() );
			hashCombine( result, getHash( *var.getType() ) );
			return result;
		}

		class ExprVisitor
			: public expr::SimpleVisitor
		{
		public:
			static size_t submit( expr::Expr const & expr )
			{
				size_t result{ size_t( expr.getKind() ) };
				type::hashCombineT( result, expr.getFlags() );
				hashCombine( result, getHash( *expr.getType() ) );

				ExprVisitor vis{ result };
				expr.accept( &vis );
				return result;
			}

		private:
			explicit ExprVisitor( size_t & result )
				: m_result{ result }
			{
			}

		protected:
			void visitUnaryExpr( ast::expr::Unary const * expr )override
			{
				hashCombine( m_result, submit( *expr->getOperand() ) );
			}

			void visitBinaryExpr( ast::expr::Binary const * expr )override
			{
				hashCombine( m_result, submit( *expr->getLHS() ) );
				hashCombine( m_result, submit( *expr->getRHS() ) );
			}

			void visitAggrInitExpr( ast::expr::AggrInit const * expr )override
			{
				if ( expr->hasIdentifier() )
					hashCombine( m_result, submit( expr->getIdentifier() ) );
				for ( auto & init : expr->getInitialisers() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitCompositeConstructExpr( ast::expr::CompositeConstruct const * expr )override
			{
				type::hashCombineT( m_result, expr->getComposite() );
				type::hashCombineT( m_result, expr->getComponent() );
				for ( auto & init : expr->getArgList() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitFnCallExpr( ast::expr::FnCall const * expr )override
			{
				if ( auto instance = expr->getInstance() )
					hashCombine( m_result, submit( *instance ) );
				if ( auto fn = expr->getFn() )
					hashCombine( m_result, submit( *fn ) );
				for ( auto & init : expr->getArgList() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitIdentifierExpr( ast::expr::Identifier const * expr )override
			{
				hashCombine( m_result, getHash( *expr->getVariable() ) );
			}

			void visitImageAccessCallExpr( ast::expr::StorageImageAccessCall const * expr )override
			{
				type::hashCombineT( m_result, expr->getImageAccess() );
				for ( auto & init : expr->getArgList() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitInitExpr( ast::expr::Init const * expr )override
			{
				if ( expr->hasIdentifier() )
					hashCombine( m_result, submit( expr->getIdentifier() ) );
				if ( auto init = expr->getInitialiser() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitIntrinsicCallExpr( ast::expr::IntrinsicCall const * expr )override
			{
				type::hashCombineT( m_result, expr->getIntrinsic() );
				for ( auto & init : expr->getArgList() )
					hashCombine( m_result, submit( *init ) );
			}

			void visitLiteralExpr( ast::expr::Literal const * expr )override
			{
				type::hashCombineT( m_result, expr->getLiteralType() );
				switch ( expr->getLiteralType() )
				{
				case expr::LiteralType::eBool:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eBool >() );
					break;
				case expr::LiteralType::eInt8:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eInt8 >() );
					break;
				case expr::LiteralType::eInt16:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eInt16 >() );
					break;
				case expr::LiteralType::eInt32:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eInt32 >() );
					break;
				case expr::LiteralType::eInt64:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eInt64 >() );
					break;
				case expr::LiteralType::eUInt8:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eUInt8 >() );
					break;
				case expr::LiteralType::eUInt16:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eUInt16 >() );
					break;
				case expr::LiteralType::eUInt32:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eUInt32 >() );
					break;
				case expr::LiteralType::eUInt64:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eUInt64 >() );
					break;
				case expr::LiteralType::eFloat:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eFloat >() );
					break;
				case expr::LiteralType::eDouble:
					type::hashCombineT( m_result, expr->getValue< expr::LiteralType::eDouble >() );
					break;
				default:
					AST_Exception( "Unexpected literal type" );
				}
			}

			void visitMbrSelectExpr( ast::expr::MbrSelect const * expr )override
			{
				hashCombine( m_result, submit( *expr->getOuterExpr() ) );
				type::hashCombineT( m_result, expr->getMemberIndex() );
				type::hashCombineT( m_result, expr->getMemberFlags() );
			}

			void visitQuestionExpr( ast::expr::Question const * expr )override
			{
				hashCombine( m_result, submit( *expr->getCtrlExpr() ) );
				hashCombine( m_result, submit( *expr->getTrueExpr() ) );
				hashCombine( m_result, submit( *expr->getFalseExpr() ) );
			}

			void visitStreamAppendExpr( ast::expr::StreamAppend const * expr )override
			{
				hashCombine( m_result, submit( *expr->getOperand() ) );
			}

			void visitSwitchCaseExpr( ast::expr::SwitchCase const * expr )override
			{
				hashCombine( m_result, submit( *expr->getLabel() ) );
			}

			void visitSwitchTestExpr( ast::expr::SwitchTest const * expr )override
			{
				hashCombine( m_result, submit( *expr->getValue() ) );
			}

			void visitSwizzleExpr( ast::expr::Swizzle const * expr )override
			{
				hashCombine( m_result, submit( *expr->getOuterExpr() ) );
				type::hashCombineT( m_result, expr->getSwizzle().getValue() );
			}

			void visitCombinedImageAccessCallExpr( ast::expr::CombinedImageAccessCall const * expr )override
			{
				type::hashCombineT( m_result, expr->getCombinedImageAccess() );
				for ( auto & init : expr->getArgList() )
					hashCombine( m_result, submit( *init ) );
			}


		private:
			size_t & m_result;
		};

		class StmtVisitor
			: public stmt::Visitor
		{
		public:
			static size_t submit( stmt::Stmt const & stmt )
			{
				size_t result{ size_t( stmt.getKind() ) };
				StmtVisitor vis{ result };
				stmt.accept( &vis );
				return result;
			}

		private:
			explicit StmtVisitor( size_t & result )
				: stmt::Visitor{}
				, m_result{ result }
			{
			}

		protected:
			size_t doSubmit( expr::Expr const & expr )const
			{
				return ExprVisitor::submit( expr );
			}

			void visitAccelerationStructureDeclStmt( stmt::AccelerationStructureDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitBreakStmt( stmt::Break const * stmt )override
			{
				type::hashCombineT( m_result, stmt->isSwitchCaseBreak() );
			}

			void visitBufferReferenceDeclStmt( stmt::BufferReferenceDecl const * stmt )override
			{
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitCommentStmt( stmt::Comment const * stmt )override
			{
			}

			void visitCompoundStmt( stmt::Compound const * stmt )override
			{
				visitContainerStmt( stmt );
			}

			void visitContainerStmt( stmt::Container const * stmt )override
			{
				for ( auto & inner : *stmt )
					hashCombine( m_result, submit( *inner ) );
			}

			void visitContinueStmt( stmt::Continue const * stmt )override
			{
			}

			void visitConstantBufferDeclStmt( stmt::ConstantBufferDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				type::hashCombineT( m_result, stmt->getMemoryLayout() );
				type::hashCombineT( m_result, stmt->getInstanceName() );
				type::hashCombineT( m_result, getHash( *stmt->getVariable() ) );
				type::hashCombineT( m_result, getHash( *stmt->getBuffer() ) );
				type::hashCombineT( m_result, getHash( *stmt->getInstanceType() ) );
			}

			void visitDemoteStmt( stmt::Demote const * stmt )override
			{
			}

			void visitDispatchMeshStmt( stmt::DispatchMesh const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getNumGroupsX() ) );
				hashCombine( m_result, doSubmit( *stmt->getNumGroupsY() ) );
				hashCombine( m_result, doSubmit( *stmt->getNumGroupsZ() ) );
				hashCombine( m_result, doSubmit( *stmt->getPayload() ) );
			}

			void visitTerminateInvocationStmt( stmt::TerminateInvocation const * stmt )override
			{
			}

			void visitDoWhileStmt( stmt::DoWhile const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getCtrlExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitElseIfStmt( stmt::ElseIf const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getCtrlExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitElseStmt( stmt::Else const * stmt )override
			{
				visitContainerStmt( stmt );
			}

			void visitForStmt( stmt::For const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getInitExpr() ) );
				hashCombine( m_result, doSubmit( *stmt->getCtrlExpr() ) );
				hashCombine( m_result, doSubmit( *stmt->getIncrExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitFragmentLayoutStmt( stmt::FragmentLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getFragmentCenter() );
				type::hashCombineT( m_result, stmt->getFragmentOrigin() );
				type::hashCombineT( m_result, stmt->getOrdering() );
			}

			void visitFunctionDeclStmt( stmt::FunctionDecl const * stmt )override
			{
				hashCombine( m_result, getHash( *stmt->getFuncVar() ) );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitHitAttributeVariableDeclStmt( stmt::HitAttributeVariableDecl const * stmt )override
			{
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitIfStmt( stmt::If const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getCtrlExpr() ) );
				visitContainerStmt( stmt );
				for ( auto const & elseIf : stmt->getElseIfList() )
					hashCombine( m_result, submit( *elseIf ) );
				if ( auto elseStmt = stmt->getElse() )
					hashCombine( m_result, submit( *elseStmt ) );
			}

			void visitImageDeclStmt( stmt::ImageDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitIgnoreIntersectionStmt( stmt::IgnoreIntersection const * stmt )override
			{
			}

			void visitInOutCallableDataVariableDeclStmt( stmt::InOutCallableDataVariableDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLocation() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitInOutRayPayloadVariableDeclStmt( stmt::InOutRayPayloadVariableDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLocation() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitInOutVariableDeclStmt( stmt::InOutVariableDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLocation() );
				type::hashCombineT( m_result, stmt->getStreamIndex() );
				type::hashCombineT( m_result, stmt->getBlendIndex() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitInputComputeLayoutStmt( stmt::InputComputeLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getWorkGroupsX() );
				type::hashCombineT( m_result, stmt->getWorkGroupsY() );
				type::hashCombineT( m_result, stmt->getWorkGroupsZ() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitInputGeometryLayoutStmt( stmt::InputGeometryLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLayout() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitInputTessellationEvaluationLayoutStmt( stmt::InputTessellationEvaluationLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getDomain() );
				type::hashCombineT( m_result, stmt->getPartitioning() );
				type::hashCombineT( m_result, stmt->getPrimitiveOrdering() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitOutputGeometryLayoutStmt( stmt::OutputGeometryLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLayout() );
				type::hashCombineT( m_result, stmt->getPrimCount() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitOutputMeshLayoutStmt( stmt::OutputMeshLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getTopology() );
				type::hashCombineT( m_result, stmt->getMaxVertices() );
				type::hashCombineT( m_result, stmt->getMaxPrimitives() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitOutputTessellationControlLayoutStmt( stmt::OutputTessellationControlLayout const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getTopology() );
				type::hashCombineT( m_result, stmt->getDomain() );
				type::hashCombineT( m_result, stmt->getPartitioning() );
				type::hashCombineT( m_result, stmt->getPrimitiveOrdering() );
				type::hashCombineT( m_result, stmt->getOutputVertices() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitPerVertexDeclStmt( stmt::PerVertexDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getSource() );
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitPushConstantsBufferDeclStmt( stmt::PushConstantsBufferDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getMemoryLayout() );
				type::hashCombineT( m_result, stmt->getName() );
				visitContainerStmt( stmt );
			}

			void visitReturnStmt( stmt::Return const * stmt )override
			{
				if ( auto returnExpr = stmt->getExpr() )
					hashCombine( m_result, doSubmit( *returnExpr ) );
			}

			void visitCombinedImageDeclStmt( stmt::CombinedImageDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitSampledImageDeclStmt( stmt::SampledImageDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitSamplerDeclStmt( stmt::SamplerDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitShaderBufferDeclStmt( stmt::ShaderBufferDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getBindingPoint() );
				type::hashCombineT( m_result, stmt->getDescriptorSet() );
				type::hashCombineT( m_result, stmt->getMemoryLayout() );
				type::hashCombineT( m_result, stmt->getArraySize() );
				type::hashCombineT( m_result, stmt->getInstanceName() );
				type::hashCombineT( m_result, getHash( *stmt->getVariable() ) );
				type::hashCombineT( m_result, getHash( *stmt->getBuffer() ) );
				type::hashCombineT( m_result, getHash( *stmt->getInstanceType() ) );
			}

			void visitSimpleStmt( stmt::Simple const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getExpr() ) );
			}

			void visitSpecialisationConstantDeclStmt( stmt::SpecialisationConstantDecl const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getLocation() );
				hashCombine( m_result, doSubmit( *stmt->getValue() ) );
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitStructureDeclStmt( stmt::StructureDecl const * stmt )override
			{
				hashCombine( m_result, getHash( *stmt->getType() ) );
			}

			void visitSwitchCaseStmt( stmt::SwitchCase const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getCaseExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitSwitchStmt( stmt::Switch const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getTestExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitTerminateRayStmt( stmt::TerminateRay const * stmt )override
			{
			}

			void visitVariableDeclStmt( stmt::VariableDecl const * stmt )override
			{
				hashCombine( m_result, getHash( *stmt->getVariable() ) );
			}

			void visitWhileStmt( stmt::While const * stmt )override
			{
				hashCombine( m_result, doSubmit( *stmt->getCtrlExpr() ) );
				visitContainerStmt( stmt );
			}

			void visitPreprocExtension( stmt::PreprocExtension const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getName() );
				type::hashCombineT( m_result, stmt->getStatus() );
			}

			void visitPreprocVersion( stmt::PreprocVersion const * stmt )override
			{
				type::hashCombineT( m_result, stmt->getName() );
			}

		private:
			size_t & m_result;
		};
	}

	size_t getHash( stmt::Stmt const & stmt )
	{
		return hash::StmtVisitor::submit( stmt );
	}

	size_t hashCombine( size_t & lhsHash
		, size_t rhsHash )
	{
		if constexpr ( sizeof( size_t ) > 4u )
		{
			constexpr uint64_t kMul = 0x9ddfea08eb382d69ULL;
			auto seed = uint64_t( lhsHash );

			uint64_t a = ( rhsHash ^ seed ) * kMul;
			a ^= ( a >> 47 );

			uint64_t b = ( seed ^ a ) * kMul;
			b ^= ( b >> 47 );

			lhsHash = size_t( b * kMul );
			return lhsHash;
		}
		else
		{
			constexpr uint32_t kMul = 0x9e3779b9u;
			lhsHash ^= rhsHash + kMul + ( lhsHash << 6 ) + ( lhsHash >> 2 );
			return lhsHash;
		}
	}
}
