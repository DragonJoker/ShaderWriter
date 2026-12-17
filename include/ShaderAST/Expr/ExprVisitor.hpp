/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprVisitor_H___
#define ___AST_ExprVisitor_H___
#pragma once

#include "ExprAdd.hpp"
#include "ExprAddAssign.hpp"
#include "ExprAggrInit.hpp"
#include "ExprAlias.hpp"
#include "ExprAndAssign.hpp"
#include "ExprArrayAccess.hpp"
#include "ExprAssign.hpp"
#include "ExprBitAnd.hpp"
#include "ExprBitNot.hpp"
#include "ExprBitOr.hpp"
#include "ExprBitXor.hpp"
#include "ExprCast.hpp"
#include "ExprCombinedImageAccessCall.hpp"
#include "ExprComma.hpp"
#include "ExprCompositeConstruct.hpp"
#include "ExprCopy.hpp"
#include "ExprDivide.hpp"
#include "ExprDivideAssign.hpp"
#include "ExprEqual.hpp"
#include "ExprFnCall.hpp"
#include "ExprGreater.hpp"
#include "ExprGreaterEqual.hpp"
#include "ExprIdentifier.hpp"
#include "ExprInit.hpp"
#include "ExprIntrinsicCall.hpp"
#include "ExprLShift.hpp"
#include "ExprLShiftAssign.hpp"
#include "ExprLess.hpp"
#include "ExprLessEqual.hpp"
#include "ExprLiteral.hpp"
#include "ExprLogAnd.hpp"
#include "ExprLogNot.hpp"
#include "ExprLogOr.hpp"
#include "ExprMbrSelect.hpp"
#include "ExprMinus.hpp"
#include "ExprMinusAssign.hpp"
#include "ExprModulo.hpp"
#include "ExprModuloAssign.hpp"
#include "ExprNotEqual.hpp"
#include "ExprOrAssign.hpp"
#include "ExprPostDecrement.hpp"
#include "ExprPostIncrement.hpp"
#include "ExprPreDecrement.hpp"
#include "ExprPreIncrement.hpp"
#include "ExprQuestion.hpp"
#include "ExprRShift.hpp"
#include "ExprRShiftAssign.hpp"
#include "ExprStorageImageAccessCall.hpp"
#include "ExprStreamAppend.hpp"
#include "ExprSwitchCase.hpp"
#include "ExprSwitchTest.hpp"
#include "ExprSwizzle.hpp"
#include "ExprTimes.hpp"
#include "ExprTimesAssign.hpp"
#include "ExprUnaryMinus.hpp"
#include "ExprUnaryPlus.hpp"
#include "ExprXorAssign.hpp"

