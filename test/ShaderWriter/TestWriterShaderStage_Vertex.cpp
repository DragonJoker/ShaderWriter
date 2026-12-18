#include "WriterCommon.hpp"

#pragma warning( disable:5245 )
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wunused-member-function"

namespace
{
	template< ast::var::Flag FlagT >
	struct PositionT
		: sdw::StructInstance
	{
		PositionT( sdw::ShaderWriter & writer
			, sdw::expr::ExprPtr expr
			, bool enabled = true )
			: sdw::StructInstance{ writer, std::move( expr ), enabled }
			, position{ getMember< sdw::Vec3 >( "position" ) }
		{
		}

		SDW_DeclStructInstance( , PositionT );

		static ast::type::IOStructPtr makeIOType( ast::type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( "Position"
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				result->declMember( "position"
					, ast::type::Kind::eVec3F
					, ast::type::NotArray
					, 0u );
			}

			return result;
		}

		static ast::type::BaseStructPtr makeType( ast::type::TypesCache & cache )
		{
			auto result = cache.getStruct( ast::type::MemoryLayout::eC
				, "Position" );

			if ( result->empty() )
			{
				result->declMember( "position"
					, ast::type::Kind::eVec3F
					, ast::type::NotArray );
			}

			return result;
		}

		sdw::Vec3 position;
	};

	template< sdw::var::Flag FlagT >
	struct PosTexT
		: sdw::StructInstance
	{
		PosTexT( sdw::ShaderWriter & writer
			, sdw::expr::ExprPtr expr
			, bool enabled = true )
			: sdw::StructInstance{ writer, std::move( expr ), enabled }
			, position{ getMember< sdw::Vec2 >( "position" ) }
			, texcoord{ getMember< sdw::Vec2 >( "texcoord" ) }
		{
		}

		SDW_DeclStructInstance( , PosTexT );

		static sdw::type::IOStructPtr makeIOType( sdw::type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( "PosTex"
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				result->declMember( "position"
					, sdw::type::Kind::eVec2F
					, sdw::type::NotArray
					, 0u );
				result->declMember( "texcoord"
					, sdw::type::Kind::eVec2F
					, sdw::type::NotArray
					, 1u );
			}

			return result;
		}

		static sdw::type::BaseStructPtr makeType( sdw::type::TypesCache & cache )
		{
			auto result = cache.getStruct( sdw::type::MemoryLayout::eC
				, "PosTex" );

			if ( result->empty() )
			{
				result->declMember( "position"
					, sdw::type::Kind::eVec2F
					, sdw::type::NotArray );
				result->declMember( "texcoord"
					, sdw::type::Kind::eVec2F
					, sdw::type::NotArray );
			}

			return result;
		}

		sdw::Vec2 position;
		sdw::Vec2 texcoord;
	};

	template< ast::var::Flag FlagT >
	struct SmaaVertexInT
		: sdw::StructInstance
	{
		SmaaVertexInT( sdw::ShaderWriter & writer
			, sdw::expr::ExprPtr expr
			, bool enabled = true )
			: sdw::StructInstance{ writer, std::move( expr ), enabled }
			, position{ getMember< sdw::Vec2 >( "position" ) }
			, texcoord{ getMember< sdw::Vec2 >( "texcoord" ) }
		{
		}

		SDW_DeclStructInstance( , SmaaVertexInT );

		static ast::type::IOStructPtr makeIOType( ast::type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( "SmaaVertex"
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				result->declMember( "position"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray
					, 0u );
				result->declMember( "texcoord"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray
					, 1u );
			}

			return result;
		}

		static ast::type::BaseStructPtr makeType( ast::type::TypesCache & cache )
		{
			auto result = cache.getStruct( ast::type::MemoryLayout::eC
				, "SmaaVertex" );

			if ( result->empty() )
			{
				result->declMember( "position"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray );
				result->declMember( "texcoord"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray );
			}

			return result;
		}

		sdw::Vec2 position;
		sdw::Vec2 texcoord;
	};

