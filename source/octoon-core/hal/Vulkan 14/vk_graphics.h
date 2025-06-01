#ifndef OCTOON_VULKAN_14_GRAPHICS_H_
#define OCTOON_VULKAN_14_GRAPHICS_H_

#include <octoon/hal/vulkan/vk_device.h>
#include <octoon/hal/graphics.h>

namespace octoon
{
	namespace hal
	{
		class VulkanGraphics14 final : public Graphics
		{
		public:
			VulkanGraphics14() noexcept;
			~VulkanGraphics14() noexcept;

			bool setup(const GraphicsDeviceDesc& desc) noexcept override;
			void close() noexcept override;

			GraphicsSwapchainPtr createSwapchain(const GraphicsSwapchainDesc& desc) noexcept override;
			GraphicsContextPtr createDeviceContext(const GraphicsContextDesc& desc) noexcept override;
			GraphicsInputLayoutPtr createInputLayout(const GraphicsInputLayoutDesc& desc) noexcept override;
			GraphicsDataPtr createGraphicsData(const GraphicsDataDesc& desc) noexcept override;
			GraphicsTexturePtr createTexture(const GraphicsTextureDesc& desc) noexcept override;
			GraphicsSamplerPtr createSampler(const GraphicsSamplerDesc& desc) noexcept override;
			GraphicsFramebufferPtr createFramebuffer(const GraphicsFramebufferDesc& desc) noexcept override;
			GraphicsPipelinePtr createRenderPipeline(const GraphicsPipelineDesc& desc) noexcept override;
			GraphicsDescriptorSetPtr createDescriptorSet(const GraphicsDescriptorSetDesc& desc) noexcept override;
			GraphicsDescriptorSetLayoutPtr createDescriptorSetLayout(const GraphicsDescriptorSetLayoutDesc& desc) noexcept override;
			GraphicsShaderPtr createShader(const GraphicsShaderDesc& desc) noexcept override;

			void render(const GraphicsContextPtr& context) noexcept override;
			void present() noexcept override;

		private:
			VulkanGraphics14(const VulkanGraphics14&) = delete;
			VulkanGraphics14& operator=(const VulkanGraphics14&) = delete;

		private:
			std::unique_ptr<VulkanDevice> _device;
		};
	}
}

#endif
