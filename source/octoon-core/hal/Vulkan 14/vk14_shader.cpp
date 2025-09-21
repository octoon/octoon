#include "vk14_shader.h"
#include "vk14_device.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <filesystem>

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

			std::vector<uint8_t> spirvCode;

			// 检查是否需要从GLSL编译为SPIR-V
			if (desc.getLanguage() == octoon::ShaderLanguage::GLSL)
			{
				// 转换string到vector<uint8_t>
			std::vector<uint8_t> glslCode(bytecode.begin(), bytecode.end());
			if (!compileGLSLToSPIRV(glslCode, stage, spirvCode))
				{
					std::cerr << "Failed to compile GLSL to SPIR-V!" << std::endl;
					return false;
				}
			}
			else
			{
				// 假设已经是SPIR-V格式
				spirvCode.assign(bytecode.begin(), bytecode.end());
			}

			// 创建着色器模块
			VkShaderModuleCreateInfo createInfo = {};
			createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
			createInfo.codeSize = spirvCode.size();
			createInfo.pCode = reinterpret_cast<const uint32_t*>(spirvCode.data());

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

		bool
		VK14Shader::compileGLSLToSPIRV(const std::vector<uint8_t>& glslCode, uint32_t stage, std::vector<uint8_t>& spirvCode) noexcept
		{
			// 创建临时文件来保存GLSL代码
			std::string tempDir = std::filesystem::temp_directory_path().string();
			std::string glslFile = tempDir + "/temp_shader.glsl";
			std::string spirvFile = tempDir + "/temp_shader.spv";

			// 写入GLSL代码到临时文件
			std::ofstream glslOut(glslFile, std::ios::binary);
			if (!glslOut.is_open())
			{
				std::cerr << "Failed to create temporary GLSL file!" << std::endl;
				return false;
			}
			glslOut.write(reinterpret_cast<const char*>(glslCode.data()), glslCode.size());
			glslOut.close();

			// 确定着色器阶段参数
			std::string stageArg;
			if (stage & 0x1) // VertexBit
				stageArg = "-S vert";
			else if (stage & 0x2) // FragmentBit
				stageArg = "-S frag";
			else if (stage & 0x4) // GeometryBit
				stageArg = "-S geom";
			else if (stage & 0x8) // ComputeBit
				stageArg = "-S comp";
			else if (stage & 0x10) // TessellationControlBit
				stageArg = "-S tesc";
			else if (stage & 0x20) // TessellationEvaluationBit
				stageArg = "-S tese";
			else
			{
				std::cerr << "Unsupported shader stage for compilation: " << stage << std::endl;
				return false;
			}

			// 构建glslangValidator命令
			std::string command = "glslangValidator " + stageArg + " -V -o \"" + spirvFile + "\" \"" + glslFile + "\"";

			// 执行编译
			int result = std::system(command.c_str());
			if (result != 0)
			{
				std::cerr << "GLSL compilation failed with exit code: " << result << std::endl;
				std::filesystem::remove(glslFile);
				return false;
			}

			// 读取编译后的SPIR-V文件
			std::ifstream spirvIn(spirvFile, std::ios::binary | std::ios::ate);
			if (!spirvIn.is_open())
			{
				std::cerr << "Failed to read compiled SPIR-V file!" << std::endl;
				std::filesystem::remove(glslFile);
				return false;
			}

			size_t fileSize = spirvIn.tellg();
			spirvIn.seekg(0, std::ios::beg);

			spirvCode.resize(fileSize);
			spirvIn.read(reinterpret_cast<char*>(spirvCode.data()), fileSize);
			spirvIn.close();

			// 清理临时文件
			std::filesystem::remove(glslFile);
			std::filesystem::remove(spirvFile);

			return true;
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

			_shaders.reserve(shaders.size());

			for (const auto& shader : shaders)
			{
				if (!shader)
					continue;

				auto vk14Shader = shader->downcast_pointer<VK14Shader>();
				if (!vk14Shader)
					continue;

				_shaders.push_back(vk14Shader);
			}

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