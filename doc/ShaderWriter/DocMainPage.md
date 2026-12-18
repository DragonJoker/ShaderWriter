ShaderWriter {#mainpage}
============

ShaderWriter is a C++ library that lets you **write shaders directly in C++**,
with a strongly typed, GLSL-like syntax, and export them to **GLSL**, **HLSL**
and **SPIR-V** from a single source.

Instead of keeping shader sources as strings next to your code, you describe the
shader with C++ objects (`sdw::Vec4`, `sdw::Mat4`, `sdw::UniformBuffer`, ...).
The C++ compiler checks types and names, your IDE gives you completion, and the
shader can be built at runtime from your application's own state (feature flags,
material options, light counts, ...) without any preprocessor tricks.

[TOC]

Architecture {#sdw_architecture}
============

ShaderWriter is made of several libraries, each one building on the previous:

| Library | Namespace | Role |
|---------|-----------|------|
| **ShaderAST** | `ast` | The abstract syntax tree: types (`ast::type`), variables (`ast::var`), expressions (`ast::expr`), statements (`ast::stmt`) and the visitors used to transform them. It knows nothing about any target language. |
| **ShaderWriter** | `sdw` | The typed C++ front end. It provides the shader stage writers and the GLSL-like value types; every operation you write appends expressions and statements to a ShaderAST `ast::Shader`. |
| **CompilerGlsl** | `glsl` | Generates GLSL source from an `ast::Shader`. |
| **CompilerHlsl** | `hlsl` | Generates HLSL source from an `ast::Shader`. |
| **CompilerSpirV** | `spirv` | Generates a SPIR-V module (binary or textual), and can parse SPIR-V back to an `ast::Shader`. |

The typical flow is:

```
  C++ code  ──►  sdw::*Writer  ──►  ast::Shader  ──►  glsl::compileGlsl   ──►  GLSL source
                                                 ├─►  hlsl::compileHlsl   ──►  HLSL source
                                                 └─►  spirv::serialiseSpirv ─► SPIR-V words
```

You only need ShaderAST and ShaderWriter to write shaders, and only the
compilers for the languages you actually target.

Getting started {#sdw_getting_started}
===============

Building {#sdw_building}
--------

ShaderWriter is available on [vcpkg](https://github.com/microsoft/vcpkg),
[xmake-repo](https://github.com/xmake-io/xmake-repo) and ArchLinux's
[AUR](https://aur.archlinux.org/packages/shaderwriter-git/).

To build it from source with CMake:

```sh
cmake <shaderwriter_root> -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

By default all the libraries are built as shared libraries; use
`-DSDW_BUILD_STATIC=ON` to build them as static libraries.

Including {#sdw_including}
---------

```cpp
#include <ShaderWriter/Source.hpp>            // All of ShaderWriter

#include <CompilerGlsl/compileGlsl.hpp>       // Optional, for GLSL output
#include <CompilerHlsl/compileHlsl.hpp>       // Optional, for HLSL output
#include <CompilerSpirV/compileSpirV.hpp>     // Optional, for SPIR-V output
```

Writing a shader {#sdw_writing}
================

Shader writers {#sdw_writers}
--------------

All writers derive from sdw::ShaderWriter, which holds the declaration and
control-flow functions common to every stage. They come in two flavours.

### Program writers: pipeline writers and compute writer {#sdw_pipeline_writers}

**Pipeline writers are the idiomatic way to write shader programs with
ShaderWriter**, and sdw::ComputeWriter plays the same role for compute
programs, which have a single stage anyway.

A pipeline writer holds a whole program in a single shader:
every stage is a separate entry point, implemented with `implementEntryPointT`
(or `implementEntryPoint`), and all of them share the same resource
declarations, structures and helper functions. Inputs and outputs of each
stage are matched by construction, and you write the declarations once.

| Program | Writer | Entry points |
|---------|--------|--------------|
| Traditional graphics | sdw::TraditionalGraphicsWriter | Vertex, tessellation control (with its patch routine, `implementPatchRoutineT`), tessellation evaluation, geometry, fragment |
| Modern graphics (mesh shading) | sdw::ModernGraphicsWriterEXT (`VK_EXT_mesh_shader`), sdw::ModernGraphicsWriterNV (`VK_NV_mesh_shader`) | Task, mesh, fragment |
| Ray tracing | sdw::RayTraceWriter | Ray generation, intersection, any hit, closest hit, miss, callable |
| Compute | sdw::ComputeWriter | Compute (single stage, implemented with `implementMainT`) |

The graphics writers share sdw::GraphicsPipelineWriter, which implements the
fragment entry point (with its origin, center and invocation ordering) and the
fragment shader interlock (`beginInvocationInterlock`/`endInvocationInterlock`).
All pipeline writers derive from sdw::PipelineWriter, whose input and output
declarations (`declInput`, `declOutput`, ...) take the ast::EntryPoint they
belong to.

sdw::ModernGraphicsWriter is an alias for the EXT or NV flavour, selected by
defining `SDW_PreferredMeshShadingExtension` to `SDW_MeshShadingEXT` or
`SDW_MeshShadingNV` before including `ShaderWriter/ModernGraphicsWriter.hpp`
(sdw::ModernGraphicsStage gives the matching ast::ShaderStage).

The pipeline writers are not included by `ShaderWriter/Source.hpp`; include
the one you need:

```cpp
#include <ShaderWriter/TraditionalGraphicsWriter.hpp>
#include <ShaderWriter/ModernGraphicsWriterEXT.hpp>   // or ModernGraphicsWriterNV.hpp, or ModernGraphicsWriter.hpp
#include <ShaderWriter/RayTraceWriter.hpp>
```

A traditional graphics program, with a vertex and a fragment entry point
(PosColT and ColourT are IO structures, see [Stage inputs and outputs](#sdw_io)):

```cpp
sdw::TraditionalGraphicsWriter writer{ &allocator };

sdw::UniformBuffer matrices{ writer.declUniformBuffer( "Matrices", 0u, 0u ) };
auto mvp = matrices.declMember< sdw::Mat4 >( "mvp" );
matrices.end();

// Vertex entry point
writer.implementEntryPointT< PosColT, ColourT >( [&]( sdw::VertexInT< PosColT > const & in
    , sdw::VertexOutT< ColourT > out )
    {
        out.colour() = in.colour();
        out.vtx.position = mvp * in.position();
    } );

// Fragment entry point
writer.implementEntryPointT< ColourT, ColourT >( [&]( sdw::FragmentInT< ColourT > const & in
    , sdw::FragmentOutT< ColourT > out )
    {
        out.colour() = in.colour();
    } );
```

The other pipeline writers work the same way: for instance,
sdw::ModernGraphicsWriterEXT receives the task entry point (with its
sdw::TaskPayloadOutEXTT, from which `dispatchMesh` is called), the mesh entry
point (with its sdw::TaskPayloadInEXTT, sdw::MeshVertexListOutT and primitive
list output) and the fragment entry point; sdw::RayTraceWriter receives entry
points taking sdw::RayPayloadInT, hit attributes or callable data, and provides
`ignoreIntersection()` and `terminateRay()`.

A compute program, with its work group size:

```cpp
sdw::ComputeWriter writer{ &allocator };

auto data = writer.declArrayStorageBuffer< sdw::Vec4 >( "Data", 0u, 0u );

writer.implementMainT< sdw::VoidT >( 64u, [&]( sdw::ComputeIn in )
    {
        auto index = in.globalInvocationID.x();
        data[index] = data[index] * 2.0_f;
    } );
```

See [Compiling a pipeline](#sdw_compile_pipeline) to get the code of each
entry point of a pipeline, and
[Compiling a single-stage shader](#sdw_compile_stage) for a compute program.

### Single-stage writers {#sdw_stage_writers}

Alternatively, the stages of the graphics and ray tracing pipelines can be
written one shader per stage, through the writer matching the stage, and
implemented with `implementMainT` (or `implementMain`):

| Stage | Writer |
|-------|--------|
| Vertex | sdw::VertexWriter |
| Tessellation control | sdw::TessellationControlWriter |
| Tessellation evaluation | sdw::TessellationEvaluationWriter |
| Geometry | sdw::GeometryWriter |
| Fragment | sdw::FragmentWriter |
| Task / Mesh | sdw::TaskWriterEXT, sdw::MeshWriterEXT (and their NV counterparts) |
| Ray tracing | sdw::RayGenerationWriter, sdw::RayIntersectionWriter, sdw::RayAnyHitWriter, sdw::RayClosestHitWriter, sdw::RayMissWriter, sdw::CallableWriter |

### Allocator and result {#sdw_writer_common}

Writers can share an ast::ShaderAllocator, which makes repeated shader
generation cheap:

```cpp
ast::ShaderAllocator allocator;
sdw::TraditionalGraphicsWriter writer{ &allocator };
```

Once the shader is written, sdw::ShaderWriter::getShader() returns the
resulting `ast::Shader`, ready to be given to a compiler.

Types {#sdw_types}
-----

The `sdw` namespace mirrors the GLSL types:

- Scalars: sdw::Boolean, sdw::Int, sdw::UInt, sdw::Float, sdw::Double
  (and the 8, 16 and 64 bits variants).
- Vectors: sdw::Vec2, sdw::Vec3, sdw::Vec4, sdw::IVec4, sdw::UVec4, ...
- Matrices: sdw::Mat2, sdw::Mat3, sdw::Mat4, sdw::Mat4x3, ...
- Arrays: sdw::Array.
- Images, samplers and combined images: sdw::CombinedImageT, sdw::StorageImageT,
  sdw::SampledImageT, sdw::Sampler. Image configurations are given through
  macros such as `FImg2DRgba32` (float, 2D, RGBA32F).
- User structures: sdw::Struct / sdw::StructInstance, or the compile-time
  helpers sdw::StructInstanceHelperT and sdw::IOStructInstanceHelperT.

Literals are written with user-defined suffixes from the `sdw` namespace:
`1.0_f` (Float), `2_i` (Int), `3_u` (UInt), `1.0_d` (Double), and so on.
Swizzles are member functions: `v.xyz()`, `v.x()`, `colour.rgb()`, ...

Intrinsics (`dot`, `normalize`, `mix`, `clamp`, `texture` sampling, atomics,
subgroup operations, ray tracing functions...) are free functions in `sdw`
with the same names as in GLSL.

Declarations {#sdw_declarations}
------------

Shader resources are declared through the writer, before implementing the
entry point:

```cpp
// Uniform buffer, binding 0, descriptor set 0
sdw::UniformBuffer matrices{ writer.declUniformBuffer( "Matrices", 0u, 0u ) };
auto mtxProjection = matrices.declMember< sdw::Mat4 >( "projection" );
auto mtxView = matrices.declMember< sdw::Mat4 >( "view" );
matrices.end();

// Combined image sampler, binding 1, descriptor set 0
auto albedoMap = writer.declCombinedImg< FImg2DRgba32 >( "albedoMap", 1u, 0u );

// Shader constant and specialisation constant
auto gamma = writer.declConstant( "gamma", 2.2_f );
auto useFog = writer.declSpecConstant( "useFog", 0u, false );
```

Storage buffers (`writer.declStorageBuffer( ... )`, sdw::StorageBuffer, sdw::ArrayStorageBufferT), push constants
(sdw::PushConstantBuffer), storage images, acceleration structures and so on
are declared the same way.

Inside a function, local variables are declared with
sdw::ShaderWriter::declLocale():

```cpp
auto colour = writer.declLocale( "colour", albedoMap.sample( uv ) );
```

Functions {#sdw_functions}
---------

Functions are implemented with sdw::ShaderWriter::implementFunction(). The
parameters are declared as `sdw::InXxx`, `sdw::OutXxx` or `sdw::InOutXxx`
objects, and the body is a C++ lambda receiving the matching typed values:

```cpp
auto toSrgb = writer.implementFunction< sdw::Vec3 >( "toSrgb"
    , [&]( sdw::Vec3 const & linear )
    {
        writer.returnStmt( pow( linear, vec3( 1.0_f / gamma ) ) );
    }
    , sdw::InVec3{ writer, "linear" } );
```

The returned sdw::Function object is then called like a regular C++ function:
`toSrgb( colour.rgb() )`.

Control flow {#sdw_control_flow}
------------

Control-flow statements are written with macros, so that the C++ code keeps a
shape close to the shader it generates:

```cpp
sdwIF( writer, useFog )
{
    colour = applyFog( colour );
}
sdwELSEIF( colour.a() < 0.5_f )
{
    writer.demote();
}
sdwELSE
{
    colour.a() = 1.0_f;
}
sdwFI

sdwFOR( writer, sdw::UInt, i, 0_u, i < lightCount, ++i )
{
    lighting += computeLight( lights[i] );
}
sdwROF
```

The available macros are `sdwIF` / `sdwELSEIF` / `sdwELSE` / `sdwFI`,
`sdwFOR` / `sdwROF`, `sdwWHILE` / `sdwELIHW`, `sdwDOWHILE` / `sdwELIHWOD`,
and `sdwSWITCH` / `sdwCASE` / `sdwESAC` / `sdwDEFAULT` / `sdwTLUAFED` /
`sdwHCTIWS`.

Since these are regular C++ statements, plain C++ `if` and `for` remain
available to generate shader code conditionally: they are evaluated when the
shader is *written*, not when it is *executed* on the GPU.

Stage inputs and outputs {#sdw_io}
------------------------

Stage inputs and outputs are described by IO structures, defined once in C++
and reused across stages:

```cpp
template< sdw::var::Flag FlagT >
using PosColStructT = sdw::IOStructInstanceHelperT< FlagT
    , "PosCol"
    , sdw::IOStructFieldT< sdw::Vec4, "position", 0u >
    , sdw::IOStructFieldT< sdw::Vec4, "colour", 1u > >;

template< sdw::var::Flag FlagT >
struct PosColT
    : public PosColStructT< FlagT >
{
    using PosColStructT< FlagT >::PosColStructT;

    auto position()const { return this->template getMember< "position" >(); }
    auto colour()const { return this->template getMember< "colour" >(); }
};

template< sdw::var::Flag FlagT >
using ColourStructT = sdw::IOStructInstanceHelperT< FlagT
    , "Colour"
    , sdw::IOStructFieldT< sdw::Vec4, "colour", 0u > >;

template< sdw::var::Flag FlagT >
struct ColourT
    : public ColourStructT< FlagT >
{
    using ColourStructT< FlagT >::ColourStructT;

    auto colour()const { return this->template getMember< "colour" >(); }
};
```

An entry point is then implemented with `implementEntryPointT` (pipeline
writers) or `implementMainT` (single-stage writers), which receives the stage's
typed input and output (sdw::VertexInT and sdw::VertexOutT for a vertex entry
point, sdw::FragmentInT and sdw::FragmentOutT for a fragment one, ...). Each
stage also exposes its builtins: `out.vtx.position` for a vertex shader,
`in.fragCoord` for a fragment shader, `in.globalInvocationID` for a compute
shader, etc.

Compiling shaders {#sdw_compiling}
=================

Compiling a pipeline {#sdw_compile_pipeline}
--------------------

A pipeline shader holds several entry points: list them with
ast::listEntryPoints(), extract the statements of each one with
ast::selectEntryPoint(), and give them to the compilers along with the stage:

```cpp
#include <ShaderWriter/TraditionalGraphicsWriter.hpp>
#include <ShaderAST/Visitors/SelectEntryPoint.hpp>
#include <CompilerGlsl/compileGlsl.hpp>
#include <CompilerHlsl/compileHlsl.hpp>
#include <CompilerSpirV/compileSpirV.hpp>

void writeProgram( ast::ShaderAllocator & allocator )
{
    using namespace sdw;
    TraditionalGraphicsWriter writer{ &allocator };

    UniformBuffer matrices{ writer.declUniformBuffer( "Matrices", 0u, 0u ) };
    auto mvp = matrices.declMember< Mat4 >( "mvp" );
    matrices.end();

    writer.implementEntryPointT< PosColT, ColourT >( [&]( VertexInT< PosColT > const & in
        , VertexOutT< ColourT > out )
        {
            out.colour() = in.colour();
            out.vtx.position = mvp * in.position();
        } );

    writer.implementEntryPointT< ColourT, ColourT >( [&]( FragmentInT< ColourT > const & in
        , FragmentOutT< ColourT > out )
        {
            out.colour() = in.colour();
        } );

    ast::Shader const & shader = writer.getShader();
    auto block = allocator.getBlock();
    ast::SpecialisationInfo specialisation{};

    for ( auto const & entryPoint : ast::listEntryPoints( *shader.getStatements() ) )
    {
        ast::stmt::StmtCache stmtCache{ *block };
        ast::expr::ExprCache exprCache{ *block };
        auto statements = ast::selectEntryPoint( stmtCache
            , exprCache
            , entryPoint
            , *shader.getStatements() );

        // Pick your target(s).
        glsl::GlslConfig glslConfig{};
        glslConfig.wantedVersion = glsl::v4_6;
        std::string glslSource = glsl::compileGlsl( *block
            , shader
            , statements.get()
            , entryPoint.stage
            , specialisation
            , glslConfig );

        hlsl::HlslConfig hlslConfig{};
        hlslConfig.shaderModel = hlsl::v6_0;
        std::string hlslSource = hlsl::compileHlsl( *block
            , shader
            , statements.get()
            , entryPoint.stage
            , specialisation
            , hlslConfig );

        spirv::SpirVConfig spirvConfig{};
        spirvConfig.specVersion = spirv::v1_6;
        std::vector< uint32_t > spirvBinary = spirv::serialiseSpirv( *block
            , shader
            , statements.get()
            , entryPoint.stage
            , spirvConfig );
    }
}
```

Each entry point is renamed `main` in the selected statements, and
`entryPoint.stage` gives its ast::ShaderStage (eVertex, eFragment, ...).

Compiling a single-stage shader {#sdw_compile_stage}
-------------------------------

A single-stage shader (including a compute program) has only one entry point,
so the compilers can take the shader directly:

```cpp
VertexWriter writer{ &allocator };
// ... declarations, then writer.implementMainT< PosColT, ColourT >( ... );

auto block = allocator.getBlock();
glsl::GlslConfig glslConfig{};
std::string glslSource = glsl::compileGlsl( *block
    , writer.getShader()
    , ast::SpecialisationInfo{}
    , glslConfig );
// Same for hlsl::compileHlsl, spirv::serialiseSpirv and spirv::writeSpirv.
```

Compiler configuration {#sdw_compilers}
======================

Each compiler takes a configuration describing the target, and fills in what
the shader actually required:

- **GLSL** (glsl::GlslConfig): `wantedVersion`, `availableExtensions`,
  `vulkanGlsl`, `flipVertY`, `fixupClipDepth`, and flags describing the
  context's capabilities (`hasStd430Layout`, `hasShaderStorageBuffers`,
  `hasDescriptorSets`, ...). After compilation, `requiredVersion` and
  `requiredExtensions` tell what the generated source needs.
  A glsl::UnsupportedExtensionException is thrown if the shader needs more than
  the configuration allows.
- **HLSL** (hlsl::HlslConfig): `shaderModel`, `rayTracingTier`, `flipVertY`.
- **SPIR-V** (spirv::SpirVConfig): `specVersion`, `availableExtensions`,
  `debugLevel`. After compilation, `requiredVersion` and `requiredExtensions`
  are filled in.

Specialisation constants values can be given through ast::SpecialisationInfo:
when provided, they are folded into the generated code for the targets that
don't support specialisation constants natively.

Going further {#sdw_further}
=============

- The **ShaderAST** documentation describes the underlying tree, if you want to
  write your own front end, transformation pass or back end.
- The unit tests in the `test/ShaderWriter` folder of the repository cover
  every feature of the library and are a good source of examples.
- The source code is hosted on [GitHub](https://github.com/DragonJoker/ShaderWriter).
- Questions are welcome on the
  [DragonJoker's Lair](https://discord.gg/9A97r44tgP) Discord server.
