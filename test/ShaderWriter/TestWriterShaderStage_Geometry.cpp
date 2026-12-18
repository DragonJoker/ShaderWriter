#include "WriterCommon.hpp"

#pragma clang diagnostic ignored "-Wunused-member-function"

namespace
{
	template< sdw::var::Flag FlagT >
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

		static sdw::type::IOStructPtr makeIOType( sdw::type::TypesCache & cache
			, ast::EntryPoint entryPoint )
		{
			auto result = cache.getIOStruct( "Position"
				, entryPoint
				, FlagT );

			if ( result->empty() )
			{
				result->declMember( "position"
					, sdw::type::Kind::eVec3F
					, sdw::type::NotArray
					, 0u );
			}

			return result;
		}

		static sdw::type::BaseStructPtr makeType( sdw::type::TypesCache & cache )
		{
			auto result = cache.getStruct( sdw::type::MemoryLayout::eStd430
				, "Position" );

			if ( result->empty() )
			{
				result->declMember( "position"
					, sdw::type::Kind::eVec3F
					, sdw::type::NotArray );
			}

			return result;
		}

		sdw::Vec3 position;
	};
	using InputPosition = PositionT< sdw::var::Flag::eShaderInput >;

	using Geometry = SDWTest;

	TEST_F( Geometry, construction )
	{
		sdwTestBegin( "construction" );
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
		}
		{
			sdw::GeometryWriter writer{ 0u, &testCounts.allocator };
		}
		{
			sdw::GeometryWriter writer{ ast::stmt::FunctionFlag::eNone, &testCounts.allocator };
		}
		{
			sdw::GeometryWriter writer{ ast::stmt::FunctionFlag::eMaximalReconvergence, &testCounts.allocator };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eGeometry, &testCounts.allocator };
			sdw::GeometryWriter writer{ builder };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eGeometry, &testCounts.allocator };
			sdw::GeometryWriter writer{ builder, 0u };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eGeometry, &testCounts.allocator };
			sdw::GeometryWriter writer{ builder, ast::stmt::FunctionFlag::eNone };
		}
		{
			ast::ShaderBuilder builder{ ast::ShaderStage::eGeometry, &testCounts.allocator };
			sdw::GeometryWriter writer{ builder, ast::stmt::FunctionFlag::eMaximalReconvergence };
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, noSpecificIO )
	{
		sdwTestBegin( "noSpecificIO" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };

			writer.implementMainT< 1u, PointList, PointStream >( [&]( GeometryIn in
				, PointList list
				, PointStream out )
				{
					auto listType = list.getType();
					astRequire( listType->getKind() == ast::type::Kind::eGeometryInput );
					auto geometryInputType = static_cast< ast::type::GeometryInputPtr >( listType );
					astCheckEqual( geometryInputType->getType()->getKind(), ast::type::Kind::eStruct );

					auto outType = out.getType();
					astRequire( outType->getKind() == ast::type::Kind::eGeometryOutput );
					auto geometryOutputType = static_cast< ast::type::GeometryOutputPtr >( outType );
					astCheckEqual( geometryOutputType->getType()->getKind(), ast::type::Kind::eStruct );
					astCheckEqual( geometryOutputType->getCount(), 1u );
					astCheckEqual( geometryOutputType->getLayout(), ast::type::OutputLayout::ePointList );

					auto inType = in.getType();
					astRequire( inType->getKind() == ast::type::Kind::eStruct );

					writer.declLocale( "invocationID", in.invocationID );
					writer.declLocale( "primitiveID", in.primitiveID );

					out.layer = 0_i;
					out.viewportIndex = 0_i;
					out.primitiveID = in.primitiveID;

					out.vtx.position = list[0].vtx.position;
					out.append();
					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificMemberInputOnly )
	{
		sdwTestBegin( "specificMemberInputOnly" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< PositionT >;

			writer.implementMainT< 3u, MyTriangleList, TriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, TriangleStream out )
				{
					auto outType = out.getType();
					astRequire( outType->getKind() == ast::type::Kind::eGeometryOutput );
					auto geometryOutputType = static_cast< ast::type::GeometryOutputPtr >( outType );
					astCheckEqual( geometryOutputType->getType()->getKind(), ast::type::Kind::eStruct );
					astCheckEqual( geometryOutputType->getCount(), 3u );
					astCheckEqual( geometryOutputType->getLayout(), ast::type::OutputLayout::eTriangleStrip );

					out.primitiveID = in.primitiveID;
					out.vtx.position = vec4( list[0].position, 0.0_f ) + list[0].vtx.position;
					out.append();

					out.vtx.position = vec4( list[1].position, 0.0_f ) + list[1].vtx.position;
					out.append();

					out.vtx.position = vec4( list[2].position, 0.0_f ) + list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificGlobalInputOnly )
	{
		sdwTestBegin( "specificGlobalOnly" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< VoidT >;
			auto offset = writer.declInputArray< Vec3 >( "offset", 1u, 3u );

			writer.implementMainT< 3u, MyTriangleList, TriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, TriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.vtx.position = vec4( offset[0], 0.0_f ) + list[0].vtx.position;
					out.append();

					out.vtx.position = vec4( offset[1], 0.0_f ) + list[1].vtx.position;
					out.append();

					out.vtx.position = vec4( offset[2], 0.0_f ) + list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificMixedInputOnly )
	{
		sdwTestBegin( "specificMixedInputOnly" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< PositionT >;
			auto offset = writer.declInputArray< Vec3 >( "offset", 1u, 3u );

			writer.implementMainT< 3u, MyTriangleList, TriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, TriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.vtx.position = vec4( list[0].position, 0.0_f ) + vec4( offset[0], 0.0_f ) + list[0].vtx.position;
					out.append();

					out.vtx.position = vec4( list[1].position, 0.0_f ) + vec4( offset[1], 0.0_f ) + list[1].vtx.position;
					out.append();

					out.vtx.position = vec4( list[2].position, 0.0_f ) + vec4( offset[2], 0.0_f ) + list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificMemberOutputOnly )
	{
		sdwTestBegin( "specificMemberOutputOnly" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleStream = sdw::TriangleStreamT< PositionT >;

			writer.implementMainT< 3u, TriangleList, MyTriangleStream >( [&]( GeometryIn in
				, TriangleList list
				, MyTriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.position = list[0].vtx.position.xyz();
					out.vtx.position = list[0].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[1].vtx.position.xyz();
					out.vtx.position = list[1].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[2].vtx.position.xyz();
					out.vtx.position = list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificMemberInAndOut )
	{
		sdwTestBegin( "specificMemberInAndOut" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< PositionT >;
			using MyTriangleStream = sdw::TriangleStreamT< PositionT >;

			writer.implementMainT< 3u, MyTriangleList, MyTriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, MyTriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.position = list[0].position;
					out.vtx.position = list[0].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[1].position;
					out.vtx.position = list[1].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[2].position;
					out.vtx.position = list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificGlobalInAndOut )
	{
		sdwTestBegin( "specificGlobalInAndOut" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< VoidT >;
			using MyTriangleStream = sdw::TriangleStreamT< PositionT >;
			auto offset = writer.declInputArray< Vec3 >( "offset", 1u, 3u );

			writer.implementMainT< 3u, MyTriangleList, MyTriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, MyTriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.position = offset[0];
					out.vtx.position = list[0].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = offset[1];
					out.vtx.position = list[1].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = offset[2];
					out.vtx.position = list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}

	TEST_F( Geometry, specificMixedInAndOut )
	{
		sdwTestBegin( "specificMixedInAndOut" );
		using namespace sdw;
		{
			sdw::GeometryWriter writer{ &testCounts.allocator };
			using MyTriangleList = sdw::TriangleListT< PositionT >;
			using MyTriangleStream = sdw::TriangleStreamT< PositionT >;
			auto offset = writer.declInputArray< Vec3 >( "offset", 1u, 3u );

			writer.implementMainT< 3u, MyTriangleList, MyTriangleStream >( [&]( GeometryIn in
				, MyTriangleList list
				, MyTriangleStream out )
				{
					out.primitiveID = in.primitiveID;
					out.position = list[0].position + offset[0];
					out.vtx.position = list[0].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[1].position + offset[1];
					out.vtx.position = list[1].vtx.position;
					out.append();

					out.primitiveID = in.primitiveID;
					out.position = list[2].position + offset[2];
					out.vtx.position = list[2].vtx.position;
					out.append();

					out.restartStrip();
				} );
			test::writeShader( writer
				, testCounts
				, CurrentCompilers );
		}
		sdwTestEnd()
	}
}

sdwTestSuiteMain()
