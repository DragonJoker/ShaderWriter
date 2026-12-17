/*
See LICENSE file in root folder
*/
#ifndef ___AST_Stmt_H___
#define ___AST_Stmt_H___
#pragma once

#include "ShaderAST/ShaderASTPrerequisites.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	The statement kinds, one per concrete statement class.
	*/
	enum class Kind
		: uint8_t
	{
		eSimple,
		eContainer,
		eCompound,
		eComment,
		eVariableDecl,
		ePerVertexDecl,
		eInOutVariableDecl,
		eSpecialisationConstantDecl,
		eConstantBufferDecl,
		ePushConstantsBufferDecl,
		eShaderBufferDecl,
		eSamplerDecl,
		eImageDecl,
		eSampledImageDecl,
		eCombinedImageDecl,
		eFunctionDecl,
		eStructureDecl,
		eIf,
		eElse,
		eElseIf,
		eWhile,
		eFor,
		eDoWhile,
		eSwitch,
		eSwitchCase,
		eReturn,
		eBreak,
		eContinue,
		eDemote,
		eTerminateInvocation,
		eInputGeometryLayout,
		eOutputGeometryLayout,
		eInputComputeLayout,
		eOutputMeshLayout,
		eFragmentLayout,
		eOutputTessellationControlLayout,
		eInputTessellationEvaluationLayout,
		eAccelerationStructureDecl,
		eInOutRayPayloadVariableDecl,
		eHitAttributeVariableDecl,
		eInOutCallableDataVariableDecl,
		eBufferReferenceDecl,
		eTerminateRay,
		eIgnoreIntersection,
		eDispatchMesh,
		ePreprocExtension,
		ePreprocVersion,
	};

	/**
	*\brief
	*	Base class for all statements.
	*/
	class Stmt
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] size
		*	The size of the concrete statement object, used to release its memory.
		*\param[in] kind
		*	The statement kind.
		*/
		SDAST_API explicit Stmt( StmtCache & stmtCache
			, size_t size
			, Kind kind );
		/**
		*\brief
		*	Destructor.
		*/
		virtual ~Stmt()noexcept = default;

		/**
		*\brief
		*	Dispatches this statement to the matching function of the given visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API virtual void accept( VisitorPtr vis )const = 0;

		/**
		*\brief
		*	Retrieves the statement kind.
		*\return
		*	The kind.
		*/
		Kind getKind()const
		{
			return m_kind;
		}

		/**
		*\brief
		*	Retrieves the statement cache that owns this statement.
		*\return
		*	The statement cache.
		*/
		StmtCache & getStmtCache()const noexcept
		{
			return m_stmtCache;
		}

	private:
		friend class StmtCache;

		size_t getSize()const noexcept
		{
			return m_size;
		}

	private:
		StmtCache & m_stmtCache;
		size_t m_size;
		Kind m_kind;
	};
}

#endif