namespace ast::expr
{
	/**
	*\brief
	*	Base class for expression visitors: one pure virtual visit function per expression node class.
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
		*	Visits an Add expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAddExpr( Add const * expr ) = 0;
		/**
		*\brief
		*	Visits an AddAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAddAssignExpr( AddAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits an AggrInit expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAggrInitExpr( AggrInit const * expr ) = 0;
		/**
		*\brief
		*	Visits an Alias expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAliasExpr( Alias const * expr ) = 0;
		/**
		*\brief
		*	Visits an AndAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAndAssignExpr( AndAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits an ArrayAccess expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitArrayAccessExpr( ArrayAccess const * expr ) = 0;
		/**
		*\brief
		*	Visits an Assign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitAssignExpr( Assign const * expr ) = 0;
		/**
		*\brief
		*	Visits a BitAnd expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitBitAndExpr( BitAnd const * expr ) = 0;
		/**
		*\brief
		*	Visits a BitNot expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitBitNotExpr( BitNot const * expr ) = 0;
		/**
		*\brief
		*	Visits a BitOr expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitBitOrExpr( BitOr const * expr ) = 0;
		/**
		*\brief
		*	Visits a BitXor expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitBitXorExpr( BitXor const * expr ) = 0;
		/**
		*\brief
		*	Visits a Cast expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitCastExpr( Cast const * expr ) = 0;
		/**
		*\brief
		*	Visits a Comma expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitCommaExpr( Comma const * expr ) = 0;
		/**
		*\brief
		*	Visits a CompositeConstruct expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitCompositeConstructExpr( CompositeConstruct const * expr ) = 0;
		/**
		*\brief
		*	Visits a Copy expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitCopyExpr( Copy const * expr ) = 0;
		/**
		*\brief
		*	Visits a Divide expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitDivideExpr( Divide const * expr ) = 0;
		/**
		*\brief
		*	Visits a DivideAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitDivideAssignExpr( DivideAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits an Equal expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitEqualExpr( Equal const * expr ) = 0;
		/**
		*\brief
		*	Visits a FnCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitFnCallExpr( FnCall const * expr ) = 0;
		/**
		*\brief
		*	Visits a Greater expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitGreaterExpr( Greater const * expr ) = 0;
		/**
		*\brief
		*	Visits a GreaterEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitGreaterEqualExpr( GreaterEqual const * expr ) = 0;
		/**
		*\brief
		*	Visits an Identifier expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitIdentifierExpr( Identifier const * expr ) = 0;
		/**
		*\brief
		*	Visits a StorageImageAccessCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitImageAccessCallExpr( StorageImageAccessCall const * expr ) = 0;
		/**
		*\brief
		*	Visits an Init expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitInitExpr( Init const * expr ) = 0;
		/**
		*\brief
		*	Visits an IntrinsicCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitIntrinsicCallExpr( IntrinsicCall const * expr ) = 0;
		/**
		*\brief
		*	Visits a Less expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLessExpr( Less const * expr ) = 0;
		/**
		*\brief
		*	Visits a LessEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLessEqualExpr( LessEqual const * expr ) = 0;
		/**
		*\brief
		*	Visits a Literal expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLiteralExpr( Literal const * expr ) = 0;
		/**
		*\brief
		*	Visits a LogAnd expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLogAndExpr( LogAnd const * expr ) = 0;
		/**
		*\brief
		*	Visits a LogNot expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLogNotExpr( LogNot const * expr ) = 0;
		/**
		*\brief
		*	Visits a LogOr expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLogOrExpr( LogOr const * expr ) = 0;
		/**
		*\brief
		*	Visits a LShift expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLShiftExpr( LShift const * expr ) = 0;
		/**
		*\brief
		*	Visits a LShiftAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitLShiftAssignExpr( LShiftAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits a MbrSelect expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitMbrSelectExpr( MbrSelect const * expr ) = 0;
		/**
		*\brief
		*	Visits a Minus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitMinusExpr( Minus const * expr ) = 0;
		/**
		*\brief
		*	Visits a MinusAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitMinusAssignExpr( MinusAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits a Modulo expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitModuloExpr( Modulo const * expr ) = 0;
		/**
		*\brief
		*	Visits a ModuloAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitModuloAssignExpr( ModuloAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits a NotEqual expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitNotEqualExpr( NotEqual const * expr ) = 0;
		/**
		*\brief
		*	Visits an OrAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitOrAssignExpr( OrAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits a PostDecrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitPostDecrementExpr( PostDecrement const * expr ) = 0;
		/**
		*\brief
		*	Visits a PostIncrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitPostIncrementExpr( PostIncrement const * expr ) = 0;
		/**
		*\brief
		*	Visits a PreDecrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitPreDecrementExpr( PreDecrement const * expr ) = 0;
		/**
		*\brief
		*	Visits a PreIncrement expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitPreIncrementExpr( PreIncrement const * expr ) = 0;
		/**
		*\brief
		*	Visits a Question expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitQuestionExpr( Question const * expr ) = 0;
		/**
		*\brief
		*	Visits a RShift expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitRShiftExpr( RShift const * expr ) = 0;
		/**
		*\brief
		*	Visits a RShiftAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitRShiftAssignExpr( RShiftAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits a StreamAppend expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitStreamAppendExpr( StreamAppend const * expr ) = 0;
		/**
		*\brief
		*	Visits a SwitchCase expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitSwitchCaseExpr( SwitchCase const * expr ) = 0;
		/**
		*\brief
		*	Visits a SwitchTest expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitSwitchTestExpr( SwitchTest const * expr ) = 0;
		/**
		*\brief
		*	Visits a Swizzle expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitSwizzleExpr( Swizzle const * expr ) = 0;
		/**
		*\brief
		*	Visits a CombinedImageAccessCall expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitCombinedImageAccessCallExpr( CombinedImageAccessCall const * expr ) = 0;
		/**
		*\brief
		*	Visits a Times expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitTimesExpr( Times const * expr ) = 0;
		/**
		*\brief
		*	Visits a TimesAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitTimesAssignExpr( TimesAssign const * expr ) = 0;
		/**
		*\brief
		*	Visits an UnaryMinus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitUnaryMinusExpr( UnaryMinus const * expr ) = 0;
		/**
		*\brief
		*	Visits an UnaryPlus expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitUnaryPlusExpr( UnaryPlus const * expr ) = 0;
		/**
		*\brief
		*	Visits a XorAssign expression.
		*\param[in] expr
		*	The visited expression.
		*/
		SDAST_API virtual void visitXorAssignExpr( XorAssign const * expr ) = 0;
	};
	/**
	*\brief
	*	Provides a base implementation of an expression visitor.
	*\remarks
	*	Implements all visits except the following:
	*	- void visitUnaryExpr( ast::expr::Unary const * expr )override;
	*	- void visitBinaryExpr( ast::expr::Binary const * expr )override;
	*	- void visitAggrInitExpr( ast::expr::AggrInit const * expr )override;
	*	- void visitCompositeConstructExpr( ast::expr::CompositeConstruct const * expr )override;
	*	- void visitFnCallExpr( ast::expr::FnCall const * expr )override;
	*	- void visitIdentifierExpr( ast::expr::Identifier const * expr )override;
	*	- void visitImageAccessCallExpr( ast::expr::StorageImageAccessCall const * expr )override;
	*	- void visitInitExpr( ast::expr::Init const * expr )override;
	*	- void visitIntrinsicCallExpr( ast::expr::IntrinsicCall const * expr )override;
	*	- void visitLiteralExpr( ast::expr::Literal const * expr )override;
	*	- void visitMbrSelectExpr( ast::expr::MbrSelect const * expr )override;
	*	- void visitQuestionExpr( ast::expr::Question const * expr )override;
	*	- void visitStreamAppendExpr( ast::expr::StreamAppend const * expr )override;
	*	- void visitSwitchCaseExpr( ast::expr::SwitchCase const * expr )override;
	*	- void visitSwitchTestExpr( ast::expr::SwitchTest const * expr )override;
	*	- void visitSwizzleExpr( ast::expr::Swizzle const * expr )override;
	*	- void visitCombinedImageAccessCallExpr( ast::expr::CombinedImageAccessCall const * expr )override;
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
		*\brief
		*	Called for all unary expressions not handled by a specific visit function.
		*\param[in] expr
		*	The visited expression.
		*/
		virtual void visitUnaryExpr( Unary const * expr ) = 0;
		/**
		*\brief
		*	Called for all binary expressions not handled by a specific visit function (and by default for assignments).
		*\param[in] expr
		*	The visited expression.
		*/
		virtual void visitBinaryExpr( Binary const * expr ) = 0;

		/**
		*\brief
		*	Called for all assignment expressions (simple and compound); forwards to visitBinaryExpr by default.
		*\param[in] expr
		*	The visited expression.
		*/
		virtual void visitAssignmentExpr( Binary const * expr )
		{
			visitBinaryExpr( expr );
		}

		/**
		*\name
		*	Visit functions forwarding to visitUnaryExpr, visitBinaryExpr or visitAssignmentExpr, depending on the expression node class.
		*/
		/**@{*/
		/**
		*\brief
		*	Visits an Add expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitAddExpr( Add const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits an AddAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitAddAssignExpr( AddAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits an Alias expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitAliasExpr( Alias const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits an AndAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitAndAssignExpr( AndAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits an ArrayAccess expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitArrayAccessExpr( ArrayAccess const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits an Assign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitAssignExpr( Assign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a BitAnd expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitBitAndExpr( BitAnd const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a BitNot expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitBitNotExpr( BitNot const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a BitOr expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitBitOrExpr( BitOr const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a BitXor expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitBitXorExpr( BitXor const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Cast expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitCastExpr( Cast const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Comma expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitCommaExpr( Comma const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Copy expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitCopyExpr( expr::Copy const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Divide expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitDivideExpr( Divide const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a DivideAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitDivideAssignExpr( DivideAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits an Equal expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitEqualExpr( Equal const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Greater expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitGreaterExpr( Greater const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a GreaterEqual expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitGreaterEqualExpr( GreaterEqual const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a Less expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLessExpr( Less const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LessEqual expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLessEqualExpr( LessEqual const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LogAnd expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLogAndExpr( LogAnd const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LogNot expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLogNotExpr( LogNot const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LogOr expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLogOrExpr( LogOr const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LShift expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLShiftExpr( LShift const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a LShiftAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitLShiftAssignExpr( LShiftAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a Minus expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitMinusExpr( Minus const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a MinusAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitMinusAssignExpr( MinusAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a Modulo expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitModuloExpr( Modulo const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a ModuloAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitModuloAssignExpr( ModuloAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a NotEqual expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitNotEqualExpr( NotEqual const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits an OrAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitOrAssignExpr( OrAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a PostDecrement expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitPostDecrementExpr( PostDecrement const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a PostIncrement expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitPostIncrementExpr( PostIncrement const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a PreDecrement expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitPreDecrementExpr( PreDecrement const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a PreIncrement expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitPreIncrementExpr( PreIncrement const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a RShift expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitRShiftExpr( RShift const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a RShiftAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitRShiftAssignExpr( RShiftAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits a Times expression, forwarding it to visitBinaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitTimesExpr( Times const * expr )override
		{
			visitBinaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a TimesAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitTimesAssignExpr( TimesAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**
		*\brief
		*	Visits an UnaryMinus expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitUnaryMinusExpr( UnaryMinus const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits an UnaryPlus expression, forwarding it to visitUnaryExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitUnaryPlusExpr( UnaryPlus const * expr )override
		{
			visitUnaryExpr( expr );
		}
		/**
		*\brief
		*	Visits a XorAssign expression, forwarding it to visitAssignmentExpr.
		*\param[in] expr
		*	The visited expression.
		*/
		void visitXorAssignExpr( XorAssign const * expr )override
		{
			visitAssignmentExpr( expr );
		}
		/**@}*/
	};
}

#endif
