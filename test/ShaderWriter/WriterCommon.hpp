#pragma once

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunsequenced"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsequence-point"

#include "Common.hpp"
#include "WriterCommonHelpers.hpp"

#include <set>
#include <vector>

#if defined( _WIN32 )
#	if defined( TestWriterCommon_EXPORTS )
#		define SDWTest_API __declspec( dllexport )
#	else
#		define SDWTest_API __declspec( dllimport )
#	endif
#else
#	define SDWTest_API
#endif

#ifndef ForceDisplayShaders
#	define ForceDisplayShaders false
#endif

#define MakeSPVVersion( major, minor ) uint32_t( ( uint32_t( major ) << 16u ) | ( uint32_t( minor ) << 8u ) )
#define MakeVkVersion( major, minor ) uint32_t( ( uint32_t( major ) << 22 ) | ( uint32_t( minor ) << 12 ) )
#define MakeHLSLVersion( major, minor ) uint32_t( ( uint32_t( major ) * 10 ) + uint32_t( minor ) )
#define MakeGLSLVersion( major, minor ) uint32_t( ( uint32_t( major ) * 100 ) + ( uint32_t( minor ) * 10 ) )

#define CompilerSPIRVToggleAll( v ) test::SpirvCompiler{ v }
#define CompilerSPIRVDisabled test::SpirvCompiler{ false }
#define CompilerSPIRVEnableAll test::SpirvCompiler{ true }
#define CompilerSPIRVEnableOne( vkMajor, vkMinor, spvMajor, spvMinor, debugLevel ) test::SpirvCompiler{ vkMajor, vkMinor, spvMajor, spvMinor, debugLevel }
#define CompilerSPIRVIgnoreVersion( major, minor ) test::SpirvCompiler{ major, minor }

#define CompilerGLSLToggleAll( v ) test::GlslCompiler{ v }
#define CompilerGLSLDisabled test::GlslCompiler{ false }
#define CompilerGLSLEnableAll test::GlslCompiler{ true }
#define CompilerGLSLEnableOne( major, minor ) test::GlslCompiler{ major, minor }

#define CompilerHLSLToggleAll( v ) test::HlslCompiler{ v }
#define CompilerHLSLDisabled test::HlslCompiler{ false }
#define CompilerHLSLEnableAll test::HlslCompiler{ true }
#define CompilerHLSLEnableOne( mdlMajor, mdlMinor, rttMajor, rttMinor ) test::HlslCompiler{ mdlMajor, mdlMinor, rttMajor, rttMinor }

#define Compilers_None { true, CompilerSPIRVDisabled, CompilerHLSLDisabled, CompilerGLSLDisabled, ForceDisplayShaders }
#define Compilers_GLSL { false, CompilerSPIRVDisabled, CompilerHLSLDisabled, CompilerGLSLEnableAll, ForceDisplayShaders }
#define Compilers_HLSL { false, CompilerSPIRVDisabled, CompilerHLSLEnableAll, CompilerGLSLDisabled, ForceDisplayShaders }
#define Compilers_SPIRV { false, CompilerSPIRVEnableAll, CompilerHLSLDisabled, CompilerGLSLDisabled, ForceDisplayShaders }

#define Compilers_NoGLSL { true, CompilerSPIRVEnableAll, CompilerHLSLEnableAll, CompilerGLSLDisabled, ForceDisplayShaders }
#define Compilers_NoHLSL { true, CompilerSPIRVEnableAll, CompilerHLSLDisabled, CompilerGLSLEnableAll, ForceDisplayShaders }
#define Compilers_NoSPIRV { true, CompilerSPIRVDisabled, CompilerHLSLEnableAll, CompilerGLSLEnableAll, ForceDisplayShaders }

#define Compilers_All { true, CompilerSPIRVEnableAll, CompilerHLSLEnableAll, CompilerGLSLEnableAll, ForceDisplayShaders }

#define Compilers_AllButSPIRV16 { true, CompilerSPIRVIgnoreVersion( 1, 6 ), CompilerHLSLEnableAll, CompilerGLSLEnableAll, ForceDisplayShaders }
#define Compilers_OnlyOneSPIRV( vkMajor, vkMinor, spvMajor, spvMinor, debugLevel ) { false, CompilerSPIRVEnableOne( vkMajor, vkMinor, spvMajor, spvMinor, debugLevel ), CompilerHLSLDisabled, CompilerGLSLDisabled, ForceDisplayShaders }
#define Compilers_OnlyOneHLSL( mdlMajor, mdlMinor, rttMajor, rttMinor ) { false, CompilerSPIRVDisabled, CompilerHLSLEnableOne( mdlMajor, mdlMinor, rttMajor, rttMinor ), CompilerGLSLDisabled, ForceDisplayShaders }
#define Compilers_OnlyOneGLSL( major, minor ) { false, CompilerSPIRVDisabled, CompilerHLSLDisabled, CompilerGLSLEnableOne( major, minor ), ForceDisplayShaders }

