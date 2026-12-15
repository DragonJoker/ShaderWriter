#include "Common.hpp"

#include <ShaderAST/Stmt/StmtCache.hpp>
#include <ShaderAST/Var/Variable.hpp>
#include <ShaderAST/Visitors/Hash.hpp>

#pragma clang diagnostic ignored "-Wunused-member-function"
#pragma warning( disable:5245 )

namespace
{
	using namespace ast;

	struct Caches
	{
		explicit Caches( test::TestCounts & testCounts )
			: stmtCache{ *testCounts.allocatorBlock }
			, exprCache{ *testCounts.allocatorBlock }
		{
		}

		stmt::StmtCache stmtCache;
		expr::ExprCache exprCache;
		type::TypesCache typesCache;
	};

	// lhs = rhs;
	stmt::StmtPtr makeInitStmt( Caches & caches
		, var::VariablePtr lhs
		, int32_t rhs )
	{
		return caches.stmtCache.makeSimple( caches.exprCache.makeInit( caches.exprCache.makeIdentifier( caches.typesCache, std::move( lhs ) )
			, caches.exprCache.makeLiteral( caches.typesCache, rhs ) ) );
	}

	// return lhs + rhs;
	stmt::StmtPtr makeReturnAdd( Caches & caches
		, var::VariablePtr lhs
		, int32_t rhs )
	{
		return caches.stmtCache.makeReturn( caches.exprCache.makeAdd( caches.typesCache.getInt32()
			, caches.exprCache.makeIdentifier( caches.typesCache, std::move( lhs ) )
			, caches.exprCache.makeLiteral( caches.typesCache, rhs ) ) );
	}

	// if ( var < limit ) { var = value; } else { var = 0; }
	stmt::StmtPtr makeIfElse( Caches & caches
		, var::VariablePtr var
		, int32_t limit
		, int32_t value
		, bool withElse )
	{
		auto result = caches.stmtCache.makeIf( caches.exprCache.makeLess( caches.typesCache
			, caches.exprCache.makeIdentifier( caches.typesCache, var )
			, caches.exprCache.makeLiteral( caches.typesCache, limit ) ) );
		result->addStmt( makeInitStmt( caches, var, value ) );

		if ( withElse )
		{
			auto elseStmt = result->createElse();
			elseStmt->addStmt( makeInitStmt( caches, var, 0 ) );
		}

		return result;
	}

	TEST( Hash, HashCombine )
	{
		astTestBegin( "testHashCombine" );
		if ( astOn( "Return value matches the updated seed" ) )
		{
			size_t seed{ 42u };
			auto result = hashCombine( seed, 1234u );
			astCheckEqual( result, seed )
			astCheckNotEqual( seed, size_t( 42u ) )
		}
		if ( astOn( "Deterministic" ) )
		{
			size_t lhs{ 17u };
			size_t rhs{ 17u };
			hashCombine( lhs, 99u );
			hashCombine( rhs, 99u );
			astCheckEqual( lhs, rhs )
		}
		if ( astOn( "Different values give different results" ) )
		{
			size_t lhs{ 17u };
			size_t rhs{ 17u };
			hashCombine( lhs, 99u );
			hashCombine( rhs, 100u );
			astCheckNotEqual( lhs, rhs )
		}
		if ( astOn( "Different seeds give different results" ) )
		{
			size_t lhs{ 17u };
			size_t rhs{ 18u };
			hashCombine( lhs, 99u );
			hashCombine( rhs, 99u );
			astCheckNotEqual( lhs, rhs )
		}
		if ( astOn( "Combination order matters" ) )
		{
			size_t lhs{};
			hashCombine( lhs, 1u );
			hashCombine( lhs, 2u );
			size_t rhs{};
			hashCombine( rhs, 2u );
			hashCombine( rhs, 1u );
			astCheckNotEqual( lhs, rhs )
		}
		if ( astOn( "Combining zero still changes the seed" ) )
		{
			size_t seed{ 12345u };
			hashCombine( seed, 0u );
			astCheckNotEqual( seed, size_t( 12345u ) )
		}
		astTestEnd()
	}

