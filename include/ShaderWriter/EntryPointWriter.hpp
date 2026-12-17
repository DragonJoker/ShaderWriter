/*
See LICENSE file in root folder
*/
#ifndef ___SDW_EntryPointWriter_H___
#define ___SDW_EntryPointWriter_H___

#include "ShaderWriter/Writer.hpp"

namespace sdw
{
	/**
	*\brief
	*	Base class for shader writers handling a single entry point.
	*/
	class EntryPointWriter
		: public ShaderWriter
	{
	protected:
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The shader stage.
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*\param[in] allocator
		*	The allocator used by the shader.
		*/
		SDW_API EntryPointWriter( ast::ShaderStage type
			, uint32_t flags
			, ShaderAllocator * allocator );
		/**
		*\brief
		*	Constructor.
		*\param[in] type
		*	The shader stage.
		*\param[in] builder
		*	The shader builder to use.
		*\param[in] flags
		*	The entry point function flags (combination of ast::stmt::FunctionFlag).
		*/
		SDW_API EntryPointWriter( ast::ShaderStage type	
			, ShaderBuilder & builder
			, uint32_t flags );
		/**
		*\brief
		*	Destructor.
		*/
		SDW_API ~EntryPointWriter()noexcept;

	public:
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
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells if the input is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declInput( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader input variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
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
		*\param[in] location
		*	The variable location.
		*\param[in] enabled
		*	Tells if the output is enabled (if not, no declaration statement is emitted).
		*\return
		*	The variable.
		*/
		template< typename T >
		T declOutput( std::string name
			, uint32_t location
			, bool enabled = true );
		/**
		*\brief
		*	Declares a shader output variable.
		*\tparam T
		*	The variable type.
		*\param[in] name
		*	The variable name.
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
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );
		/**
		*\brief
		*	Registers an output variable in the shader builder.
		*\param[in] name
		*	The variable name.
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
			, uint32_t location
			, uint64_t attributes
			, type::TypePtr type );

		/**
		*\brief
		*	Retrieves the entry point function flags.
		*\return
		*	The entry point function flags.
		*/
		uint32_t getEntryPointFlags()const noexcept
		{
			return m_flags;
		}

		/**
		*\brief
		*	Adds a flag to the entry point function flags.
		*\param[in] flag
		*	The flag to add.
		*/
		void addFlag( ast::stmt::FunctionFlag flag )noexcept
		{
			m_flags |= uint32_t( flag );
		}

	private:
		ast::EntryPoint m_entryPoint;
		uint32_t m_flags{};
	};
}

#include "EntryPointWriter.inl"

#endif