#ifndef CurrentCompilers
#	define CurrentCompilers Compilers_All
#endif

class SDWTest;

namespace test
{
	namespace sdw_test
	{
		struct GLSLContext;
		struct HLSLContext;
		struct SPIRVContext;
		struct TestCounts;

		using Clock = std::chrono::steady_clock;
		using TimePoint = Clock::time_point;
		using Duration = std::chrono::microseconds;

		struct TimerBlock
		{
			operator bool()const
			{
				return true;
			}

			SDWTest_API TimerBlock( std::string_view name
				, TestCounts & testCounts );
			SDWTest_API ~TimerBlock()noexcept;

		private:
			std::string m_name;
			TestCounts & m_testCounts;
			TimePoint m_start{ Clock::now() };
		};

		struct TestCounts
			: test::TestCounts
		{
			SDWTest_API TestCounts();
			SDWTest_API ~TestCounts()noexcept override;

			SDWTest_API TimerBlock beginTimer( std::string_view name );
			SDWTest_API void printTime( std::string const & text );
			SDWTest_API void printBlock( std::string const & text )override;
			SDWTest_API void printError( std::string const & text )override;

			SDWTest_API bool isSpirVInitialised( uint32_t infoIndex )const;
			SDWTest_API bool isSpvIgnored( uint32_t infoIndex, uint32_t ignoredVersion )const;
			SDWTest_API bool isSpvRequested( uint32_t infoIndex, uint32_t requestedVersion )const;
			SDWTest_API bool isVulkanRequested( uint32_t infoIndex, uint32_t requestedVersion )const;
			SDWTest_API uint32_t getVulkanVersion( uint32_t infoIndex )const;
			SDWTest_API uint32_t getSpirVVersion( uint32_t infoIndex )const;
			SDWTest_API uint32_t getSpirvInfosSize()const;

			SDWTest_API bool isHlslInitialised( uint32_t infoIndex )const;
			SDWTest_API bool isHlslModelRequested( uint32_t infoIndex, uint32_t requestedVersion )const;
			SDWTest_API bool isHlslRaytracingTierRequested( uint32_t infoIndex, uint32_t requestedVersion )const;
			SDWTest_API uint32_t getHlslVersion( uint32_t infoIndex )const;
			SDWTest_API uint32_t getHlslRaytracingTier( uint32_t infoIndex )const;
			SDWTest_API uint32_t getHlslInfosSize()const;

			SDWTest_API bool isGlslInitialised( uint32_t infoIndex )const;
			SDWTest_API bool isGlslRequested( uint32_t infoIndex, uint32_t requestedVersion )const;
			SDWTest_API uint32_t getGlslVersion( uint32_t infoIndex )const;
			SDWTest_API uint32_t getGlslInfosSize()const;

			GLSLContext const & glsl()const
			{
				return *m_glsl;
			}

			HLSLContext const & hlsl()const
			{
				return *m_hlsl;
			}

			SPIRVContext const & spirv()const
			{
				return *m_spirv;
			}

			std::string expectedError;
			// SPIR-V binaries (with their validation parameters) for which the device independent checks
			// (SPIRV-Tools, SPIRV-Cross, parsing) already passed, during this test.
			std::set< std::vector< uint32_t > > validatedSpirV;

		private:
			SDWTest_API void doInitialise()override;
			SDWTest_API void doCleanup()override;

			friend struct TimerBlock;
			void doEndTimer( std::string const & name, TimePoint startTime )noexcept;

		private:
			TimePoint m_start;
			std::map< std::string, std::pair< Duration, uint32_t > > m_durations;
			std::shared_ptr< GLSLContext > m_glsl;
			std::shared_ptr< HLSLContext > m_hlsl;
			std::shared_ptr< SPIRVContext > m_spirv;
		};

		class TestSuite
			: public test::TestSuite
		{
		public:
			SDWTest_API TestSuite( std::string const & name );
			SDWTest_API ~TestSuite()override;
			SDWTest_API void SetUp() override;
			SDWTest_API void TearDown() override;

		private:
			std::unique_ptr< std::streambuf > tcout;
		};

		SDWTest_API int testsMain( int argc, char ** argv, std::string_view testSuiteName );
	}

	struct SpirvCompiler
	{
		bool enable;
		uint32_t ignoredSpv{};
		uint32_t requestedSpv{};
		uint32_t requestedVulkan{};
		uint32_t requestedDebugLevel{ ~0u };

