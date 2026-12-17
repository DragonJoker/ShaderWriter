/*
See LICENSE file in root folder
*/
#ifndef ___AST_Shader_H___
#define ___AST_Shader_H___
#pragma once

#include "BoInfo.hpp"
#include "ast_shader.h"

#include "ShaderAST/ShaderStlTypes.hpp"
#include "ShaderAST/Expr/ExprCache.hpp"
#include "ShaderAST/Stmt/StmtCache.hpp"
#include "ShaderAST/Stmt/StmtContainer.hpp"

#include <vector>
#include <map>
#include <set>

namespace ast
{
	/**
	*\brief
	*	The descriptor types.
	*/
	enum class DescriptorType
	{
		eUniformBuffer,	//!< Uniform buffer.
		eStorageBuffer,	//!< Storage buffer.
		eSampler,	//!< Sampler.
		eTexture,	//!< Texture (sampled or combined image).
		eStorageImage,	//!< Storage image.
		eUniformTexelBuffer,	//!< Uniform texel buffer.
		eStorageTexelBuffer,	//!< Storage texel buffer.
		eShaderRecordBuffer,	//!< Shader record buffer.
		eAccelerationStructure,	//!< Acceleration structure.
		eCount,	//!< Descriptor types count.
	};

	/**
	*\brief
	*	The resources and interface variables registered in a Shader, by name.
	*/
	struct ShaderData
	{
		using SsboMap = std::map< std::string, SsboInfo, std::less<> >;//!< Shader storage buffers, by name.
		using UboMap = std::map< std::string, UboInfo, std::less<> >;//!< Uniform buffers, by name.
		using PcbMap = std::map< std::string, PcbInfo, std::less<> >;//!< Push constant buffers, by name.
		using ShaderRecordMap = std::map< std::string, ShaderRecordInfo, std::less<> >;//!< Shader record buffers, by name.
		using ConstantsMap = std::map< std::string, type::TypePtr, std::less<> >;//!< Constants, with their type, by name.
		using SpecConstantsMap = std::map< std::string, SpecConstantInfo, std::less<> >;//!< Specialisation constants, by name.
		using SamplerMap = std::map< std::string, SamplerInfo, std::less<> >;//!< Samplers, by name.
		using TextureMap = std::map< std::string, TextureInfo, std::less<> >;//!< Textures (sampled/combined images), by name.
		using ImageMap = std::map< std::string, ImageInfo, std::less<> >;//!< Storage images, by name.
		using InputMap = std::map< std::string, InputInfo, std::less<> >;//!< Input variables, by name.
		using OutputMap = std::map< std::string, OutputInfo, std::less<> >;//!< Output variables, by name.
		using InOutMap = std::map< std::string, InOutInfo, std::less<> >;//!< Input/output variables, by name.
		using AllInputsMap = std::map< EntryPoint, ShaderData::InputMap, std::less<> >;//!< Input variables, by entry point.
		using AllOutputsMap = std::map< EntryPoint, ShaderData::OutputMap, std::less<> >;//!< Output variables, by entry point.

		SsboMap ssbos;	//!< Storage buffers.
		UboMap ubos;	//!< Uniform buffers.
		PcbMap pcbs;	//!< Push constants buffers.
		ShaderRecordMap shaderRecords;	//!< Shader record buffers.
		ConstantsMap constants;	//!< Constants.
		SpecConstantsMap specConstants;	//!< Specialisation constants.
		SamplerMap samplers;	//!< Samplers.
		TextureMap sampled;	//!< Sampled images.
		TextureMap textures;	//!< Combined images.
		TextureMap uniformTexels;	//!< Uniform texel buffers.
		ImageMap images;	//!< Storage images.
		ImageMap storageTexels;	//!< Storage texel buffers.
		AllInputsMap inputs;	//!< Inputs, per entry point.
		AllOutputsMap outputs;	//!< Outputs, per entry point.
		InOutMap inOuts;	//!< Input/output (at most one).
		AccStructInfo accelerationStruct;	//!< Acceleration structure.
		uint32_t tessellationControlPoints{};	//!< Tessellation control points count.
		mutable uint32_t nextVarId{};	//!< Last generated variable ID.
	};

	/**
	*\brief
	*	A shader: its stage, its root statements container, the caches used to create its AST,
	*	and its registered resources.
	*/
	class Shader
	{
		friend class ShaderBuilder;

	private:
		Shader( Shader const & ) = delete;
		Shader & operator=( Shader const & ) = delete;
		Shader & operator=( Shader && rhs )noexcept = delete;

