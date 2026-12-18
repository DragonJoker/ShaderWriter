ShaderAST {#mainpage}
=========

ShaderAST is the **language-agnostic abstract syntax tree** at the heart of
ShaderWriter. It describes a shader as types, variables, expressions and
statements, and provides the passes used to analyse and transform them before
code generation.

ShaderAST knows nothing about GLSL, HLSL or SPIR-V. It is produced by a front
end (usually ShaderWriter's `sdw` namespace, or the SPIR-V parser), and consumed
by the back ends (CompilerGlsl, CompilerHlsl, CompilerSpirV):

```
  ShaderWriter (sdw)  ─┐                      ┌─►  CompilerGlsl
                       ├─►  ast::Shader  ─────┼─►  CompilerHlsl
  spirv::parseSpirv   ─┘                      └─►  CompilerSpirV
```

Most users never use ShaderAST directly: ShaderWriter builds the tree for them.
This documentation is for those who want to **write a front end, a
transformation pass, a back end, or a tool that inspects shaders**.

[TOC]

Overview {#ast_overview}
========

| Namespace | Content |
|-----------|---------|
| `ast` | The shader (ast::Shader), its builder (ast::ShaderBuilder), memory management (ast::ShaderAllocator) and the transformation passes. |
| `ast::type` | Types (ast::type::Type and its derived classes) and the types cache (ast::type::TypesCache). |
| `ast::var` | Variables (ast::var::Variable) and their flags. |
| `ast::expr` | Expressions (ast::expr::Expr and its derived classes), the expressions cache (ast::expr::ExprCache) and the expression visitors. |
| `ast::stmt` | Statements (ast::stmt::Stmt and its derived classes), the statements cache (ast::stmt::StmtCache) and the statement visitors. |
| `ast::debug` | Helpers to dump statements, expressions and types as text. |

Core concepts {#ast_concepts}
=============

The shader {#ast_shader}
----------

An ast::Shader holds everything describing one shader:

- its stage (ast::Shader::getType(), an ast::ShaderStage value);
- its statements, in a root ast::stmt::Container (ast::Shader::getStatements());
- the caches owning its types, expressions and statements
  (ast::Shader::getTypesCache(), ast::Shader::getExprCache(),
  ast::Shader::getStmtCache());
- reflection data about its interface: inputs and outputs per entry point,
  uniform and storage buffers, push constants, samplers, images, constants and
  specialisation constants (ast::Shader::getUbos(), ast::Shader::getSsbos(),
  ast::Shader::getInputs(), ast::Shader::getSpecConstants(), ...).

A shader is built through an ast::ShaderBuilder, which manages the scopes
(global, function, block) and registers variables as statements are added.
ShaderWriter's writers own a builder, reachable through
`sdw::ShaderWriter::getBuilder()`.

Memory {#ast_memory}
------

Every node of the tree is allocated through an ast::ShaderAllocator.
An allocator hands out ast::ShaderAllocatorBlock objects: memory allocated
through a block is released when the block is destroyed. Compilers take a
block to hold the temporary nodes they create:

```cpp
ast::ShaderAllocator allocator;                 // Can be shared by many shaders.
ast::ShaderBuilder builder{ ast::ShaderStage::eCompute, &allocator };
// ...
auto block = allocator.getBlock();              // Scratch memory for a compilation.
```

Types {#ast_types}
-----

Types are ast::type::Type instances, identified by an ast::type::Kind
(eFloat, eVec4F, eMat4x4F, eStruct, eCombinedImage, ...). They are **unique per
shader**: always obtain them from the shader's ast::type::TypesCache, and
compare them by pointer.

```cpp
auto & types = builder.getTypesCache();
ast::type::TypePtr f32 = types.getFloat();
ast::type::TypePtr v4f = types.getVec4F();
ast::type::TypePtr arr = types.getArray( v4f, 16u );
```

Composite types are built from the cache as well: structures
(ast::type::BaseStruct for plain structures and buffers, ast::type::IOStruct
for stage interfaces, both laid out according to an ast::type::MemoryLayout),
arrays (ast::type::Array), images and samplers (ast::type::Image,
ast::type::CombinedImage, ast::type::Sampler, configured through
ast::type::ImageConfiguration), buffers, function types, ray tracing types...

Variables {#ast_variables}
---------

An ast::var::Variable is a named, typed entity with an identifier and a set of
flags (ast::var::Flag) telling what it is: local, parameter, input, output,
uniform, constant, builtin, shader record, etc. Variables are shared
(ast::var::VariablePtr) between their declaration statement and every
expression referencing them.

The builder creates them through its `register*` functions:
ast::ShaderBuilder::registerLocale(), ast::ShaderBuilder::registerParam(),
ast::ShaderBuilder::registerInput(), ast::ShaderBuilder::registerUniformBuffer(),
ast::ShaderBuilder::registerBuiltin(), ...

Expressions {#ast_expressions}
-----------

ast::expr::Expr is the base class of all expressions. Each expression has a
kind (ast::expr::Kind) and a type, and owns its operands. The families are:

- **Leaves**: ast::expr::Identifier (a variable), ast::expr::Literal.
- **Operators**: unary, binary and assignment operators (ast::expr::Add,
  ast::expr::Times, ast::expr::Assign, ast::expr::AddAssign, ast::expr::LogAnd,
  ast::expr::Question, ...), deriving from ast::expr::Unary,
  ast::expr::Binary or ast::expr::Assign.
- **Accesses**: ast::expr::ArrayAccess, ast::expr::MbrSelect, ast::expr::Swizzle.
- **Constructions**: ast::expr::CompositeConstruct, ast::expr::AggrInit,
  ast::expr::Cast, ast::expr::Init.
- **Calls**: user functions (ast::expr::FnCall), intrinsics
  (ast::expr::IntrinsicCall, see ast::expr::Intrinsic), image accesses
  (ast::expr::CombinedImageAccessCall, ast::expr::StorageImageAccessCall).

Expressions are created by the ast::expr::ExprCache, and held by
ast::expr::ExprPtr (a `std::unique_ptr` with a cache-aware deleter).

Statements {#ast_statements}
----------

ast::stmt::Stmt is the base class of all statements, identified by an
ast::stmt::Kind. The families are:

- **Containers**: ast::stmt::Container, ast::stmt::Compound, and the control
  flow built on them (ast::stmt::If, ast::stmt::ElseIf, ast::stmt::Else,
  ast::stmt::For, ast::stmt::While, ast::stmt::DoWhile, ast::stmt::Switch,
  ast::stmt::FunctionDecl).
- **Declarations**: variables (ast::stmt::VariableDecl,
  ast::stmt::InOutVariableDecl), structures (ast::stmt::StructureDecl),
  resources (ast::stmt::ConstantBufferDecl, ast::stmt::ShaderBufferDecl,
  ast::stmt::PushConstantsBufferDecl, ast::stmt::CombinedImageDecl,
  ast::stmt::ImageDecl, ast::stmt::SamplerDecl, ...), constants
  (ast::stmt::SpecialisationConstantDecl).
- **Simple statements**: ast::stmt::Simple (an expression statement),
  ast::stmt::Return, ast::stmt::Break, ast::stmt::Continue, ast::stmt::Demote,
  ast::stmt::TerminateInvocation, ...
- **Stage layouts**: ast::stmt::InputComputeLayout,
  ast::stmt::FragmentLayout, ast::stmt::OutputGeometryLayout, ...

Statements are created by the ast::stmt::StmtCache.

Building a tree by hand {#ast_building}
=======================

This is what ShaderWriter does for you. The snippet below declares a local
variable `value` and adds the statement `value = 1.0 + 2.0;`:

```cpp
#include <ShaderAST/ShaderBuilder.hpp>
#include <ShaderAST/Expr/ExprCache.hpp>
#include <ShaderAST/Stmt/StmtCache.hpp>

ast::ShaderAllocator allocator;
ast::ShaderBuilder builder{ ast::ShaderStage::eCompute, &allocator };
auto & types = builder.getTypesCache();
auto & exprs = builder.getExprCache();
auto & stmts = builder.getStmtCache();

auto value = builder.registerLocale( "value", types.getFloat() );
builder.addStmt( stmts.makeVariableDecl( value ) );
builder.addStmt( stmts.makeSimple(
    exprs.makeAssign( types.getFloat()
        , exprs.makeIdentifier( types, value )
        , exprs.makeAdd( types.getFloat()
            , exprs.makeLiteral( types, 1.0f )
            , exprs.makeLiteral( types, 2.0f ) ) ) ) );

ast::Shader & shader = builder.getShader();
```

Control-flow blocks are opened and closed through the builder
(ast::ShaderBuilder::beginIf(), ast::ShaderBuilder::beginFor(),
ast::ShaderBuilder::beginSwitch(), ...), which pushes the new scope so that the
statements added next go into it.

Visiting the tree {#ast_visiting}
=================

Expressions and statements implement the visitor pattern
(ast::expr::Expr::accept(), ast::stmt::Stmt::accept()):

- ast::expr::Visitor and ast::stmt::Visitor declare one pure virtual function
  per node kind;
- ast::expr::SimpleVisitor and ast::stmt::SimpleVisitor provide default
  implementations that walk through the whole tree, so you only override what
  you are interested in.

For example, to list the functions of a shader:

```cpp
#include <ShaderAST/Stmt/StmtVisitor.hpp>
#include <ShaderAST/Stmt/StmtFunctionDecl.hpp>

class FunctionLister
    : public ast::stmt::SimpleVisitor
{
public:
    std::vector< std::string > names;

    void visitFunctionDeclStmt( ast::stmt::FunctionDecl const * stmt )override
    {
        names.push_back( stmt->getName() );
        ast::stmt::SimpleVisitor::visitFunctionDeclStmt( stmt );  // Keep walking.
    }
};

FunctionLister lister;
shader.getStatements()->accept( &lister );
```

To transform a tree rather than read it, derive from ast::StmtCloner or
ast::ExprCloner: they rebuild a copy of the tree through the caches, and you
override the nodes you want to rewrite.

Transformation passes {#ast_passes}
=====================

ShaderAST provides the passes the compilers rely on. Each one takes statements
and returns new statements built in the given caches:

| Pass | Role |
|------|------|
| ast::selectEntryPoint() | Keeps only what an entry point uses (its function, renamed `main`, and the functions, variables and declarations it depends on). ast::listEntryPoints() lists the available entry points. |
| ast::transformSSA() | Moves the tree towards static single assignment form, storing intermediate results in temporary variables. |
| ast::simplify() | Simplifies statements and expressions, e.g. turns compound assignments into assignments of binary operations. |
| ast::resolveConstants() | Evaluates constant expressions, replaces constants by their values, and removes `if` branches whose condition is a literal. |
| ast::specialiseStatements() | Replaces specialisation constants by the values given in an ast::SpecialisationInfo. |
| ast::preprocessShader() | Runs transformSSA, simplify and resolveConstants in sequence; returns an ast::PreprocessResult holding the new statements and their caches. |

A back end typically starts with:

```cpp
auto block = allocator.getBlock();
auto preprocessed = ast::preprocessShader( *block
    , shader
    , *shader.getStatements() );
// Then specialise, adapt to the target language, and generate the code
// from preprocessed.statements.
```

Debugging {#ast_debugging}
=========

The `ast::debug` namespace dumps the tree in a readable form:

```cpp
#include <ShaderAST/Visitors/DebugDisplayStatements.hpp>

std::cout << ast::debug::displayStatements( *shader.getStatements() );
std::cout << ast::debug::getTypeName( types.getVec4F() );
```

ast::debug::displayExpression() does the same for a single expression.

Going further {#ast_further}
=============

- The **ShaderWriter** documentation describes the typed C++ front end built on
  top of ShaderAST.
- The compilers (`source/CompilerGlsl`, `source/CompilerHlsl`,
  `source/CompilerSpirV` in the repository) are complete examples of back ends
  using the passes above.
- The unit tests in `test/ShaderAST` cover the creation and visiting of every
  node kind.
- The source code is hosted on [GitHub](https://github.com/DragonJoker/ShaderWriter).
- Questions are welcome on the
  [DragonJoker's Lair](https://discord.gg/9A97r44tgP) Discord server.