	TEST( Hash, EmptyStatements )
	{
		astTestBegin( "testEmptyStatements" );
		Caches caches{ testCounts };
		if ( astOn( "Same kind gives same hash" ) )
		{
			astCheckEqual( getHash( *caches.stmtCache.makeContinue() ), getHash( *caches.stmtCache.makeContinue() ) )
			astCheckEqual( getHash( *caches.stmtCache.makeDemote() ), getHash( *caches.stmtCache.makeDemote() ) )
			astCheckEqual( getHash( *caches.stmtCache.makeTerminateRay() ), getHash( *caches.stmtCache.makeTerminateRay() ) )
			astCheckEqual( getHash( *caches.stmtCache.makeContainer() ), getHash( *caches.stmtCache.makeContainer() ) )
			astCheckEqual( getHash( *caches.stmtCache.makeReturn() ), getHash( *caches.stmtCache.makeReturn() ) )
		}
		if ( astOn( "Different kinds give different hashes" ) )
		{
			astCheckNotEqual( getHash( *caches.stmtCache.makeContinue() ), getHash( *caches.stmtCache.makeDemote() ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeTerminateRay() ), getHash( *caches.stmtCache.makeIgnoreIntersection() ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeContainer() ), getHash( *caches.stmtCache.makeCompound() ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeReturn() ), getHash( *caches.stmtCache.makeTerminateInvocation() ) )
		}
		if ( astOn( "Break" ) )
		{
			astCheckEqual( getHash( *caches.stmtCache.makeBreak( true ) ), getHash( *caches.stmtCache.makeBreak( true ) ) )
			astCheckEqual( getHash( *caches.stmtCache.makeBreak( false ) ), getHash( *caches.stmtCache.makeBreak( false ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeBreak( true ) ), getHash( *caches.stmtCache.makeBreak( false ) ) )
		}
		if ( astOn( "Comment text is ignored" ) )
		{
			astCheckEqual( getHash( *caches.stmtCache.makeComment( "Some comment" ) ), getHash( *caches.stmtCache.makeComment( "Another comment" ) ) )
		}
		astTestEnd()
	}

	TEST( Hash, Simple )
	{
		astTestBegin( "testSimple" );
		Caches caches{ testCounts };
		auto varA = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getInt32(), "a" );
		auto varB = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getInt32(), "b" );
		if ( astOn( "Identical statements" ) )
		{
			auto lhs = makeInitStmt( caches, varA, 10 );
			auto rhs = makeInitStmt( caches, varA, 10 );
			astCheckEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Different literal value" ) )
		{
			auto lhs = makeInitStmt( caches, varA, 10 );
			auto rhs = makeInitStmt( caches, varA, 11 );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Different variable" ) )
		{
			auto lhs = makeInitStmt( caches, varA, 10 );
			auto rhs = makeInitStmt( caches, varB, 10 );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Different literal type" ) )
		{
			auto lhs = caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, int32_t( 1 ) ) );
			auto rhs = caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, uint32_t( 1u ) ) );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "All literal types are hashable" ) )
		{
			std::vector< stmt::StmtPtr > stmts;
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, true ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, int8_t( 1 ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, int16_t( 1 ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, int32_t( 1 ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, int64_t( 1 ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, uint8_t( 1u ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, uint16_t( 1u ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, uint32_t( 1u ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, uint64_t( 1u ) ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, 1.0f ) ) );
			stmts.push_back( caches.stmtCache.makeSimple( caches.exprCache.makeLiteral( caches.typesCache, 1.0 ) ) );
			std::vector< size_t > hashes;

			for ( auto & stmt : stmts )
			{
				size_t hash{};
				astCheckNoThrow( hash = getHash( *stmt ) )
				hashes.push_back( hash );
			}

			for ( size_t i = 0u; i < hashes.size(); ++i )
			{
				for ( size_t j = i + 1u; j < hashes.size(); ++j )
				{
					astCheckNotEqual( hashes[i], hashes[j] )
				}
			}
		}
		if ( astOn( "Different operator" ) )
		{
			auto lhs = caches.stmtCache.makeSimple( caches.exprCache.makeAdd( caches.typesCache.getInt32()
				, caches.exprCache.makeIdentifier( caches.typesCache, varA )
				, caches.exprCache.makeIdentifier( caches.typesCache, varB ) ) );
			auto rhs = caches.stmtCache.makeSimple( caches.exprCache.makeMinus( caches.typesCache.getInt32()
				, caches.exprCache.makeIdentifier( caches.typesCache, varA )
				, caches.exprCache.makeIdentifier( caches.typesCache, varB ) ) );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Operand order matters" ) )
		{
			auto lhs = caches.stmtCache.makeSimple( caches.exprCache.makeMinus( caches.typesCache.getInt32()
				, caches.exprCache.makeIdentifier( caches.typesCache, varA )
				, caches.exprCache.makeIdentifier( caches.typesCache, varB ) ) );
			auto rhs = caches.stmtCache.makeSimple( caches.exprCache.makeMinus( caches.typesCache.getInt32()
				, caches.exprCache.makeIdentifier( caches.typesCache, varB )
				, caches.exprCache.makeIdentifier( caches.typesCache, varA ) ) );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		astTestEnd()
	}

	TEST( Hash, Variables )
	{
		astTestBegin( "testVariables" );
		Caches caches{ testCounts };
		auto id = testCounts.getNextVarId();
		if ( astOn( "Same variable" ) )
		{
			auto var = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			astCheckEqual( getHash( *caches.stmtCache.makeVariableDecl( var ) ), getHash( *caches.stmtCache.makeVariableDecl( var ) ) )
		}
		if ( astOn( "Equivalent variables" ) )
		{
			auto lhs = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			auto rhs = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			astCheckEqual( getHash( *caches.stmtCache.makeVariableDecl( lhs ) ), getHash( *caches.stmtCache.makeVariableDecl( rhs ) ) )
		}
		if ( astOn( "Different ID" ) )
		{
			auto lhs = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			auto rhs = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getFloat(), "v" );
			astCheckNotEqual( getHash( *caches.stmtCache.makeVariableDecl( lhs ) ), getHash( *caches.stmtCache.makeVariableDecl( rhs ) ) )
		}
		if ( astOn( "Different type" ) )
		{
			auto lhs = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			auto rhs = var::makeVariable( id, caches.typesCache.getVec4F(), "v" );
			astCheckNotEqual( getHash( *caches.stmtCache.makeVariableDecl( lhs ) ), getHash( *caches.stmtCache.makeVariableDecl( rhs ) ) )
		}
		if ( astOn( "Different flags" ) )
		{
			auto lhs = var::makeVariable( id, caches.typesCache.getFloat(), "v", uint64_t( var::Flag::eLocale ) );
			auto rhs = var::makeVariable( id, caches.typesCache.getFloat(), "v", uint64_t( var::Flag::eConstant ) );
			astCheckNotEqual( getHash( *caches.stmtCache.makeVariableDecl( lhs ) ), getHash( *caches.stmtCache.makeVariableDecl( rhs ) ) )
		}
		if ( astOn( "Different statement kind, same variable" ) )
		{
			auto var = var::makeVariable( id, caches.typesCache.getFloat(), "v" );
			astCheckNotEqual( getHash( *caches.stmtCache.makeVariableDecl( var ) ), getHash( *caches.stmtCache.makeHitAttributeVariableDecl( var ) ) )
		}
		if ( astOn( "InOut variable location" ) )
		{
			auto var = var::makeVariable( id, caches.typesCache.getFloat(), "v", uint64_t( var::Flag::eShaderInput ) );
			astCheckEqual( getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u ) ), getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u ) ), getHash( *caches.stmtCache.makeInOutVariableDecl( var, 2u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u, 0u, 0u ) ), getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u, 1u, 0u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u, 0u, 0u ) ), getHash( *caches.stmtCache.makeInOutVariableDecl( var, 1u, 0u, 1u ) ) )
		}
		if ( astOn( "Binding and set" ) )
		{
			auto var = var::makeVariable( id, caches.typesCache.getSampler(), "s", uint64_t( var::Flag::eUniform ) );
			astCheckEqual( getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 2u ) ), getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 2u ) ), getHash( *caches.stmtCache.makeSamplerDecl( var, 2u, 2u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 2u ) ), getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 3u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeSamplerDecl( var, 1u, 2u ) ), getHash( *caches.stmtCache.makeSamplerDecl( var, 2u, 1u ) ) )
		}
		astTestEnd()
	}

	TEST( Hash, Containers )
	{
		astTestBegin( "testContainers" );
		Caches caches{ testCounts };
		auto varA = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getInt32(), "a" );
		auto varB = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getInt32(), "b" );
		auto makeContainer = [&]( std::vector< std::pair< var::VariablePtr, int32_t > > const & inits )
		{
			auto result = caches.stmtCache.makeContainer();
			for ( auto & [var, value] : inits )
				result->addStmt( makeInitStmt( caches, var, value ) );
			return result;
		};
		if ( astOn( "Identical containers" ) )
		{
			auto lhs = makeContainer( { { varA, 1 }, { varB, 2 } } );
			auto rhs = makeContainer( { { varA, 1 }, { varB, 2 } } );
			astCheckEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Statements order matters" ) )
		{
			auto lhs = makeContainer( { { varA, 1 }, { varB, 2 } } );
			auto rhs = makeContainer( { { varB, 2 }, { varA, 1 } } );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Statements count matters" ) )
		{
			auto lhs = makeContainer( { { varA, 1 } } );
			auto rhs = makeContainer( { { varA, 1 }, { varA, 1 } } );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Empty container differs from non-empty one" ) )
		{
			auto lhs = makeContainer( {} );
			auto rhs = makeContainer( { { varA, 1 } } );
			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		if ( astOn( "Nested statement change is detected" ) )
		{
			auto lhs = caches.stmtCache.makeContainer();
			auto lhsCompound = caches.stmtCache.makeCompound();
			lhsCompound->addStmt( makeInitStmt( caches, varA, 1 ) );
			lhs->addStmt( std::move( lhsCompound ) );

			auto rhs = caches.stmtCache.makeContainer();
			auto rhsCompound = caches.stmtCache.makeCompound();
			rhsCompound->addStmt( makeInitStmt( caches, varA, 2 ) );
			rhs->addStmt( std::move( rhsCompound ) );

			astCheckNotEqual( getHash( *lhs ), getHash( *rhs ) )
		}
		astTestEnd()
	}

	TEST( Hash, ControlFlow )
	{
		astTestBegin( "testControlFlow" );
		Caches caches{ testCounts };
		auto varA = var::makeVariable( testCounts.getNextVarId(), caches.typesCache.getInt32(), "a" );
		if ( astOn( "Return" ) )
		{
			astCheckEqual( getHash( *makeReturnAdd( caches, varA, 1 ) ), getHash( *makeReturnAdd( caches, varA, 1 ) ) )
			astCheckNotEqual( getHash( *makeReturnAdd( caches, varA, 1 ) ), getHash( *makeReturnAdd( caches, varA, 2 ) ) )
			astCheckNotEqual( getHash( *makeReturnAdd( caches, varA, 1 ) ), getHash( *caches.stmtCache.makeReturn() ) )
		}
		if ( astOn( "If" ) )
		{
			astCheckEqual( getHash( *makeIfElse( caches, varA, 10, 5, false ) ), getHash( *makeIfElse( caches, varA, 10, 5, false ) ) )
			astCheckNotEqual( getHash( *makeIfElse( caches, varA, 10, 5, false ) ), getHash( *makeIfElse( caches, varA, 11, 5, false ) ) )
			astCheckNotEqual( getHash( *makeIfElse( caches, varA, 10, 5, false ) ), getHash( *makeIfElse( caches, varA, 10, 6, false ) ) )
		}
		if ( astOn( "If/Else" ) )
		{
			astCheckEqual( getHash( *makeIfElse( caches, varA, 10, 5, true ) ), getHash( *makeIfElse( caches, varA, 10, 5, true ) ) )
			astCheckNotEqual( getHash( *makeIfElse( caches, varA, 10, 5, true ) ), getHash( *makeIfElse( caches, varA, 10, 5, false ) ) )
		}
		if ( astOn( "If/ElseIf" ) )
		{
			auto makeIfElseIf = [&]( int32_t elseIfLimit )
			{
				auto result = caches.stmtCache.makeIf( caches.exprCache.makeLess( caches.typesCache
					, caches.exprCache.makeIdentifier( caches.typesCache, varA )
					, caches.exprCache.makeLiteral( caches.typesCache, 10 ) ) );
				result->addStmt( makeInitStmt( caches, varA, 1 ) );
				auto elseIf = result->createElseIf( caches.exprCache.makeLess( caches.typesCache
					, caches.exprCache.makeIdentifier( caches.typesCache, varA )
					, caches.exprCache.makeLiteral( caches.typesCache, elseIfLimit ) ) );
				elseIf->addStmt( makeInitStmt( caches, varA, 2 ) );
				return result;
			};
			astCheckEqual( getHash( *makeIfElseIf( 20 ) ), getHash( *makeIfElseIf( 20 ) ) )
			astCheckNotEqual( getHash( *makeIfElseIf( 20 ) ), getHash( *makeIfElseIf( 30 ) ) )
		}
		if ( astOn( "While / DoWhile" ) )
		{
			auto makeLoop = [&]( bool doWhile, int32_t limit )
			{
				auto ctrl = caches.exprCache.makeLess( caches.typesCache
					, caches.exprCache.makeIdentifier( caches.typesCache, varA )
					, caches.exprCache.makeLiteral( caches.typesCache, limit ) );
				stmt::ContainerPtr result;
				if ( doWhile )
					result = caches.stmtCache.makeDoWhile( std::move( ctrl ) );
				else
					result = caches.stmtCache.makeWhile( std::move( ctrl ) );
				result->addStmt( makeInitStmt( caches, varA, 1 ) );
				return result;
			};
			astCheckEqual( getHash( *makeLoop( false, 10 ) ), getHash( *makeLoop( false, 10 ) ) )
			astCheckEqual( getHash( *makeLoop( true, 10 ) ), getHash( *makeLoop( true, 10 ) ) )
			astCheckNotEqual( getHash( *makeLoop( false, 10 ) ), getHash( *makeLoop( false, 11 ) ) )
			astCheckNotEqual( getHash( *makeLoop( false, 10 ) ), getHash( *makeLoop( true, 10 ) ) )
		}
		if ( astOn( "For" ) )
		{
			auto makeLoop = [&]( int32_t init, int32_t limit )
			{
				auto result = caches.stmtCache.makeFor( caches.exprCache.makeInit( caches.exprCache.makeIdentifier( caches.typesCache, varA )
						, caches.exprCache.makeLiteral( caches.typesCache, init ) )
					, caches.exprCache.makeLess( caches.typesCache
						, caches.exprCache.makeIdentifier( caches.typesCache, varA )
						, caches.exprCache.makeLiteral( caches.typesCache, limit ) )
					, caches.exprCache.makePreIncrement( caches.exprCache.makeIdentifier( caches.typesCache, varA ) ) );
				result->addStmt( caches.stmtCache.makeContinue() );
				return result;
			};
			astCheckEqual( getHash( *makeLoop( 0, 10 ) ), getHash( *makeLoop( 0, 10 ) ) )
			astCheckNotEqual( getHash( *makeLoop( 0, 10 ) ), getHash( *makeLoop( 1, 10 ) ) )
			astCheckNotEqual( getHash( *makeLoop( 0, 10 ) ), getHash( *makeLoop( 0, 11 ) ) )
		}
		if ( astOn( "Switch" ) )
		{
			auto makeSwitch = [&]( int32_t caseLabel )
			{
				auto result = caches.stmtCache.makeSwitch( caches.exprCache.makeSwitchTest( caches.exprCache.makeIdentifier( caches.typesCache, varA ) ) );
				auto caseStmt = result->createCase( caches.exprCache.makeSwitchCase( caches.exprCache.makeLiteral( caches.typesCache, caseLabel ) ) );
				caseStmt->addStmt( caches.stmtCache.makeBreak( true ) );
				return result;
			};
			astCheckEqual( getHash( *makeSwitch( 1 ) ), getHash( *makeSwitch( 1 ) ) )
			astCheckNotEqual( getHash( *makeSwitch( 1 ) ), getHash( *makeSwitch( 2 ) ) )
		}
		astTestEnd()
	}

	TEST( Hash, Preprocessor )
	{
		astTestBegin( "testPreprocessor" );
		Caches caches{ testCounts };
		if ( astOn( "Version" ) )
		{
			astCheckEqual( getHash( *caches.stmtCache.makePreprocVersion( "450" ) ), getHash( *caches.stmtCache.makePreprocVersion( "450" ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makePreprocVersion( "450" ) ), getHash( *caches.stmtCache.makePreprocVersion( "460" ) ) )
		}
		if ( astOn( "Extension" ) )
		{
			astCheckEqual( getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_foo", stmt::PreprocExtension::ExtStatus::eEnabled ) )
				, getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_foo", stmt::PreprocExtension::ExtStatus::eEnabled ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_foo", stmt::PreprocExtension::ExtStatus::eEnabled ) )
				, getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_bar", stmt::PreprocExtension::ExtStatus::eEnabled ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_foo", stmt::PreprocExtension::ExtStatus::eEnabled ) )
				, getHash( *caches.stmtCache.makePreprocExtension( "GL_EXT_foo", stmt::PreprocExtension::ExtStatus::eRequired ) ) )
		}
		astTestEnd()
	}

	TEST( Hash, Layouts )
	{
		astTestBegin( "testLayouts" );
		Caches caches{ testCounts };
		if ( astOn( "Input compute layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			astCheckEqual( getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 1u ) ), getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 1u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 1u ) ), getHash( *caches.stmtCache.makeInputComputeLayout( type, 16u, 8u, 1u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 1u ) ), getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 16u, 1u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 1u ) ), getHash( *caches.stmtCache.makeInputComputeLayout( type, 8u, 8u, 2u ) ) )
		}
		if ( astOn( "Input geometry layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			astCheckEqual( getHash( *caches.stmtCache.makeInputGeometryLayout( type, type::InputLayout::eLineStrip ) )
				, getHash( *caches.stmtCache.makeInputGeometryLayout( type, type::InputLayout::eLineStrip ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeInputGeometryLayout( type, type::InputLayout::eLineStrip ) )
				, getHash( *caches.stmtCache.makeInputGeometryLayout( type, type::InputLayout::ePointList ) ) )
		}
		if ( astOn( "Output geometry layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			astCheckEqual( getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eTriangleStrip, 15u ) )
				, getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eTriangleStrip, 15u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eTriangleStrip, 15u ) )
				, getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eLineStrip, 15u ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eTriangleStrip, 15u ) )
				, getHash( *caches.stmtCache.makeOutputGeometryLayout( type, type::OutputLayout::eTriangleStrip, 16u ) ) )
		}
		if ( astOn( "Input tessellation evaluation layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			auto make = [&]( type::PatchDomain domain, type::Partitioning partitioning, type::PrimitiveOrdering ordering )
			{
				return getHash( *caches.stmtCache.makeInputTessellationEvaluationLayout( type, domain, partitioning, ordering ) );
			};
			astCheckEqual( make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW )
				, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW ) )
			astCheckNotEqual( make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW )
				, make( type::PatchDomain::eTriangles, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW ) )
			astCheckNotEqual( make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW )
				, make( type::PatchDomain::eQuads, type::Partitioning::eFractionalOdd, type::PrimitiveOrdering::eCW ) )
			astCheckNotEqual( make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCW )
				, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::PrimitiveOrdering::eCCW ) )
		}
		if ( astOn( "Output tessellation control layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			auto make = [&]( type::PatchDomain domain, type::Partitioning partitioning, type::OutputTopology topology, type::PrimitiveOrdering ordering, uint32_t outputVertices )
			{
				return getHash( *caches.stmtCache.makeOutputTessellationControlLayout( type, domain, partitioning, topology, ordering, outputVertices ) );
			};
			auto ref = make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCW, 4u );
			astCheckEqual( ref, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCW, 4u ) )
			astCheckNotEqual( ref, make( type::PatchDomain::eTriangles, type::Partitioning::eEqual, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCW, 4u ) )
			astCheckNotEqual( ref, make( type::PatchDomain::eQuads, type::Partitioning::eFractionalEven, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCW, 4u ) )
			astCheckNotEqual( ref, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::OutputTopology::eTriangle, type::PrimitiveOrdering::eCW, 4u ) )
			astCheckNotEqual( ref, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCCW, 4u ) )
			astCheckNotEqual( ref, make( type::PatchDomain::eQuads, type::Partitioning::eEqual, type::OutputTopology::eQuad, type::PrimitiveOrdering::eCW, 3u ) )
		}
		if ( astOn( "Output mesh layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			auto make = [&]( type::OutputTopology topology, uint32_t maxVertices, uint32_t maxPrimitives )
			{
				return getHash( *caches.stmtCache.makeOutputMeshLayout( type, topology, maxVertices, maxPrimitives ) );
			};
			auto ref = make( type::OutputTopology::eTriangle, 64u, 126u );
			astCheckEqual( ref, make( type::OutputTopology::eTriangle, 64u, 126u ) )
			astCheckNotEqual( ref, make( type::OutputTopology::eLine, 64u, 126u ) )
			astCheckNotEqual( ref, make( type::OutputTopology::eTriangle, 32u, 126u ) )
			astCheckNotEqual( ref, make( type::OutputTopology::eTriangle, 64u, 64u ) )
		}
		if ( astOn( "Fragment layout" ) )
		{
			auto type = caches.typesCache.getVoid();
			auto make = [&]( FragmentOrigin origin, FragmentCenter center, InvocationOrdering ordering )
			{
				return getHash( *caches.stmtCache.makeFragmentLayout( type, origin, center, ordering ) );
			};
			auto ref = make( FragmentOrigin::eLowerLeft, FragmentCenter::eHalfPixel, InvocationOrdering::eNone );
			astCheckEqual( ref, make( FragmentOrigin::eLowerLeft, FragmentCenter::eHalfPixel, InvocationOrdering::eNone ) )
			astCheckNotEqual( ref, make( FragmentOrigin::eUpperLeft, FragmentCenter::eHalfPixel, InvocationOrdering::eNone ) )
			astCheckNotEqual( ref, make( FragmentOrigin::eLowerLeft, FragmentCenter::eCenterInteger, InvocationOrdering::eNone ) )
			astCheckNotEqual( ref, make( FragmentOrigin::eLowerLeft, FragmentCenter::eHalfPixel, InvocationOrdering::ePixelInterlockOrdered ) )
		}
		if ( astOn( "Per vertex declaration" ) )
		{
			auto type = caches.typesCache.getInt32();
			astCheckEqual( getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eVertexOutput, type ) )
				, getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eVertexOutput, type ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eVertexOutput, type ) )
				, getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eGeometryInput, type ) ) )
			astCheckNotEqual( getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eVertexOutput, type ) )
				, getHash( *caches.stmtCache.makePerVertexDecl( stmt::PerVertexDecl::eVertexOutput, caches.typesCache.getUInt32() ) ) )
		}
		astTestEnd()
	}

	expr::ExprList makeList( expr::ExprPtr arg0 )
	{
		expr::ExprList result;
		result.push_back( std::move( arg0 ) );
		return result;
	}

	expr::ExprList makeList( expr::ExprPtr arg0
		, expr::ExprPtr arg1 )
	{
		expr::ExprList result;
		result.push_back( std::move( arg0 ) );
		result.push_back( std::move( arg1 ) );
		return result;
	}

	expr::ExprList makeList( expr::ExprPtr arg0
		, expr::ExprPtr arg1
		, expr::ExprPtr arg2
		, expr::ExprPtr arg3 )
	{
		expr::ExprList result;
		result.push_back( std::move( arg0 ) );
		result.push_back( std::move( arg1 ) );
		result.push_back( std::move( arg2 ) );
		result.push_back( std::move( arg3 ) );
		return result;
	}

	TEST( Hash, Expressions )
	{
		astTestBegin( "testExpressions" );
		Caches caches{ testCounts };
		auto & exprCache = caches.exprCache;
		auto & typesCache = caches.typesCache;
		auto hashOf = [&]( expr::ExprPtr expr )
		{
			return getHash( *caches.stmtCache.makeSimple( std::move( expr ) ) );
		};
		auto varA = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "a" );
		auto varB = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "b" );
		auto ident = [&]( var::VariablePtr var )
		{
			return exprCache.makeIdentifier( typesCache, std::move( var ) );
		};
		auto lit = [&]( int32_t value )
		{
			return exprCache.makeLiteral( typesCache, value );
		};
		if ( astOn( "AggrInit with identifier" ) )
		{
			auto vec = var::makeVariable( testCounts.getNextVarId(), typesCache.getVec2I32(), "v" );
			auto make = [&]( int32_t x, int32_t y )
			{
				return hashOf( exprCache.makeAggrInit( ident( vec ), makeList( lit( x ), lit( y ) ) ) );
			};
			astCheckEqual( make( 1, 2 ), make( 1, 2 ) )
			astCheckNotEqual( make( 1, 2 ), make( 2, 1 ) )
		}
		if ( astOn( "AggrInit without identifier" ) )
		{
			auto make = [&]( int32_t x, int32_t y )
			{
				return hashOf( exprCache.makeAggrInit( typesCache.getVec2I32(), makeList( lit( x ), lit( y ) ) ) );
			};
			astCheckEqual( make( 1, 2 ), make( 1, 2 ) )
			astCheckNotEqual( make( 1, 2 ), make( 1, 3 ) )
		}
		if ( astOn( "CompositeConstruct" ) )
		{
			auto make = [&]( type::Kind component, int32_t x )
			{
				return hashOf( exprCache.makeCompositeConstruct( expr::CompositeType::eVec2, component, makeList( lit( x ), lit( 2 ) ) ) );
			};
			auto makeVec4 = [&]()
			{
				return hashOf( exprCache.makeCompositeConstruct( expr::CompositeType::eVec4, type::Kind::eInt32, makeList( lit( 1 ), lit( 2 ), lit( 3 ), lit( 4 ) ) ) );
			};
			auto makeVec2x2 = [&]()
			{
				return hashOf( exprCache.makeCompositeConstruct( expr::CompositeType::eVec4, type::Kind::eInt32
					, makeList( exprCache.makeCompositeConstruct( expr::CompositeType::eVec2, type::Kind::eInt32, makeList( lit( 1 ), lit( 2 ) ) )
						, exprCache.makeCompositeConstruct( expr::CompositeType::eVec2, type::Kind::eInt32, makeList( lit( 3 ), lit( 4 ) ) ) ) ) );
			};
			astCheckEqual( make( type::Kind::eInt32, 1 ), make( type::Kind::eInt32, 1 ) )
			astCheckNotEqual( make( type::Kind::eInt32, 1 ), make( type::Kind::eUInt32, 1 ) )
			astCheckNotEqual( make( type::Kind::eInt32, 1 ), make( type::Kind::eInt32, 3 ) )
			astCheckEqual( makeVec4(), makeVec4() )
			astCheckNotEqual( makeVec4(), makeVec2x2() )
		}
		if ( astOn( "FnCall" ) )
		{
			auto functionType = typesCache.getFunction( typesCache.getInt32(), var::VariableList{} );
			auto funcA = var::makeVariable( testCounts.getNextVarId(), functionType, "funcA" );
			auto funcB = var::makeVariable( testCounts.getNextVarId(), functionType, "funcB" );
			auto make = [&]( var::VariablePtr func, int32_t arg )
			{
				return hashOf( exprCache.makeFnCall( typesCache.getInt32(), ident( func ), makeList( lit( arg ) ) ) );
			};
			astCheckEqual( make( funcA, 1 ), make( funcA, 1 ) )
			astCheckNotEqual( make( funcA, 1 ), make( funcB, 1 ) )
			astCheckNotEqual( make( funcA, 1 ), make( funcA, 2 ) )
		}
		if ( astOn( "Member FnCall" ) )
		{
			auto functionType = typesCache.getFunction( typesCache.getInt32(), var::VariableList{} );
			auto func = var::makeVariable( testCounts.getNextVarId(), functionType, "func" );
			auto make = [&]( var::VariablePtr owner )
			{
				return hashOf( exprCache.makeMemberFnCall( typesCache.getInt32(), ident( func ), ident( owner ), expr::ExprList{} ) );
			};
			astCheckEqual( make( varA ), make( varA ) )
			astCheckNotEqual( make( varA ), make( varB ) )
			astCheckNotEqual( make( varA ), hashOf( exprCache.makeFnCall( typesCache.getInt32(), ident( func ), expr::ExprList{} ) ) )
		}
		if ( astOn( "StorageImageAccessCall" ) )
		{
			type::ImageConfiguration config{};
			auto image = var::makeVariable( testCounts.getNextVarId(), typesCache.getImage( config ), "img" );
			auto make = [&]( expr::StorageImageAccess access )
			{
				return hashOf( exprCache.makeStorageImageAccessCall( typesCache.getVec2I32(), access, makeList( ident( image ) ) ) );
			};
			astCheckEqual( make( expr::StorageImageAccess::eImageSize1DI ), make( expr::StorageImageAccess::eImageSize1DI ) )
			astCheckNotEqual( make( expr::StorageImageAccess::eImageSize1DI ), make( expr::StorageImageAccess::eImageSize2DI ) )
		}
		if ( astOn( "CombinedImageAccessCall" ) )
		{
			type::ImageConfiguration config{};
			auto image = var::makeVariable( testCounts.getNextVarId(), typesCache.getCombinedImage( config ), "tex" );
			auto make = [&]( expr::CombinedImageAccess access )
			{
				return hashOf( exprCache.makeCombinedImageAccessCall( typesCache.getVec2I32(), access, makeList( ident( image ) ) ) );
			};
			astCheckEqual( make( expr::CombinedImageAccess::eTextureSize1DI ), make( expr::CombinedImageAccess::eTextureSize1DI ) )
			astCheckNotEqual( make( expr::CombinedImageAccess::eTextureSize1DI ), make( expr::CombinedImageAccess::eTextureSize2DI ) )
		}
		if ( astOn( "IntrinsicCall" ) )
		{
			auto vec = var::makeVariable( testCounts.getNextVarId(), typesCache.getVec2I32(), "v" );
			auto make = [&]( expr::Intrinsic intrinsic )
			{
				return hashOf( exprCache.makeIntrinsicCall( typesCache.getVec2I32(), intrinsic, makeList( ident( vec ) ) ) );
			};
			astCheckEqual( make( expr::Intrinsic::eAbs2I ), make( expr::Intrinsic::eAbs2I ) )
			astCheckNotEqual( make( expr::Intrinsic::eAbs2I ), make( expr::Intrinsic::eSign2I ) )
		}
		if ( astOn( "MbrSelect" ) )
		{
			auto type = typesCache.getStruct( type::MemoryLayout::eStd140, "outer" );
			type->declMember( "inner0", typesCache.getInt32() );
			type->declMember( "inner1", typesCache.getInt32() );
			auto outer = var::makeVariable( testCounts.getNextVarId(), type, "outer" );
			auto make = [&]( uint32_t index, var::Flag flag )
			{
				return hashOf( exprCache.makeMbrSelect( ident( outer ), index, uint64_t( flag ) ) );
			};
			astCheckEqual( make( 0u, var::Flag::eShaderInput ), make( 0u, var::Flag::eShaderInput ) )
			astCheckNotEqual( make( 0u, var::Flag::eShaderInput ), make( 1u, var::Flag::eShaderInput ) )
			astCheckNotEqual( make( 0u, var::Flag::eShaderInput ), make( 0u, var::Flag::eShaderOutput ) )
		}
		if ( astOn( "Question" ) )
		{
			auto make = [&]( bool ctrl, int32_t trueValue, int32_t falseValue )
			{
				return hashOf( exprCache.makeQuestion( typesCache.getInt32()
					, exprCache.makeLiteral( typesCache, ctrl )
					, lit( trueValue )
					, lit( falseValue ) ) );
			};
			astCheckEqual( make( true, 1, 2 ), make( true, 1, 2 ) )
			astCheckNotEqual( make( true, 1, 2 ), make( false, 1, 2 ) )
			astCheckNotEqual( make( true, 1, 2 ), make( true, 2, 1 ) )
			astCheckNotEqual( make( true, 1, 2 ), make( true, 1, 3 ) )
		}
		if ( astOn( "StreamAppend" ) )
		{
			astCheckEqual( hashOf( exprCache.makeStreamAppend( ident( varA ) ) ), hashOf( exprCache.makeStreamAppend( ident( varA ) ) ) )
			astCheckNotEqual( hashOf( exprCache.makeStreamAppend( ident( varA ) ) ), hashOf( exprCache.makeStreamAppend( ident( varB ) ) ) )
		}
		if ( astOn( "Swizzle" ) )
		{
			auto vec = var::makeVariable( testCounts.getNextVarId(), typesCache.getVec4I32(), "v" );
			auto make = [&]( expr::SwizzleKind swizzle )
			{
				return hashOf( exprCache.makeSwizzle( ident( vec ), swizzle ) );
			};
			astCheckEqual( make( expr::SwizzleKind{ expr::SwizzleKind::e0 } ), make( expr::SwizzleKind{ expr::SwizzleKind::e0 } ) )
			astCheckNotEqual( make( expr::SwizzleKind{ expr::SwizzleKind::e0 } ), make( expr::SwizzleKind{ expr::SwizzleKind::e1 } ) )
		}
		astTestEnd()
	}

	TEST( Hash, Declarations )
	{
		astTestBegin( "testDeclarations" );
		Caches caches{ testCounts };
		auto & stmtCache = caches.stmtCache;
		auto & exprCache = caches.exprCache;
		auto & typesCache = caches.typesCache;
		type::ImageConfiguration config{};
		if ( astOn( "AccelerationStructureDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getAccelerationStructure(), "as" );
			astCheckEqual( getHash( *stmtCache.makeAccelerationStructureDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeAccelerationStructureDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeAccelerationStructureDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeAccelerationStructureDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeAccelerationStructureDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeAccelerationStructureDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "ImageDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getImage( config ), "img" );
			astCheckEqual( getHash( *stmtCache.makeImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeImageDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeImageDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeImageDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "CombinedImageDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getCombinedImage( config, true ), "tex" );
			astCheckEqual( getHash( *stmtCache.makeCombinedImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeCombinedImageDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeCombinedImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeCombinedImageDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeCombinedImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeCombinedImageDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "SampledImageDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getSampledImage( config ), "img" );
			astCheckEqual( getHash( *stmtCache.makeSampledImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeSampledImageDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeSampledImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeSampledImageDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeSampledImageDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeSampledImageDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "InOutCallableDataVariableDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "data" );
			astCheckEqual( getHash( *stmtCache.makeInOutCallableDataVariableDecl( var, 1u ) ), getHash( *stmtCache.makeInOutCallableDataVariableDecl( var, 1u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeInOutCallableDataVariableDecl( var, 1u ) ), getHash( *stmtCache.makeInOutCallableDataVariableDecl( var, 2u ) ) )
		}
		if ( astOn( "InOutRayPayloadVariableDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "payload" );
			astCheckEqual( getHash( *stmtCache.makeInOutRayPayloadVariableDecl( var, 1u ) ), getHash( *stmtCache.makeInOutRayPayloadVariableDecl( var, 1u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeInOutRayPayloadVariableDecl( var, 1u ) ), getHash( *stmtCache.makeInOutRayPayloadVariableDecl( var, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeInOutRayPayloadVariableDecl( var, 1u ) ), getHash( *stmtCache.makeInOutCallableDataVariableDecl( var, 1u ) ) )
		}
		if ( astOn( "BufferReferenceDecl" ) )
		{
			astCheckEqual( getHash( *stmtCache.makeBufferReferenceDecl( typesCache.getInt32() ) ), getHash( *stmtCache.makeBufferReferenceDecl( typesCache.getInt32() ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeBufferReferenceDecl( typesCache.getInt32() ) ), getHash( *stmtCache.makeBufferReferenceDecl( typesCache.getFloat() ) ) )
		}
		if ( astOn( "StructureDecl" ) )
		{
			auto typeA = typesCache.getStruct( type::MemoryLayout::eStd140, "StructA" );
			typeA->declMember( "a", typesCache.getInt32() );
			auto typeB = typesCache.getStruct( type::MemoryLayout::eStd140, "StructB" );
			typeB->declMember( "a", typesCache.getFloat() );
			astCheckEqual( getHash( *stmtCache.makeStructureDecl( typeA ) ), getHash( *stmtCache.makeStructureDecl( typeA ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeStructureDecl( typeA ) ), getHash( *stmtCache.makeStructureDecl( typeB ) ) )
		}
		if ( astOn( "FunctionDecl" ) )
		{
			auto functionTypeI = typesCache.getFunction( typesCache.getInt32(), var::VariableList{} );
			auto functionTypeF = typesCache.getFunction( typesCache.getFloat(), var::VariableList{} );
			auto id = testCounts.getNextVarId();
			auto funcI = var::makeFunction( id, functionTypeI, "func" );
			auto funcF = var::makeFunction( id, functionTypeF, "func" );
			astCheckEqual( getHash( *stmtCache.makeFunctionDecl( funcI ) ), getHash( *stmtCache.makeFunctionDecl( funcI ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeFunctionDecl( funcI ) ), getHash( *stmtCache.makeFunctionDecl( funcF ) ) )
		}
		if ( astOn( "ConstantBufferDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getUniformBuffer( "Buffer" ), "buffer" );
			astCheckEqual( getHash( *stmtCache.makeConstantBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeConstantBufferDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeConstantBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeConstantBufferDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeConstantBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeConstantBufferDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "ShaderBufferDecl" ) )
		{
			auto type = typesCache.getStorageBuffer( "SsboType" );
			type->registerMember( "data", typesCache.getInt32() );
			auto var = var::makeVariable( testCounts.getNextVarId(), type, "ssbo", var::Flag::eUniform );
			astCheckEqual( getHash( *stmtCache.makeShaderBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeShaderBufferDecl( var, 1u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeShaderBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeShaderBufferDecl( var, 3u, 2u ) ) )
			astCheckNotEqual( getHash( *stmtCache.makeShaderBufferDecl( var, 1u, 2u ) ), getHash( *stmtCache.makeShaderBufferDecl( var, 1u, 3u ) ) )
		}
		if ( astOn( "PushConstantsBufferDecl" ) )
		{
			auto member = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "i" );
			auto make = [&]( std::string name, type::MemoryLayout layout, bool withMember )
			{
				auto stmt = stmtCache.makePushConstantsBufferDecl( std::move( name ), layout );
				if ( withMember )
					stmt->add( stmtCache.makeVariableDecl( member ) );
				return getHash( *stmt );
			};
			auto ref = make( "Buffer", type::MemoryLayout::eC, true );
			astCheckEqual( ref, make( "Buffer", type::MemoryLayout::eC, true ) )
			astCheckNotEqual( ref, make( "Other", type::MemoryLayout::eC, true ) )
			astCheckNotEqual( ref, make( "Buffer", type::MemoryLayout::eStd430, true ) )
			astCheckNotEqual( ref, make( "Buffer", type::MemoryLayout::eC, false ) )
		}
		if ( astOn( "SpecialisationConstantDecl" ) )
		{
			auto var = var::makeVariable( testCounts.getNextVarId(), typesCache.getInt32(), "spec", var::Flag::eSpecialisationConstant );
			auto make = [&]( uint32_t location, int32_t value )
			{
				return getHash( *stmtCache.makeSpecialisationConstantDecl( var, location, exprCache.makeLiteral( typesCache, value ) ) );
			};
			astCheckEqual( make( 1u, 18 ), make( 1u, 18 ) )
			astCheckNotEqual( make( 1u, 18 ), make( 2u, 18 ) )
			astCheckNotEqual( make( 1u, 18 ), make( 1u, 19 ) )
		}
		if ( astOn( "DispatchMesh" ) )
		{
			auto payload = var::makeVariable( testCounts.getNextVarId(), typesCache.getTaskPayload( typesCache.getUInt32() ), "payload" );
			auto make = [&]( uint32_t x, uint32_t y, uint32_t z )
			{
				return getHash( *stmtCache.makeDispatchMesh( exprCache.makeLiteral( typesCache, x )
					, exprCache.makeLiteral( typesCache, y )
					, exprCache.makeLiteral( typesCache, z )
					, exprCache.makeIdentifier( typesCache, payload ) ) );
			};
			astCheckEqual( make( 1u, 2u, 3u ), make( 1u, 2u, 3u ) )
			astCheckNotEqual( make( 1u, 2u, 3u ), make( 4u, 2u, 3u ) )
			astCheckNotEqual( make( 1u, 2u, 3u ), make( 1u, 4u, 3u ) )
			astCheckNotEqual( make( 1u, 2u, 3u ), make( 1u, 2u, 4u ) )
		}
		astTestEnd()
	}
}

astTestSuiteMain()
