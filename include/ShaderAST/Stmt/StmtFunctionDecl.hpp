/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtFunctionDecl_H___
#define ___AST_StmtFunctionDecl_H___
#pragma once

#include "StmtCompound.hpp"
#include "ShaderAST/Var/Variable.hpp"

namespace ast::stmt
{
	/**
	*\brief
	*	Function declaration flags (entry point kind, execution modes).
	*/
	enum class FunctionFlag : uint32_t
	{
		eNone = 0, //!< No flag.
		ePatchRoutine = 0x0001 << 0, //!< Tessellation control patch routine.
		eVertexEntryPoint = 0x0001 << uint32_t( EntryPoint::eVertex ), //!< Vertex shader entry point.
		eTessellationControlEntryPoint = 0x0001 << uint32_t( EntryPoint::eTessellationControl ), //!< Tessellation control shader entry point.
		eTessellationEvaluationEntryPoint = 0x0001 << uint32_t( EntryPoint::eTessellationEvaluation ), //!< Tessellation evaluation shader entry point.
		eGeometryEntryPoint = 0x0001 << uint32_t(EntryPoint::eGeometry), //!< Geometry shader entry point.
		eMeshEntryPointNV = 0x0001 << uint32_t( EntryPoint::eMeshNV ), //!< Mesh shader entry point (NV extension).
		eTaskEntryPointNV = 0x0001 << uint32_t( EntryPoint::eTaskNV ), //!< Task shader entry point (NV extension).
		eMeshEntryPoint = 0x0001 << uint32_t( EntryPoint::eMesh ), //!< Mesh shader entry point.
		eTaskEntryPoint = 0x0001 << uint32_t( EntryPoint::eTask ), //!< Task shader entry point.
		eFragmentEntryPoint = 0x0001 << uint32_t( EntryPoint::eFragment ), //!< Fragment shader entry point.
		eRayGenerationEntryPoint = 0x0001 << uint32_t( EntryPoint::eRayGeneration ), //!< Ray generation shader entry point.
		eRayAnyHitEntryPoint = 0x0001 << uint32_t( EntryPoint::eRayAnyHit ), //!< Ray any hit shader entry point.
		eRayClosestHitEntryPoint = 0x0001 << uint32_t( EntryPoint::eRayClosestHit ), //!< Ray closest hit shader entry point.
		eRayMissEntryPoint = 0x0001 << uint32_t( EntryPoint::eRayMiss ), //!< Ray miss shader entry point.
		eRayIntersectionEntryPoint = 0x0001 << uint32_t( EntryPoint::eRayIntersection ), //!< Ray intersection shader entry point.
		eCallableEntryPoint = 0x0001 << uint32_t( EntryPoint::eCallable ), //!< Callable shader entry point.
		eComputeEntryPoint = 0x0001 << uint32_t( EntryPoint::eCompute ), //!< Compute shader entry point.
		eMaximalReconvergence = 0x0001 << ( uint32_t( EntryPoint::eCompute ) + 1u ), //!< Maximal reconvergence execution mode.
		eFullQuads = 0x0001 << ( uint32_t( EntryPoint::eCompute ) + 2u ), //!< Full quads execution mode.
	};

	/**
	*\brief
	*	Function declaration statement, holding the function body.
	*/
	class FunctionDecl
		: public Compound
	{
	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] funcVar
		*	The function variable.
		*\param[in] flags
		*	A combination of FunctionFlag values.
		*/
		SDAST_API FunctionDecl( StmtCache & stmtCache
			, var::VariablePtr funcVar
			, uint32_t flags );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the function type.
		*\return
		*	The type of the function variable.
		*/
		SDAST_API type::FunctionPtr getType()const;
		/**
		*\brief
		*	Retrieves the function name.
		*\return
		*	The name of the function variable.
		*/
		SDAST_API std::string const & getName()const;

		/**
		*\brief
		*	Retrieves the function variable.
		*\return
		*	The variable.
		*/
		var::VariablePtr getFuncVar()const noexcept
		{
			return m_funcVar;
		}

		/**
		*\brief
		*	Retrieves the function flags.
		*\return
		*	A combination of FunctionFlag values.
		*/
		uint32_t getFlags()const noexcept
		{
			return m_flags;
		}

		/**
		*\brief
		*	Tells if the function is a compute shader entry point.
		*\return
		*	\p true if FunctionFlag::eComputeEntryPoint is set.
		*/
		bool isComputeEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eComputeEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a vertex shader entry point.
		*\return
		*	\p true if FunctionFlag::eVertexEntryPoint is set.
		*/
		bool isVertexEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eVertexEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a geometry shader entry point.
		*\return
		*	\p true if FunctionFlag::eGeometryEntryPoint is set.
		*/
		bool isGeometryEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eGeometryEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a tessellation control shader entry point.
		*\return
		*	\p true if FunctionFlag::eTessellationControlEntryPoint is set.
		*/
		bool isTessellationControlEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eTessellationControlEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a tessellation evaluation shader entry point.
		*\return
		*	\p true if FunctionFlag::eTessellationEvaluationEntryPoint is set.
		*/
		bool isTessellationEvaluationEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eTessellationEvaluationEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a mesh shader entry point (NV extension).
		*\return
		*	\p true if FunctionFlag::eMeshEntryPointNV is set.
		*/
		bool isMeshEntryPointNV()const noexcept
		{
			return hasFlag( FunctionFlag::eMeshEntryPointNV );
		}

