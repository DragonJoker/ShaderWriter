/*
See LICENSE file in root folder
*/
#ifndef ___SDW_PipelineWriter_H___
#define ___SDW_PipelineWriter_H___

#include "ShaderWriter/Writer.hpp"

namespace sdw
{
	/**
	*\brief
	*	Base class for shader writers handling multiple entry points (whole pipelines).
	*/
	class PipelineWriter
		: public ShaderWriter
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The shader stage.
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API explicit PipelineWriter( ast::ShaderStage type
			, ShaderAllocator * allocator = nullptr );
		/**
		*\brief
		*	Constructor.
		*\param[in] builder
		*	The shader builder to use (must be a traditional graphics, modern graphics or ray trace builder).
		*/
		SDW_API explicit PipelineWriter( ShaderBuilder & builder );
		/**
		*\brief
		*	Destructor.
		*/
		SDW_API ~PipelineWriter()noexcept;

	public:
		/**
		*\brief
		*	Enables maximal reconvergence for the given entry point.
		*\param[in] type
		*	The entry point.
		*/
		void enableMaximalReconvergence( ast::EntryPoint type )noexcept
		{
			addFlag( type, ast::stmt::FunctionFlag::eMaximalReconvergence );
		}

#pragma region Input declaration
		/**
		*\name
		*	Input declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a shader input variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells if the input is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declInput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader input variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the input is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declInput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint64_t attributes
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader input array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] enabled
		*	Tells if the input is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declInputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader input array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the input is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declInputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, uint64_t attributes
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader input variable, or a static constant when disabled.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells if the input is enabled.
		*\param[in] defaultValue
		*	The value used to initialise a static constant replacing the input, when it is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declInput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, bool enabled
			, T const & defaultValue );
		/**
		*\brief
		*	Declares a shader input variable, or a static constant when disabled.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the input is enabled.
		*\param[in] defaultValue
		*	The value used to initialise a static constant replacing the input, when it is disabled.
		*\return
		*	The variable.
		*/
		template< typename T >
		T declInput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint64_t attributes
			, bool enabled
			, T const & defaultValue );
		/**
		*\brief
		*	Declares a shader input array variable, or a static constant array when disabled.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the input is enabled.
		*\param[in] defaultValue
		*	The values used to initialise a static constant array replacing the input, when it is disabled.
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declInputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, uint64_t attributes
			, bool enabled
			, std::vector< T > const & defaultValue );
		/**
		*\brief
		*	Declares a shader input array variable, or a static constant array when disabled.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] enabled
		*	Tells if the input is enabled.
		*\param[in] defaultValue
		*	The values used to initialise a static constant array replacing the input, when it is disabled.
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declInputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, bool enabled
			, std::vector< T > const & defaultValue );
		/**@}*/
#pragma endregion
#pragma region Output declaration
		/**
		*\name
		*	Output declaration.
		*/
		/**@{*/
		/**
		*\brief
		*	Declares a shader output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declOutput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declOutput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint64_t attributes
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declOutputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader output array variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] dimension
		*	The array dimension.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The array variable.
		*/
		template< typename T >
		Array< T > declOutputArray( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint32_t dimension
			, uint64_t attributes
			, bool enabled = true );
		/**@}*/
#pragma endregion

	protected:
		/**
		*\brief
		*	Registers an input variable in the shader builder.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] type
		*	The variable type.
		*\return
		*	The registered variable (the existing one, if a variable with this name already exists).
		*/
		SDW_API var::VariablePtr registerInput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an output variable in the shader builder.
		*\param[in] name
		*	The variable name.
		*\param[in] entryPoint
		*	The entry point the variable belongs to.
		*\param[in] location
		*	The variable location.
		*\param[in] attributes
		*	Additional ast::var::Flag bits for the variable.
		*\param[in] type
		*	The variable type.
		*\return
		*	The registered variable (the existing one, if a variable with this name already exists).
		*/
		SDW_API var::VariablePtr registerOutput( std::string name
			, EntryPoint entryPoint
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );

		/**
		*\brief
		*	Retrieves the function flags of an entry point.
		*\param[in] v
		*	The entry point.
		*\return
		*	The function flags for the given entry point.
		*/
		uint32_t getEntryPointFlags( ast::EntryPoint v )const noexcept
		{
			return m_flags[size_t( v )];
		}

		/**
		*\brief
		*	Adds a function flag to the given entry point.
		*\param[in] type
		*	The entry point.
		*\param[in] flag
		*	The flag to add.
		*/
		void addFlag( ast::EntryPoint type, ast::stmt::FunctionFlag flag )noexcept
		{
			m_flags[size_t( type )] |= uint32_t( flag );
		}

	private:
		std::array< uint32_t, size_t( ast::EntryPoint::eCompute ) + 1u > m_flags{};
	};
}

#include "PipelineWriter.inl"

#endif
