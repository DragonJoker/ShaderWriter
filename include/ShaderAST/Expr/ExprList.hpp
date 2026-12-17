/*
See LICENSE file in root folder
*/
#ifndef ___AST_ExprList_H___
#define ___AST_ExprList_H___
#pragma once

#include "Expr.hpp"

#include <vector>

namespace ast::expr
{
	/**
	*\brief
	*	Helpers for the variadic getExprExprCache, getExprTypesCache and isExprConstant functions.
	*/
	namespace details
	{
		/**
		*\brief
		*	Retrieves the expressions cache of an expression.
		*\param[out] result
		*	Receives the expressions cache.
		*\param[in] expr
		*	The expression.
		*/
		SDAST_API void getExprCache( ExprCache *& result
			, Expr const & expr );
		/**
		*\brief
		*	Retrieves the expressions cache of the first expression of a list (asserts the list is not empty).
		*\param[out] result
		*	Receives the expressions cache.
		*\param[in] list
		*	The expressions list.
		*/
		SDAST_API void getExprCache( ExprCache *& result
			, ExprList const & list );

		/**
		*\brief
		*	Retrieves the expressions cache of an expression, if it is not null.
		*\param[out] result
		*	Receives the expressions cache.
		*\param[in] expr
		*	The expression.
		*/
		template< typename ExprT >
		void getExprCache( ExprCache *& result
			, ExprPtrT< ExprT > const & expr )
		{
			if ( expr )
			{
				getExprCache( result, *expr );
			}
		}

		/**
		*\brief
		*	Retrieves the types cache of an expression.
		*\param[out] result
		*	Receives the types cache.
		*\param[in] expr
		*	The expression.
		*/
		SDAST_API void getTypesCache( type::TypesCache *& result
			, Expr const & expr );
		/**
		*\brief
		*	Retrieves the types cache of the first expression of a list (asserts the list is not empty).
		*\param[out] result
		*	Receives the types cache.
		*\param[in] list
		*	The expressions list.
		*/
		SDAST_API void getTypesCache( type::TypesCache *& result
			, ExprList const & list );

		/**
		*\brief
		*	Retrieves the types cache of an expression, if it is not null.
		*\param[out] result
		*	Receives the types cache.
		*\param[in] expr
		*	The expression.
		*/
		template< typename ExprT >
		void getTypesCache( type::TypesCache *& result
			, ExprPtrT< ExprT > const & expr )
		{
			if ( expr )
			{
				getTypesCache( result, *expr );
			}
		}

		/**
		*\brief
		*	Tells if an expression is constant.
		*\param[in] expr
		*	The expression.
		*\return
		*	\p true if the expression has the Flag::eConstant flag.
		*/
		SDAST_API bool isConstant( Expr const & expr );
		/**
		*\brief
		*	Tells if all expressions of a list are constant.
		*\param[in] list
		*	The expressions list.
		*\return
		*	\p true if all expressions are constant.
		*/
		SDAST_API bool isConstant( ExprList const & list );

		/**
		*\brief
		*	Tells if an expression is constant.
		*\param[in] expr
		*	The expression.
		*\return
		*	\p true if the expression is null or constant.
		*/
		template< typename ExprT >
		bool isConstant( ExprPtrT< ExprT > const & expr )
		{
			if ( !expr )
			{
				return true;
			}

			return isConstant( *expr );
		}

		/**
		*\brief
		*	Retrieves the expressions cache from the last parameter.
		*\param[out] result
		*	Receives the cache.
		*\param[in] last
		*	The parameter.
		*/
		template< typename ParamT >
		inline void getExprExprCacheRec( ExprCache *& result
			, ParamT const & last )
		{
			getExprCache( result, last );
		}

		/**
		*\brief
		*	Retrieves the expressions cache from the first parameter that gives one.
		*\param[out] result
		*	Receives the cache.
		*\param[in] current
		*	The current parameter.
		*\param[in] params
		*	The remaining parameters.
		*/
		template< typename ParamT, typename ... ParamsT >
		inline void getExprExprCacheRec( ExprCache *& result
			, ParamT const & current
			, ParamsT const & ... params )
		{
			getExprCache( result, current );

			if ( !result )
			{
				getExprExprCacheRec( result, params... );
			}
		}

		/**
		*\brief
		*	Retrieves the types cache from the last parameter.
		*\param[out] result
		*	Receives the cache.
		*\param[in] last
		*	The parameter.
		*/
		template< typename ParamT >
		inline void getExprTypesCacheRec( type::TypesCache *& result
			, ParamT const & last )
		{
			getTypesCache( result, last );
		}

		/**
		*\brief
		*	Retrieves the types cache from the first parameter that gives one.
		*\param[out] result
		*	Receives the cache.
		*\param[in] current
		*	The current parameter.
		*\param[in] params
		*	The remaining parameters.
		*/
		template< typename ParamT, typename ... ParamsT >
		inline void getExprTypesCacheRec( type::TypesCache *& result
			, ParamT const & current
			, ParamsT const & ... params )
		{
			getTypesCache( result, current );

			if ( !result )
			{
				getExprTypesCacheRec( result, params... );
			}
		}

		/**
		*\brief
		*	Tells if the last parameter is constant.
		*\param[out] result
		*	Receives the result.
		*\param[in] last
		*	The parameter.
		*/
		template< typename ParamT >
		inline void isExprConstantRec( bool & result
			, ParamT const & last )
		{
			result = isConstant( last );
		}

		/**
		*\brief
		*	Tells if all the parameters are constant, stopping at the first non constant one.
		*\param[out] result
		*	Receives the result.
		*\param[in] current
		*	The current parameter.
		*\param[in] params
		*	The remaining parameters.
		*/
		template< typename ParamT, typename ... ParamsT >
		inline void isExprConstantRec( bool & result
			, ParamT const & current
			, ParamsT const & ... params )
		{
			result = isConstant( current );

			if ( result )
			{
				isExprConstantRec( result, params... );
			}
		}
	}

	/**
	*\brief
	*	Retrieves the expressions cache from the first parameter that provides one.
	*\tparam ParamsT
	*	Expressions, expression pointers or expressions lists.
	*\param[in] params
	*	The parameters.
	*\return
	*	The expressions cache.
	*/
	template< typename ... ParamsT >
	inline ExprCache & getExprExprCache( ParamsT const & ... params )
	{
		ExprCache * result{ nullptr };
		details::getExprExprCacheRec( result, params... );
		return *result;
	}

	/**
	*\brief
	*	Retrieves the types cache from the first parameter that provides one.
	*\tparam ParamsT
	*	Expressions, expression pointers or expressions lists.
	*\param[in] params
	*	The parameters.
	*\return
	*	The types cache.
	*/
	template< typename ... ParamsT >
	inline type::TypesCache & getExprTypesCache( ParamsT const & ... params )
	{
		type::TypesCache * result{ nullptr };
		details::getExprTypesCacheRec( result, params... );
		return *result;
	}

	/**
	*\brief
	*	Tells if all parameters are constant.
	*\tparam ParamsT
	*	Expressions, expression pointers or expressions lists.
	*\param[in] params
	*	The parameters.
	*\return
	*	\p true if all parameters are constant (null expression pointers count as constant).
	*/
	template< typename ... ParamsT >
	inline bool isExprConstant( ParamsT const & ... params )
	{
		bool result{ true };
		details::isExprConstantRec( result, params... );
		return result;
	}
}

#endif