		/**
		*\brief
		*	Tells if the function is a task shader entry point (NV extension).
		*\return
		*	\p true if FunctionFlag::eTaskEntryPointNV is set.
		*/
		bool isTaskEntryPointNV()const noexcept
		{
			return hasFlag( FunctionFlag::eTaskEntryPointNV );
		}

		/**
		*\brief
		*	Tells if the function is a mesh shader entry point.
		*\return
		*	\p true if FunctionFlag::eMeshEntryPoint is set.
		*/
		bool isMeshEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eMeshEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a task shader entry point.
		*\return
		*	\p true if FunctionFlag::eTaskEntryPoint is set.
		*/
		bool isTaskEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eTaskEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a fragment shader entry point.
		*\return
		*	\p true if FunctionFlag::eFragmentEntryPoint is set.
		*/
		bool isFragmentEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eFragmentEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a graphics pipeline entry point (vertex, tessellation, geometry, mesh, task or fragment).
		*\return
		*	\p true if it is a graphics entry point.
		*/
		bool isGraphicsEntryPoint()const noexcept
		{
			return isVertexEntryPoint()
				|| isGeometryEntryPoint()
				|| isTessellationControlEntryPoint()
				|| isTessellationEvaluationEntryPoint()
				|| isMeshEntryPointNV()
				|| isTaskEntryPointNV()
				|| isMeshEntryPoint()
				|| isTaskEntryPoint()
				|| isFragmentEntryPoint();
		}

		/**
		*\brief
		*	Tells if the function is a callable shader entry point.
		*\return
		*	\p true if FunctionFlag::eCallableEntryPoint is set.
		*/
		bool isCallableEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eCallableEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray any hit shader entry point.
		*\return
		*	\p true if FunctionFlag::eRayAnyHitEntryPoint is set.
		*/
		bool isRayAnyHitEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eRayAnyHitEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray closest hit shader entry point.
		*\return
		*	\p true if FunctionFlag::eRayClosestHitEntryPoint is set.
		*/
		bool isRayClosestHitEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eRayClosestHitEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray generation shader entry point.
		*\return
		*	\p true if FunctionFlag::eRayGenerationEntryPoint is set.
		*/
		bool isRayGenerationEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eRayGenerationEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray intersection shader entry point.
		*\return
		*	\p true if FunctionFlag::eRayIntersectionEntryPoint is set.
		*/
		bool isRayIntersectionEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eRayIntersectionEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray miss shader entry point.
		*\return
		*	\p true if FunctionFlag::eRayMissEntryPoint is set.
		*/
		bool isRayMissEntryPoint()const noexcept
		{
			return hasFlag( FunctionFlag::eRayMissEntryPoint );
		}

		/**
		*\brief
		*	Tells if the function is a ray tracing pipeline entry point (callable, any hit, closest hit, generation, intersection or miss).
		*\return
		*	\p true if it is a ray tracing entry point.
		*/
		bool isRayTraceEntryPoint()const noexcept
		{
			return isCallableEntryPoint()
				|| isRayAnyHitEntryPoint()
				|| isRayClosestHitEntryPoint()
				|| isRayGenerationEntryPoint()
				|| isRayIntersectionEntryPoint()
				|| isRayMissEntryPoint();
		}

		/**
		*\brief
		*	Tells if the function is a shader entry point (compute, graphics or ray tracing).
		*\return
		*	\p true if it is an entry point.
		*/
		bool isEntryPoint()const noexcept
		{
			return isComputeEntryPoint()
				|| isGraphicsEntryPoint()
				|| isRayTraceEntryPoint();
		}

		/**
		*\brief
		*	Tells if the function is a tessellation control patch routine.
		*\return
		*	\p true if FunctionFlag::ePatchRoutine is set.
		*/
		bool isPatchRoutine()const noexcept
		{
			return hasFlag( FunctionFlag::ePatchRoutine );
		}

		/**
		*\brief
		*	Tells if the maximal reconvergence execution mode is requested.
		*\return
		*	\p true if FunctionFlag::eMaximalReconvergence is set.
		*/
		bool hasMaximalReconvergence()const
		{
			return hasFlag( FunctionFlag::eMaximalReconvergence );
		}

		/**
		*\brief
		*	Tells if the full quads execution mode is requested.
		*\return
		*	\p true if FunctionFlag::eFullQuads is set.
		*/
		bool hasFullQuads()const
		{
			return hasFlag( FunctionFlag::eFullQuads );
		}

	private:
		bool hasFlag( FunctionFlag flag )const noexcept
		{
			return flag == FunctionFlag::eNone
				? false
				: FunctionFlag( m_flags & uint32_t( flag ) ) == flag;
		}

	private:
		var::VariablePtr m_funcVar;
		uint32_t m_flags;
	};

	/**
	*\brief
	*	Combines two function flags.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The combined flags, as an integer.
	*/
	inline uint32_t operator|( FunctionFlag const lhs
		, FunctionFlag const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}

	/**
	*\brief
	*	Adds a function flag to a flags combination.
	*\param[in] lhs
	*	The flag.
	*\param[in] rhs
	*	The flags combination.
	*\return
	*	The combined flags.
	*/
	inline uint32_t operator|( FunctionFlag const lhs
		, uint32_t const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}

	/**
	*\brief
	*	Adds a function flag to a flags combination.
	*\param[in] lhs
	*	The flags combination.
	*\param[in] rhs
	*	The flag.
	*\return
	*	The combined flags.
	*/
	inline uint32_t operator|( uint32_t const lhs
		, FunctionFlag const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}
}

#endif
