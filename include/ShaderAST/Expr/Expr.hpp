/*
See LICENSE file in root folder
*/
#ifndef ___AST_Expr_H___
#define ___AST_Expr_H___
#pragma once

#include "ShaderAST/Type/TypeCache.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	The expression node kinds.
	*/
	enum class Kind
		: uint8_t
	{
		eCopy,
		eAdd,
		eMinus,
		eTimes,
		eDivide,
		eModulo,
		eLShift,
		eRShift,
		eBitAnd,
		eBitNot,
		eBitOr,
		eBitXor,
		eLogAnd,
		eLogNot,
		eLogOr,
		eCast,
		eInit,
		eAggrInit,
		eFnCall,
		eCompositeConstruct,
		eIntrinsicCall,
		eCombinedImageAccessCall,
		eImageAccessCall,
		eEqual,
		eGreater,
		eGreaterEqual,
		eLess,
		eLessEqual,
		eNotEqual,
		eComma,
		eIdentifier,
		eLiteral,
		eMbrSelect,
		eSwizzle,
		eSwitchTest,
		eSwitchCase,
		eQuestion,
		ePreIncrement,
		ePreDecrement,
		ePostIncrement,
		ePostDecrement,
		eUnaryMinus,
		eUnaryPlus,
		eAssign,
		eAddAssign,
		eMinusAssign,
		eTimesAssign,
		eDivideAssign,
		eModuloAssign,
		eLShiftAssign,
		eRShiftAssign,
		eAndAssign,
		eOrAssign,
		eXorAssign,
		eArrayAccess,
		eAlias,
		eStreamAppend,
	};

	/**
	*\brief
	*	The expression flags.
	*/
	enum class Flag
		: uint32_t
	{
		eNone = 0, //!< No flag.
		eConstant = 1 << 0, //!< Constant expression.
		eSpecialisationConstant = 1 << 1, //!< Specialisation constant expression.
		eImplicit = 1 << 2, //!< Implicit expression.
		eNonUniform = 1 << 3, //!< Non uniform expression.
		eDummy = 1 << 4, //!< Dummy expression (see ExprCache::makeDummyExpr).
	};

	/**
	*\brief
	*	Base class for all expression nodes.
	*/
	class Expr
	{
	private:
		Expr( Expr const & ) = delete;
		Expr & operator=( Expr const & )noexcept = delete;
		Expr( Expr && )noexcept = delete;
		Expr & operator=( Expr && ) = delete;

	public:
		/**
		*\brief
		*	Destructor.
		*/
		virtual ~Expr()noexcept = default;

		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The expressions cache.
		*\param[in] size
		*	The size of the final expression object (used by the expressions cache allocator).
		*\param[in] typesCache
		*	The types cache.
		*\param[in] type
		*	The expression type.
		*\param[in] kind
		*	The expression kind.
		*\param[in] flag
		*	The expression flags.
		*/
		SDAST_API Expr( ExprCache & exprCache
			, size_t size
			, type::TypesCache & typesCache
			, type::TypePtr type
			, Kind kind
			, Flag flag = Flag::eNone );

		/**
		*\brief
		*	Clones this expression, using its expressions cache.
		*\return
		*	The cloned expression.
		*/
		SDAST_API ExprPtr clone()const;

		/**
		*\brief
		*	Calls the visitor function matching this expression kind (does nothing for the base class).
		*\param[in] vis
		*	The visitor.
		*/
		virtual void accept( [[maybe_unused]] VisitorPtr vis )const
		{
		}

		/**
		*\brief
		*	Retrieves the expression kind.
		*\return
		*	The expression kind.
		*/
		inline Kind getKind()const noexcept
		{
			return m_kind;
		}

		/**
		*\brief
		*	Retrieves the expression flags, as a combination of Flag values.
		*\return
		*	The expression flags, as a combination of Flag values.
		*/
		inline uint32_t getFlags()const noexcept
		{
			return m_flags;
		}

		/**
		*\brief
		*	Retrieves the expressions cache that owns this expression.
		*\return
		*	The expressions cache that owns this expression.
		*/
		inline ExprCache & getExprCache()const noexcept
		{
			return *m_exprCache;
		}

		/**
		*\brief
		*	Retrieves the types cache.
		*\return
		*	The types cache.
		*/
		inline type::TypesCache & getTypesCache()const noexcept
		{
			return *m_typesCache;
		}

		/**
		*\brief
		*	Retrieves the expression type.
		*\return
		*	The expression type.
		*/
		inline type::TypePtr getType()const noexcept
		{
			return m_type;
		}

		/**
		*\brief
		*	Sets or clears a flag.
		*\param[in] flag
		*	The flag.
		*\param[in] set
		*	\p true to set the flag, \p false to clear it.
		*/
		inline void updateFlag( Flag flag, bool set = true )noexcept
		{
			if ( set )
			{
				m_flags |= uint32_t( flag );
			}
			else
			{
				m_flags &= ~uint32_t( flag );
			}
		}

		/**
		*\brief
		*	Tells if the expression has the Flag::eSpecialisationConstant flag.
		*\return
		*	\p true if the expression has the Flag::eSpecialisationConstant flag.
		*/
		inline bool isSpecialisationConstant()const noexcept
		{
			return hasFlag( Flag::eSpecialisationConstant );
		}

		/**
		*\brief
		*	Tells if the expression has the Flag::eConstant flag.
		*\return
		*	\p true if the expression has the Flag::eConstant flag.
		*/
		inline bool isConstant()const noexcept
		{
			return hasFlag( Flag::eConstant );
		}

		/**
		*\brief
		*	Tells if the expression has the Flag::eImplicit flag.
		*\return
		*	\p true if the expression has the Flag::eImplicit flag.
		*/
		inline bool isImplicit()const noexcept
		{
			return hasFlag( Flag::eImplicit );
		}

		/**
		*\brief
		*	Tells if the expression has the Flag::eNonUniform flag.
		*\return
		*	\p true if the expression has the Flag::eNonUniform flag.
		*/
		inline bool isNonUniform()const noexcept
		{
			return hasFlag( Flag::eNonUniform );
		}

		/**
		*\brief
		*	Tells if the expression has the Flag::eDummy flag.
		*\return
		*	\p true if the expression has the Flag::eDummy flag.
		*/
		inline bool isDummy()const noexcept
		{
			return hasFlag( Flag::eDummy );
		}

	private:
		friend class ExprCache;

		size_t getSize()const noexcept
		{
			return m_size;
		}

		inline bool hasFlag( Flag flag )const noexcept
		{
			return Flag( m_flags & uint32_t( flag ) ) == flag;
		}

	private:
		ExprCache * m_exprCache;
		type::TypesCache * m_typesCache;
		size_t m_size;
		Kind m_kind;
		type::TypePtr m_type{};
		uint32_t m_flags;
	};

	/**
	*\name
	*	Flag combination operators, returning the bitwise OR of both operands as an uint32_t.
	*/
	/**@{*/
	/**
	*\brief
	*	Combines two expression flags.
	*\param[in] lhs
	*	The left operand.
	*\param[in] rhs
	*	The right operand.
	*\return
	*	The bitwise OR of both flags, as an uint32_t.
	*/
	inline uint32_t operator|( Flag const lhs, Flag const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}

	/**
	*\brief
	*	Combines an expression flag with a flags mask.
	*\param[in] lhs
	*	The flag.
	*\param[in] rhs
	*	The flags mask.
	*\return
	*	The bitwise OR of both operands.
	*/
	inline uint32_t operator|( Flag const lhs, uint32_t const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}

	/**
	*\brief
	*	Combines a flags mask with an expression flag.
	*\param[in] lhs
	*	The flags mask.
	*\param[in] rhs
	*	The flag.
	*\return
	*	The bitwise OR of both operands.
	*/
	inline uint32_t operator|( uint32_t const lhs, Flag const rhs )
	{
		return uint32_t( lhs ) | uint32_t( rhs );
	}
	/**@}*/
}

#endif
