#include "vk14_shader.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubInterface(VK14Shader, GraphicsShader, "VK14Shader")

		VK14Shader::VK14Shader() noexcept
			: _device(VK_NULL_HANDLE)
			, _shaderModule(VK_NULL_HANDLE)
			, _shaderStage(VK_SHADER_STAGE_VERTEX_BIT)
		{
		}

		VK14Shader::~VK14Shader() noexcept
		{
			this->close();
		}

		bool
		VK14Shader::setup(const GraphicsShaderDesc& desc) noexcept
		{
			_shaderDesc = desc;
			// TODO: Create shader module from desc
			return true;
		}

		void
		VK14Shader::close() noexcept
		{
			if (_shaderModule != VK_NULL_HANDLE)
			{
				vkDestroyShaderModule(_device, _shaderModule, nullptr);
				_shaderModule = VK_NULL_HANDLE;
			}
		}

		const GraphicsShaderDesc&
		VK14Shader::getShaderDesc() const noexcept
		{
			return _shaderDesc;
		}

		VkShaderModule
		VK14Shader::getShaderModule() const noexcept
		{
			return _shaderModule;
		}

		VkShaderStageFlagBits
		VK14Shader::getShaderStage() const noexcept
		{
			return _shaderStage;
		}

		void
		VK14Shader::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14Shader::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}

		OctoonImplementSubClass(VK14Program, GraphicsProgram, "VK14Program")

		VK14Program::VK14Program() noexcept
		{
		}

		VK14Program::~VK14Program() noexcept
		{
			this->close();
		}

		bool
		VK14Program::setup(const GraphicsProgramDesc& desc) noexcept
		{
			_programDesc = desc;
			// TODO: Link shaders
			return true;
		}

		void
		VK14Program::close() noexcept
		{
			_shaders.clear();
		}

		const GraphicsProgramDesc&
		VK14Program::getProgramDesc() const noexcept
		{
			return _programDesc;
		}

		const GraphicsParams&
		VK14Program::getActiveParams() const noexcept
		{
			return _activeParams;
		}

		const GraphicsAttributes&
		VK14Program::getActiveAttributes() const noexcept
		{
			return _activeAttributes;
		}

		const std::vector<VK14ShaderPtr>&
		VK14Program::getShaders() const noexcept
		{
			return _shaders;
		}

		void
		VK14Program::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14Program::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}
	}
}