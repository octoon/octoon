#ifndef OCTOON_VK14_SHADER_H_
#define OCTOON_VK14_SHADER_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_shader.h>

namespace octoon
{
	namespace hal
	{
		class VK14Shader final : public GraphicsShader
		{
			OctoonDeclareSubClass(VK14Shader, GraphicsShader)
		public:
			VK14Shader() noexcept;
			~VK14Shader() noexcept;

			bool setup(const GraphicsShaderDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsShaderDesc& getShaderDesc() const noexcept override;

			VkShaderModule getShaderModule() const noexcept;
			VkShaderStageFlagBits getShaderStage() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

			bool compileGLSLToSPIRV(const std::vector<uint8_t>& glslCode, uint32_t stage, std::vector<uint8_t>& spirvCode) noexcept;

		private:
			VK14Shader(const VK14Shader&) = delete;
			VK14Shader& operator=(const VK14Shader&) = delete;

		private:
			VkDevice _device;
			VkShaderModule _shaderModule;
			VkShaderStageFlagBits _shaderStage;
			GraphicsShaderDesc _shaderDesc;
			GraphicsDeviceWeakPtr _deviceRef;
		};

		class VK14Program final : public GraphicsProgram
		{
			OctoonDeclareSubClass(VK14Program, GraphicsProgram)
		public:
			VK14Program() noexcept;
			~VK14Program() noexcept;

			bool setup(const GraphicsProgramDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsProgramDesc& getProgramDesc() const noexcept override;

			const GraphicsParams& getActiveParams() const noexcept override;
			const GraphicsAttributes& getActiveAttributes() const noexcept override;

			const std::vector<VK14ShaderPtr>& getShaders() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VK14Program(const VK14Program&) = delete;
			VK14Program& operator=(const VK14Program&) = delete;

		private:
			GraphicsProgramDesc _programDesc;
			std::vector<VK14ShaderPtr> _shaders;
			GraphicsParams _activeParams;
			GraphicsAttributes _activeAttributes;
			GraphicsDeviceWeakPtr _deviceRef;
		};
	}
}

#endif