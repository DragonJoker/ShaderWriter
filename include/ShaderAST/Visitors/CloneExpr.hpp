/*
See LICENSE file in root folder
*/
#ifndef ___SDW_CloneExpr_H___
#define ___SDW_CloneExpr_H___
#pragma once

#include "ShaderAST/Expr/ExprVisitor.hpp"

namespace ast
{
	/**
	*\brief
	*	Expression visitor creating a deep copy of an expression, through an ExprCache.
	*/
	class ExprCloner
		: public expr::Visitor
	{
	public:
		/**
		*\brief
		*	Clones an expression.
		*	Dummy expressions are recreated as dummy expressions, the non uniform flag is preserved.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[in] expr
		*	The expression to clone.
		*\return
		*	The cloned expression.
		*/
		SDAST_API static expr::ExprPtr submit( expr::ExprCache & exprCache
			, expr::Expr const & expr );
		/**
		*\brief
		*	Clones an expression, if not null.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[in] expr
		*	The expression to clone, may be null.
		*\return
		*	The cloned expression, \p nullptr if \p expr is null.
		*/
		SDAST_API static expr::ExprPtr submit( expr::ExprCache & exprCache
			, expr::Expr const * expr );

	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] exprCache
		*	The cache used to create the cloned expressions.
		*\param[out] result
		*	Receives the cloned expression.
		*/
		SDAST_API explicit ExprCloner( expr::ExprCache & exprCache
			, expr::ExprPtr & result );
		~ExprCloner()noexcept override = default;

	protected:
		/**
		*\brief
		*	Clones a sub-expression (the default implementation calls ExprCloner::submit).
		*\param[in] expr
		*	The expression to clone.
		*\return
		*	The cloned expression.
		*/
		SDAST_API virtual expr::ExprPtr doSubmit( expr::Expr const & expr );
		/**
		*\brief
		*	Clones a sub-expression, if not null.
		*\param[in] expr
		*	The expression to clone, may be null.
		*\return
		*	The cloned expression, \p nullptr if \p expr is null.
		*/
		SDAST_API expr::ExprPtr doSubmit( expr::Expr const * expr );

		/**
		*\name
		*	Expression visitors, each one sets m_result to a clone of the visited expression.
		*/
		/**@{*/
		/**
		*\brief
		*	Sets m_result to a clone of the visited Add expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAddExpr( expr::Add const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited AddAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAddAssignExpr( expr::AddAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited AggrInit expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAggrInitExpr( expr::AggrInit const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Alias expression (to the clone of the aliased expression only, if the alias has no identifier).
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAliasExpr( expr::Alias const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited AndAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAndAssignExpr( expr::AndAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited ArrayAccess expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitArrayAccessExpr( expr::ArrayAccess const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Assign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitAssignExpr( expr::Assign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited BitAnd expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitBitAndExpr( expr::BitAnd const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited BitNot expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitBitNotExpr( expr::BitNot const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited BitOr expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitBitOrExpr( expr::BitOr const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited BitXor expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitBitXorExpr( expr::BitXor const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Cast expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitCastExpr( expr::Cast const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Comma expression; if only one operand clone is not null, m_result receives that operand clone.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitCommaExpr( expr::Comma const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited CompositeConstruct expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitCompositeConstructExpr( expr::CompositeConstruct const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Copy expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitCopyExpr( expr::Copy const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Divide expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitDivideExpr( expr::Divide const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited DivideAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitDivideAssignExpr( expr::DivideAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Equal expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitEqualExpr( expr::Equal const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited FnCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitFnCallExpr( expr::FnCall const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Greater expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitGreaterExpr( expr::Greater const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited GreaterEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitGreaterEqualExpr( expr::GreaterEqual const * expr )override;
		/**
		*\brief
		*	Sets m_result to a new Identifier expression for the same variable.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitIdentifierExpr( expr::Identifier const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited StorageImageAccessCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitImageAccessCallExpr( expr::StorageImageAccessCall const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Init expression (to the clone of the initialiser only, if it has no identifier).
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitInitExpr( expr::Init const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited IntrinsicCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitIntrinsicCallExpr( expr::IntrinsicCall const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Less expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLessExpr( expr::Less const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LessEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLessEqualExpr( expr::LessEqual const * expr )override;
		/**
		*\brief
		*	Sets m_result to a copy of the visited Literal expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLiteralExpr( expr::Literal const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LogAnd expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLogAndExpr( expr::LogAnd const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LogNot expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLogNotExpr( expr::LogNot const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LogOr expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLogOrExpr( expr::LogOr const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LShift expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLShiftExpr( expr::LShift const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited LShiftAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitLShiftAssignExpr( expr::LShiftAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited MbrSelect expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitMbrSelectExpr( expr::MbrSelect const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Minus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitMinusExpr( expr::Minus const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited MinusAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitMinusAssignExpr( expr::MinusAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Modulo expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitModuloExpr( expr::Modulo const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited ModuloAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitModuloAssignExpr( expr::ModuloAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited NotEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitNotEqualExpr( expr::NotEqual const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited OrAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitOrAssignExpr( expr::OrAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited PostDecrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitPostDecrementExpr( expr::PostDecrement const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited PostIncrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitPostIncrementExpr( expr::PostIncrement const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited PreDecrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitPreDecrementExpr( expr::PreDecrement const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited PreIncrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitPreIncrementExpr( expr::PreIncrement const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Question expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitQuestionExpr( expr::Question const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited RShift expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitRShiftExpr( expr::RShift const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited RShiftAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitRShiftAssignExpr( expr::RShiftAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited StreamAppend expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitStreamAppendExpr( expr::StreamAppend const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited SwitchCase expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitSwitchCaseExpr( expr::SwitchCase const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited SwitchTest expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitSwitchTestExpr( expr::SwitchTest const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Swizzle expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitSwizzleExpr( expr::Swizzle const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited CombinedImageAccessCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitCombinedImageAccessCallExpr( expr::CombinedImageAccessCall const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited Times expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitTimesExpr( expr::Times const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited TimesAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitTimesAssignExpr( expr::TimesAssign const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited UnaryMinus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitUnaryMinusExpr( expr::UnaryMinus const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited UnaryPlus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitUnaryPlusExpr( expr::UnaryPlus const * expr )override;
		/**
		*\brief
		*	Sets m_result to a clone of the visited XorAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API void visitXorAssignExpr( expr::XorAssign const * expr )override;
		/**@}*/

	protected:
		/**
		*\brief
		*	The cache used to create the cloned expressions.
		*/
		expr::ExprCache & m_exprCache;
		/**
		*\brief
		*	Receives the cloned expression.
		*/
		expr::ExprPtr & m_result;
	};
}

#endif