		constexpr SpirvCompiler( bool enableAll )
			: enable{ enableAll }
			, requestedDebugLevel{ 2u }
		{
		}

		constexpr SpirvCompiler( uint32_t vkMajor, uint32_t vkMinor
			, uint32_t spvMajor, uint32_t spvMinor
			, uint32_t debugLevel )
			: enable{ true }
			, requestedSpv{ MakeSPVVersion( spvMajor, spvMinor ) }
			, requestedVulkan{ MakeVkVersion( vkMajor, vkMinor ) }
			, requestedDebugLevel{ debugLevel }
		{
		}

		constexpr SpirvCompiler( uint32_t ignoredSpvMajor, uint32_t ignoredSpvMinor )
			: enable{ true }
			, ignoredSpv{ MakeSPVVersion( ignoredSpvMajor, ignoredSpvMinor ) }
			, requestedDebugLevel{ 2u }
		{
		}
	};

	struct HlslCompiler
	{
		bool enable;
		uint32_t requestedModel{};
		uint32_t requestedRaytracingTier{ ~0u };

		constexpr HlslCompiler( bool enableAll )
			: enable{ enableAll }
		{
		}

		constexpr HlslCompiler( uint32_t mdlMajor, uint32_t mdlMinor, uint32_t rttMajor, uint32_t rttMinor )
			: enable{ true }
			, requestedModel{ MakeHLSLVersion( mdlMajor, mdlMinor ) }
			, requestedRaytracingTier{ MakeHLSLVersion( rttMajor, rttMinor ) }
		{
		}
	};

	struct GlslCompiler
	{
		bool enable;
		uint32_t requestedVersion{};

		constexpr GlslCompiler( bool enableAll )
			: enable{ enableAll }
		{
		}

		constexpr GlslCompiler( uint32_t major, uint32_t minor )
			: enable{ true }
			, requestedVersion{ MakeGLSLVersion( major, minor ) }
		{
		}
	};

	struct Compilers
	{
		bool debug;
		SpirvCompiler spirV;
		HlslCompiler hlsl;
		GlslCompiler glsl;
		bool forceDisplay;
	};

	std::string printVkVersion( uint32_t vkVersion );
	std::string printEntryPoint( ast::EntryPointConfig const & entryPoint );
	void displayShader( std::string_view name
		, std::string const & shader
		, test::TestCounts & testCounts
		, bool force
		, bool lines );
	std::string printShader( std::string_view name
		, std::string const & shader
		, bool lines );

	SDWTest_API void writeShader( ast::Shader const & shader
		, ast::EntryPointConfigArray const & entryPoints
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void writeShader( ast::Shader const & shader
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void writeShader( sdw::ShaderWriter const & writer
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void writeShader( sdw::PipelineWriter const & writer
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateShaders( ast::Shader const & shader
		, ast::EntryPointConfigArray const & entryPoints
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateShaders( ast::ShaderArray const & shaders
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateShaders( ast::ShaderPtrArray const & shaders
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateShader( ast::Shader const & writer
		, ast::EntryPointConfig const & entryPoint
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateShader( ast::Shader const & writer
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );

	SDWTest_API void writeProgram( ast::Shader const & shader
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void writeProgram( sdw::ShaderWriter const & writer
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateProgram( ast::Shader const & shader
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );
	SDWTest_API void validateProgram( sdw::ShaderWriter const & writer
		, sdw_test::TestCounts & testCounts
		, Compilers const & compilers );

	SDWTest_API void expectError( std::string value
		, sdw_test::TestCounts & testCounts );
}

class SDWTest
	: public ::testing::Test
{
public:
	SDWTest_API static void SetUpTestSuite();
	SDWTest_API static void TearDownTestSuite();

	SDWTest_API ~SDWTest()override;
	SDWTest_API void SetUp() override;
	SDWTest_API void TearDown() override;

	SDWTest_API static std::shared_ptr< test::sdw_test::GLSLContext > glsl;
	SDWTest_API static std::shared_ptr< test::sdw_test::HLSLContext > hlsl;
	SDWTest_API static std::shared_ptr< test::sdw_test::SPIRVContext > spirv;
};

#define sdwTestBegin( name )\
	test::sdw_test::TestCounts testCounts;\
	testCounts.initialise( name );\
	{\
		astOn( name )

#define sdwTestEnd()\
	}\
	testCounts.cleanup();

#define sdwTestSuiteMain()\
	int main( int argc, char ** argv )\
	{\
		return test::sdw_test::testsMain( argc, argv, SDW_TestSuiteNameString );\
	}

#pragma GCC diagnostic pop
#pragma clang diagnostic pop