	public:
		/**
		*\brief
		*	Move constructor.
		*\param[in,out] rhs
		*	The moved shader, reset with a new own allocator and empty data.
		*/
		SDAST_API Shader( Shader && rhs )noexcept;
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The shader stage.
		*\param[in] allocator
		*	The allocator to use, if \p nullptr the shader creates its own.
		*/
		SDAST_API explicit Shader( ast::ShaderStage type
			, ShaderAllocator * allocator = nullptr );
		/**
		*\name
		*	Variables registration.
		*/
		/**@{*/
		/**
		*\brief
		*	Tells if a global variable is registered, looking up by full name or name.
		*\param[in] name
		*	The variable name.
		*\return
		*	\p true if found.
		*/
		SDAST_API bool hasGlobalVariable( std::string_view const & name )const;
		/**
		*\brief
		*	Retrieves a global variable, looking up by full name or name.
		*	Throws an ast::Exception if not found.
		*\param[in] name
		*	The variable name.
		*\return
		*	The variable.
		*/
		SDAST_API var::VariablePtr getGlobalVariable( std::string_view const & name )const;
		/**
		*\brief
		*	Registers a global variable.
		*\param[in] var
		*	The variable.
		*/
		SDAST_API void registerGlobalVariable( var::VariablePtr var );
		/**@}*/
		/**
		*\name
		*	Data helpers.
		*/
		/**@{*/
		/**
		*\brief
		*	Generates a new variable ID.
		*\return
		*	The incremented variable ID.
		*/
		SDAST_API uint32_t getNextVarId();
		/**
		*\brief
		*	Sets the tessellation control points count.
		*\param[in] v
		*	The count.
		*/
		SDAST_API void setTessellationControlPoints( uint32_t v );
		/**
		*\brief
		*	Registers a constant (ignored if the name is already registered).
		*\param[in] name
		*	The constant name.
		*\param[in] type
		*	The constant type.
		*/
		SDAST_API void registerConstant( std::string name, type::TypePtr type );
		/**
		*\brief
		*	Registers a specialisation constant (ignored if the name is already registered).
		*\param[in] name
		*	The constant name.
		*\param[in] type
		*	The constant type.
		*\param[in] location
		*	The constant ID.
		*/
		SDAST_API void registerSpecConstant( std::string name, type::TypePtr type, uint32_t location );
		/**
		*\brief
		*	Registers a sampler (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerSampler( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers a uniform texel buffer (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerUniformTexelBuffer( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers a storage texel buffer (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerStorageTexelBuffer( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers a sampled image (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerSampledImage( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers a combined image (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerCombinedImage( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers a storage image (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The descriptor name.
		*\param[in] type
		*	The descriptor type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void registerStorageImage( std::string name, type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Sets the acceleration structure, and checks its binding.
		*\param[in] type
		*	The acceleration structure type.
		*\param[in] binding
		*	The binding index.
		*\param[in] set
		*	The descriptor set index.
		*/
		SDAST_API void setAccelerationStruct( type::TypePtr type, uint32_t binding, uint32_t set );
		/**
		*\brief
		*	Registers an input for an entry point (ignored if the location or the name is already used).
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The input name.
		*\param[in] location
		*	The input location.
		*\param[in] type
		*	The input type.
		*/
		SDAST_API void registerInput( EntryPoint entryPoint
			, std::string name
			, uint32_t location
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an output for an entry point (ignored if the location or the name is already used).
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The output name.
		*\param[in] location
		*	The output location.
		*\param[in] type
		*	The output type.
		*/
		SDAST_API void registerOutput( EntryPoint entryPoint
			, std::string name
			, uint32_t location
			, type::TypePtr type );
		/**
		*\brief
		*	Registers the input/output (ignored if one is already registered).
		*\param[in] name
		*	The input/output name.
		*\param[in] type
		*	The input/output type.
		*/
		SDAST_API void registerInOut( std::string name, type::TypePtr type );
		/**
		*\brief
		*	Registers a storage buffer (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerSsbo( std::string name, SsboInfo const & info );
		/**
		*\brief
		*	Registers a uniform buffer (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerUbo( std::string name, UboInfo const & info );
		/**
		*\brief
		*	Registers a push constants buffer (ignored if the name is already registered).
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerPcb( std::string name, PcbInfo const & info );
		/**
		*\brief
		*	Registers a shader record buffer (ignored if the name is already registered), and checks its binding.
		*\param[in] name
		*	The buffer name.
		*\param[in] info
		*	The buffer information.
		*/
		SDAST_API void registerShaderRecord( std::string name, ShaderRecordInfo const & info );
		/**@}*/

		/**
		*\brief
		*	Retrieves a registered storage buffer's information.
		*\param[in] name
		*	The buffer name (must be registered).
		*\return
		*	The buffer information.
		*/
		SsboInfo const & getSsboInfo( std::string const & name )const
		{
			return m_data.ssbos.at( name );
		}

		/**
		*\brief
		*	Retrieves a registered uniform buffer's information.
		*\param[in] name
		*	The buffer name (must be registered).
		*\return
		*	The buffer information.
		*/
		UboInfo const & getUboInfo( std::string const & name )const
		{
			return m_data.ubos.at( name );
		}

		/**
		*\brief
		*	Retrieves a registered push constants buffer's information.
		*\param[in] name
		*	The buffer name (must be registered).
		*\return
		*	The buffer information.
		*/
		PcbInfo const & getPcbInfo( std::string const & name )const
		{
			return m_data.pcbs.at( name );
		}

		/**
		*\brief
		*	Retrieves a registered shader record buffer's information.
		*\param[in] name
		*	The buffer name (must be registered).
		*\return
		*	The buffer information.
		*/
		ShaderRecordInfo const & getShaderRecordInfo( std::string const & name )const
		{
			return m_data.shaderRecords.at( name );
		}

		/**
		*\brief
		*	Retrieves the acceleration structure's information.
		*\return
		*	The acceleration structure information (invalid if none was set).
		*/
		AccStructInfo const & getAccelerationStructureInfo()const
		{
			return m_data.accelerationStruct;
		}

		/**
		*\brief
		*	Retrieves the tessellation control points count.
		*\return
		*	The count.
		*/
		uint32_t getTessellationControlPoints()const
		{
			return m_data.tessellationControlPoints;
		}

		/**
		*\brief
		*	Retrieves the type of a registered input.
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The input name (must be registered if the entry point has inputs).
		*\return
		*	The input type, \p nullptr if the entry point has no registered input.
		*/
		type::TypePtr getInput( EntryPoint entryPoint
			, std::string const & name )const
		{
			auto sit = m_data.inputs.find( entryPoint );

			if ( sit == m_data.inputs.end() )
			{
				return nullptr;
			}

			return sit->second.at( name ).type;
		}

		/**
		*\brief
		*	Retrieves the type of a registered output.
		*\param[in] entryPoint
		*	The entry point.
		*\param[in] name
		*	The output name (must be registered if the entry point has outputs).
		*\return
		*	The output type, \p nullptr if the entry point has no registered output.
		*/
		type::TypePtr getOutput( EntryPoint entryPoint
			, std::string const & name )const
		{
			auto sit = m_data.outputs.find( entryPoint );

			if ( sit == m_data.outputs.end() )
			{
				return nullptr;
			}

			return sit->second.at( name ).type;
		}

		/**
		*\brief
		*	Retrieves the registered constants.
		*\return
		*	The constants, by name.
		*/
		ShaderData::ConstantsMap const & getConstants()const
		{
			return m_data.constants;
		}

		/**
		*\brief
		*	Retrieves the registered specialisation constants.
		*\return
		*	The specialisation constants, by name.
		*/
		ShaderData::SpecConstantsMap const & getSpecConstants()const
		{
			return m_data.specConstants;
		}

		/**
		*\brief
		*	Retrieves the registered uniform buffers.
		*\return
		*	The uniform buffers, by name.
		*/
		ShaderData::UboMap const & getUbos()const
		{
			return m_data.ubos;
		}

		/**
		*\brief
		*	Retrieves the registered storage buffers.
		*\return
		*	The storage buffers, by name.
		*/
		ShaderData::SsboMap const & getSsbos()const
		{
			return m_data.ssbos;
		}

		/**
		*\brief
		*	Retrieves the registered push constants buffers.
		*\return
		*	The push constants buffers, by name.
		*/
		ShaderData::PcbMap const & getPcbs()const
		{
			return m_data.pcbs;
		}

		/**
		*\brief
		*	Retrieves the registered shader record buffers.
		*\return
		*	The shader record buffers, by name.
		*/
		ShaderData::ShaderRecordMap const & getShaderRecords()const
		{
			return m_data.shaderRecords;
		}

		/**
		*\brief
		*	Retrieves the registered samplers.
		*\return
		*	The samplers, by name.
		*/
		ShaderData::SamplerMap const & getSamplers()const
		{
			return m_data.samplers;
		}

		/**
		*\brief
		*	Retrieves the registered sampled images.
		*\return
		*	The sampled images, by name.
		*/
		ShaderData::TextureMap const & getSampledImages()const
		{
			return m_data.sampled;
		}

		/**
		*\brief
		*	Retrieves the registered combined images.
		*\return
		*	The combined images, by name.
		*/
		ShaderData::TextureMap const & getCombinedImages()const
		{
			return m_data.textures;
		}

		/**
		*\brief
		*	Retrieves the registered storage images.
		*\return
		*	The storage images, by name.
		*/
		ShaderData::ImageMap const & getStorageImages()const
		{
			return m_data.images;
		}

		/**
		*\brief
		*	Retrieves the registered uniform texel buffers.
		*\return
		*	The uniform texel buffers, by name.
		*/
		ShaderData::TextureMap const & getUniformTexelBuffers()const
		{
			return m_data.uniformTexels;
		}

		/**
		*\brief
		*	Retrieves the registered storage texel buffers.
		*\return
		*	The storage texel buffers, by name.
		*/
		ShaderData::ImageMap const & getStorageTexelBuffers()const
		{
			return m_data.storageTexels;
		}

		/**
		*\brief
		*	Retrieves the registered inputs, for all entry points.
		*\return
		*	The inputs, by entry point.
		*/
		ShaderData::AllInputsMap const & getAllInputs()const
		{
			return m_data.inputs;
		}

		/**
		*\brief
		*	Retrieves the registered outputs, for all entry points.
		*\return
		*	The outputs, by entry point.
		*/
		ShaderData::AllOutputsMap const & getAllOutputs()const
		{
			return m_data.outputs;
		}

		/**
		*\brief
		*	Retrieves the registered inputs for an entry point.
		*\param[in] entryPoint
		*	The entry point.
		*\return
		*	The inputs, by name (empty if none).
		*/
		ShaderData::InputMap const & getInputs( EntryPoint entryPoint )const
		{
			auto sit = m_data.inputs.find( entryPoint );

			if ( sit == m_data.inputs.end() )
			{
				static std::map< std::string, InputInfo, std::less<> > const dummy;
				return dummy;
			}

			return sit->second;
		}

		/**
		*\brief
		*	Retrieves the registered outputs for an entry point.
		*\param[in] entryPoint
		*	The entry point.
		*\return
		*	The outputs, by name (empty if none).
		*/
		ShaderData::OutputMap const & getOutputs( EntryPoint entryPoint )const
		{
			auto sit = m_data.outputs.find( entryPoint );

			if ( sit == m_data.outputs.end() )
			{
				static std::map< std::string, OutputInfo, std::less<> > const dummy;
				return dummy;
			}

			return sit->second;
		}

		/**
		*\brief
		*	Retrieves the registered input/output (only the first one registered is kept).
		*\return
		*	The input/output, by name.
		*/
		ShaderData::InOutMap const & getInOuts()const
		{
			return m_data.inOuts;
		}

		/**
		*\brief
		*	Retrieves the shader's root statements container.
		*\return
		*	The container.
		*/
		stmt::Container * getStatements()const
		{
			return m_container.get();
		}

		/**
		*\brief
		*	Retrieves the shader stage.
		*\return
		*	The stage.
		*/
		ast::ShaderStage getType()const
		{
			return m_type;
		}

		/**
		*\brief
		*	Retrieves the types cache.
		*\return
		*	The cache.
		*/
		ast::type::TypesCache & getTypesCache()const
		{
			return *m_typesCache;
		}

		/**
		*\brief
		*	Retrieves the expressions cache.
		*\return
		*	The cache.
		*/
		ast::expr::ExprCache & getExprCache()const
		{
			return *m_exprCache;
		}

		/**
		*\brief
		*	Retrieves the statements cache.
		*\return
		*	The cache.
		*/
		ast::stmt::StmtCache & getStmtCache()const
		{
			return *m_stmtCache;
		}

		/**
		*\brief
		*	Retrieves the shader's allocation block.
		*\return
		*	The allocation block.
		*/
		ShaderAllocatorBlock & getAllocator()const
		{
			return *m_allocator;
		}

		/**
		*\brief
		*	Retrieves the last generated variable ID.
		*\return
		*	The ID.
		*/
		uint32_t getVarId()const noexcept
		{
			return m_data.nextVarId;
		}

		/**
		*\brief
		*	Retrieves the C API opaque handle for this shader.
		*\return
		*	The handle (this shader's address).
		*/
		SDAST_API AstShader getOpaqueHandle()const;
		/**
		*\brief
		*	Retrieves a shader from its C API opaque handle.
		*\param[in] shader
		*	The handle (must not be null).
		*\return
		*	The shader.
		*/
		SDAST_API static Shader const & fromOpaqueHandle( AstShader shader );

	private:
		void checkBindings( uint32_t binding, uint32_t set );

	private:
		ast::ShaderStage m_type;
		std::unique_ptr< ShaderAllocator > m_ownAllocator;
		ShaderAllocatorBlockPtr m_allocator;
		std::unique_ptr< ast::type::TypesCache > m_typesCache;
		std::unique_ptr< ast::stmt::StmtCache > m_stmtCache;
		std::unique_ptr< ast::expr::ExprCache > m_exprCache;
		stmt::ContainerPtr m_container;
		std::set< var::VariablePtr > m_globalVariables;
		std::unordered_map< uint32_t, std::unordered_set< uint32_t > > m_bindingsPerSet;
		ShaderData m_data;
	};
}

#endif