	template< ast::var::Flag FlagT >
	struct SmaaVertexOutT
		: sdw::StructInstance
	{
		SmaaVertexOutT( sdw::ShaderWriter & writer
			, sdw::expr::ExprPtr expr
			, bool enabled = true )
			: sdw::StructInstance{ writer, std::move( expr ), enabled }
			, texcoord{ getMember< sdw::Vec2 >( "texcoord" ) }
			, offset{ getMemberArray< sdw::Vec4 >( "offset" ) }
		{
		}

		SDW_DeclStructInstance( , SmaaVertexOutT );

		static ast::type::IOStructPtr makeIOType( ast::type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( "SmaaVertex"
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				result->declMember( "texcoord"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray
					, 0u );
				result->declMember( "offset"
					, ast::type::Kind::eVec4F
					, 3u
					, 1u );
			}

			return result;
		}

		static ast::type::BaseStructPtr makeType( ast::type::TypesCache & cache )
		{
			auto result = cache.getStruct( ast::type::MemoryLayout::eC
				, "SmaaVertex" );

			if ( result->empty() )
			{
				result->declMember( "texcoord"
					, ast::type::Kind::eVec2F
					, ast::type::NotArray );
				result->declMember( "offset"
					, ast::type::Kind::eVec4F
					, 3u );
			}

			return result;
		}

		sdw::Vec2 texcoord;
		sdw::Array< sdw::Vec4 > offset;
	};

	using Vertex = SDWTest;

