/*
See LICENSE file in root folder
*/
#ifndef ___AST_StmtContainer_H___
#define ___AST_StmtContainer_H___
#pragma once

#include "Stmt.hpp"

namespace ast
{
	class StmtCloner;
}

namespace ast::stmt
{
	/**
	*\brief
	*	A statement holding a list of statements, without introducing a scope.
	*/
	class Container
		: public Stmt
	{
	protected:
		/**
		*\brief
		*	Constructor for derived classes.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*\param[in] size
		*	The size of the concrete statement object.
		*\param[in] kind
		*	The statement kind.
		*/
		SDAST_API Container( StmtCache & stmtCache
			, size_t size
			, Kind kind );

	public:
		/**
		*\brief
		*	Constructor.
		*\param[in] stmtCache
		*	The statement cache that owns this statement.
		*/
		SDAST_API explicit Container( StmtCache & stmtCache );

		/**
		*\brief
		*	Appends a statement to the list.
		*\param[in] stmt
		*	The statement.
		*/
		SDAST_API void addStmt( StmtPtr stmt );

		/**
		*\brief
		*	Dispatches this statement to the matching function of the visitor.
		*\param[in] vis
		*	The visitor.
		*/
		SDAST_API void accept( VisitorPtr vis )const override;

		/**
		*\brief
		*	Retrieves the last statement of the list.
		*\return
		*	The last statement.
		*/
		inline StmtPtr const & back()const
		{
			return m_statements.back();
		}

		/**
		*\brief
		*	Tells if the statement list is empty.
		*\return
		*	\p true if there is no statement.
		*/
		inline bool empty()const
		{
			return m_statements.empty();
		}

		/**
		*\brief
		*	Retrieves the number of statements.
		*\return
		*	The statements count.
		*/
		inline size_t size()const
		{
			return m_statements.size();
		}

		/**
		*\brief
		*	Retrieves an iterator to the first statement.
		*\return
		*	The iterator.
		*/
		inline StmtList::const_iterator begin()const
		{
			return m_statements.begin();
		}

		/**
		*\brief
		*	Retrieves an iterator past the last statement.
		*\return
		*	The iterator.
		*/
		inline StmtList::const_iterator end()const
		{
			return m_statements.end();
		}

	private:
		StmtList m_statements;

		friend class ast::StmtCloner;
	};
}

#endif
