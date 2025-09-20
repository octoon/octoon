#include "vk14_shader.h"
#include "vk14_device.h"
#include <iostream>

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

			auto device = _deviceRef.lock();
			if (!device)
				return false;

			auto vk14Device = device->downcast_pointer<VK14Device>();
			if (!vk14Device)
				return false;

			_device = vk14Device->getDevice();

			// 转换着色器阶段
			auto stage = desc.getStage();
			if (stage & 0x1) // VertexBit
				_shaderStage = VK_SHADER_STAGE_VERTEX_BIT;
			else if (stage & 0x2) // FragmentBit
				_shaderStage = VK_SHADER_STAGE_FRAGMENT_BIT;
			else if (stage & 0x4) // GeometryBit
				_shaderStage = VK_SHADER_STAGE_GEOMETRY_BIT;
			else if (stage & 0x8) // ComputeBit
				_shaderStage = VK_SHADER_STAGE_COMPUTE_BIT;
			else if (stage & 0x10) // TessellationControlBit
				_shaderStage = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
			else if (stage & 0x20) // TessellationEvaluationBit
				_shaderStage = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
			else
			{
				std::cerr << "Unsupported shader stage: " << stage << std::endl;
				return false;
			}

			// 获取字节码
			const auto& bytecode = desc.getByteCodes();
			if (bytecode.empty())
			{
				std::cerr << "Empty shader bytecode!" << std::endl;
				return false;
			}

			// 创建着色器模块
			VkShaderModuleCreateInfo createInfo = {};
			createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
			createInfo.codeSize = bytecode.size();
			createInfo.pCode = reinterpret_cast<const uint32_t*>(bytecode.data());

			if (vkCreateShaderModule(_device, &createInfo, nullptr, &_shaderModule) != VK_SUCCESS)
			{
				std::cerr << "Failed to create shader module!" << std::endl;
				return false;
			}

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

			// 清空现有的着色器
			_shaders.clear();

			// 获取描述符中的着色器并转换为VK14Shader
			const auto& shaders = desc.getShaders();
			std::cout << "VK14Program::setup - converting " << shaders.size() << " shaders" << std::endl;

			_shaders.reserve(shaders.size());

			for (const auto& shader : shaders)
			{
				if (!shader)
				{
					std::cerr << "VK14Program::setup - null shader found!" << std::endl;
					continue;
				}

				auto vk14Shader = shader->downcast_pointer<VK14Shader>();
				if (!vk14Shader)
				{
					std::cerr << "VK14Program::setup - failed to downcast shader to VK14Shader!" << std::endl;
					continue;
				}

				_shaders.push_back(vk14Shader);
				std::cout << "VK14Program::setup - added shader with stage " << vk14Shader->getShaderStage() << std::endl;
			}

			std::cout << "VK14Program::setup - final shader count: " << _shaders.size() << std::endl;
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