	TEST_F( Vertex, construction )
	{
		sdwTestBegin( "construction" );
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
		}
		{
			sdw::VertexWriter writer{ 0u, &testCounts.allocator };
		}
		{
			sdw::VertexWriter writer{ ast::stmt::FunctionFlag::eNone, &testCounts.allocator };
		}
		{
			sdw::VertexWriter writer{ ast::stmt::FunctionFlag::eMaximalReconvergence, &testCounts.allocator };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eVertex, &testCounts.allocator };
			sdw::VertexWriter writer{ builder };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eVertex, &testCounts.allocator };
			sdw::VertexWriter writer{ builder, 0u };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eVertex, &testCounts.allocator };
			sdw::VertexWriter writer{ builder, ast::stmt::FunctionFlag::eNone };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eVertex, &testCounts.allocator };
			sdw::VertexWriter writer{ builder, ast::stmt::FunctionFlag::eMaximalReconvergence };
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, noSpecificIO )
	{
		sdwTestBegin( "noSpecificIO" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };

			writer.implementMainT< VoidT, VoidT >( [&]( VertexInT< VoidT > in
				, VertexOutT< VoidT > out )
				{
					auto inType = in.getType();
					astRequire( inType->getRawKind() == ast::type::Kind::eStruct );

					auto outType = out.getType();
					astRequire( outType->getRawKind() == ast::type::Kind::eStruct );

					writer.declLocale( "drawID", in.drawID );
					writer.declLocale( "baseInstance", in.baseInstance );
					writer.declLocale( "baseVertex", in.baseVertex );
					writer.declLocale( "instanceIndex", in.instanceIndex );
					writer.declLocale( "vertexIndex", in.vertexIndex );
					out.vtx.position = vec4( 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMemberInputOnly )
	{
		sdwTestBegin( "specificMemberInputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };

			writer.implementMainT< PositionT, VoidT >( [&]( VertexInT< PositionT > in
				, VertexOutT< VoidT > out )
				{
					out.vtx.position = vec4( in.position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificGlobalInputOnly )
	{
		sdwTestBegin( "specificGlobalInputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto position = writer.declInput< Vec3 >( "position", 0u );

			writer.implementMainT< VoidT, VoidT >( [&]( VertexInT< VoidT > in
				, VertexOutT< VoidT > out )
				{
					out.vtx.position = vec4( position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMixedInputOnly )
	{
		sdwTestBegin( "specificMixedInputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto offset = writer.declInput< Vec3 >( "offset", 1u );

			writer.implementMainT< PositionT, VoidT >( [&]( VertexInT< PositionT > in
				, VertexOutT< VoidT > out )
				{
					out.vtx.position = vec4( in.position + offset, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMemberOutputOnly )
	{
		sdwTestBegin( "specificMemberOutputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };

			writer.implementMainT< VoidT, PositionT >( [&]( VertexInT< VoidT > in
				, VertexOutT< PositionT > out )
				{
					out.position = vec3( 1.0_f );
					out.vtx.position = vec4( out.position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificGlobalOutputOnly )
	{
		sdwTestBegin( "specificGlobalOutputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto position = writer.declOutput< Vec3 >( "position", 0u );

			writer.implementMainT< VoidT, VoidT >( [&]( VertexInT< VoidT > in
				, VertexOutT< VoidT > out )
				{
					position = vec3( 1.0_f );
					out.vtx.position = vec4( position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMixedOutputOnly )
	{
		sdwTestBegin( "specificMixedOutputOnly" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto offset = writer.declOutput< Vec3 >( "offset", 1u );

			writer.implementMainT< VoidT, PositionT >( [&]( VertexInT< VoidT > in
				, VertexOutT< PositionT > out )
				{
					offset = vec3( 2.0_f );
					out.position = vec3( 1.0_f );
					out.vtx.position = vec4( out.position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMemberInAndOut )
	{
		sdwTestBegin( "specificMemberInAndOut" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };

			writer.implementMainT< PositionT, PositionT >( [&]( VertexInT< PositionT > in
				, VertexOutT< PositionT > out )
				{
					out.position = in.position;
					out.vtx.position = vec4( in.position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificGlobalInAndOut )
	{
		sdwTestBegin( "specificGlobalInAndOut" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto inPosition = writer.declInput< Vec3 >( "inPosition", 0u );
			auto outPosition = writer.declOutput< Vec3 >( "outPosition", 0u );

			writer.implementMainT< VoidT, VoidT >( [&]( VertexInT< VoidT > in
				, VertexOutT< VoidT > out )
				{
					outPosition = inPosition;
					out.vtx.position = vec4( inPosition, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, specificMixedInAndOut )
	{
		sdwTestBegin( "specificMixedInAndOut" );
		using namespace sdw;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };
			auto inOffset = writer.declInput< Vec3 >( "inOffset", 1u );
			auto outOffset = writer.declOutput< Vec3 >( "outOffset", 1u );

			writer.implementMainT< PositionT, PositionT >( [&]( VertexInT< PositionT > in
				, VertexOutT< PositionT > out )
				{
					outOffset = inOffset;
					out.position = in.position;
					out.vtx.position = vec4( in.position, 1.0_f );
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, vertex )
	{
		sdwTestBegin( "vertex" );
		using namespace sdw;
		sdw::VertexWriter writer{ &testCounts.allocator };

		writer.implementMainT< PosTexT, PosTexT >( [&]( sdw::VertexInT< PosTexT > in
			, sdw::VertexOutT< PosTexT > out )
			{
				out.texcoord = in.texcoord;
				out.position = in.position;
				out.vtx.position = vec4( in.position.xy(), 0.0, 1.0 );
			} );

		test::writeShader( writer
			, testCounts, CurrentCompilers );
		sdwTestEnd()
	}

	namespace posOff
	{
		template< sdw::var::Flag FlagT >
		struct PositionT
			: sdw::StructInstance
		{
			PositionT( sdw::ShaderWriter & writer
				, sdw::expr::ExprPtr expr
				, bool enabled = true )
				: sdw::StructInstance{ writer, std::move( expr ), enabled }
				, position{ getMember< sdw::Vec4 >( "position" ) }
				, texoff{ getMember< sdw::Vec2 >( "texoff" ) }
			{
			}

			SDW_DeclStructInstance( , PositionT );

			static sdw::type::IOStructPtr makeIOType( sdw::type::TypesCache & cache
				, ast::EntryPoint entryPoint )
			{
				auto result = cache.getIOStruct( "Position"
					, entryPoint
					, FlagT );

				if ( result->empty() )
				{
					result->declMember( "position"
						, sdw::type::Kind::eVec4F
						, sdw::type::NotArray
						, 0u );
					result->declMember( "texoff"
						, sdw::type::Kind::eVec2F
						, sdw::type::NotArray
						, 1u );
				}

				return result;
			}

			static sdw::type::BaseStructPtr makeType( sdw::type::TypesCache & cache )
			{
				auto result = cache.getStruct( sdw::type::MemoryLayout::eC
					, "Position" );

				if ( result->empty() )
				{
					result->declMember( "position"
						, sdw::type::Kind::eVec4F
						, sdw::type::NotArray );
					result->declMember( "texoff"
						, sdw::type::Kind::eVec2F
						, sdw::type::NotArray );
				}

				return result;
			}

			sdw::Vec4 position;
			sdw::Vec2 texoff;
		};
		using InputPosition = PositionT< sdw::var::Flag::eShaderInput >;
		using OutputPosition = PositionT< sdw::var::Flag::eShaderOutput >;
	}

	TEST_F( Vertex, constVectorShuffle )
	{
		sdwTestBegin( "constVectorShuffle" );
		using namespace sdw;
		{
			using namespace sdw;
			sdw::VertexWriter writer{ &testCounts.allocator };

			// Shader constants
			auto constVec = writer.declConstant( "constVec"
				, vec4( 300.0_f ) );

			writer.implementMainT< VoidT, VoidT >( [&]( VertexInT< VoidT >
				, VertexOutT< VoidT > )
				{
					auto loc = writer.declLocale( "loc"
						, length( constVec.xyxy() ) );
				} );
			test::writeShader( writer
				, testCounts, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Vertex, smaaEdgeDetectionVS )
	{
		sdwTestBegin( "smaaEdgeDetectionVS" );
		using namespace sdw;
		using namespace posOff;
		{
			sdw::VertexWriter writer{ &testCounts.allocator };

			float w = 300;
			float h = 200;
			std::array< float, 4u > renderTargetMetrics{ 1.0f / w, 1.0f / h, w, h };

			auto outTexcoord = writer.declOutput< Vec2 >( "outTexcoord", 0u );
			auto outOffset = writer.declOutputArray< Vec4 >( "outOffset", 1u, 3u );

			// Shader constants
			auto c3d_rtMetrics = writer.declConstant( "SMAA_RT_METRICS"
				, vec4( Float( renderTargetMetrics[0] ), renderTargetMetrics[1], renderTargetMetrics[2], renderTargetMetrics[3] ) );

			/**
			 * Edge Detection Vertex Shader
			 */
			auto SMAAEdgeDetectionVS = writer.implementFunction< sdw::Void >( "SMAAEdgeDetectionVS"
				, [&]( Vec2 const & texCoord
					, Array< Vec4 > offset )
				{
					offset[0] = fma( c3d_rtMetrics.xyxy(), vec4( Float{ -1.0f }, 0.0_f, 0.0_f, Float{ -1.0f } ), vec4( texCoord.xy(), texCoord.xy() ) );
					offset[1] = fma( c3d_rtMetrics.xyxy(), vec4( 1.0_f, 0.0_f, 0.0_f, 1.0_f ), vec4( texCoord.xy(), texCoord.xy() ) );
					offset[2] = fma( c3d_rtMetrics.xyxy(), vec4( Float{ -2.0f }, 0.0_f, 0.0_f, Float{ -2.0f } ), vec4( texCoord.xy(), texCoord.xy() ) );
				}
				, InVec2{ writer, "texCoord" }
				, OutVec4Array{ writer, "offset", 3u } );

			writer.implementMainT< SmaaVertexInT, VoidT >( [&]( sdw::VertexInT< SmaaVertexInT > in
				, sdw::VertexOutT< VoidT > out )
				{
					out.vtx.position = vec4( in.position, 0.0_f, 1.0_f );
					outTexcoord = in.texcoord;
					outOffset[0] = vec4( 0.0_f );
					outOffset[1] = vec4( 0.0_f );
					outOffset[2] = vec4( 0.0_f );
					SMAAEdgeDetectionVS( outTexcoord, outOffset );
				} );
			test::writeShader( writer
				, testCounts, CurrentCompilers );
		}
		sdwTestEnd()
	}
}

sdwTestSuiteMain()
