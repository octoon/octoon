#ifndef OCTOON_VK14_DEVICE_H_
#define OCTOON_VK14_DEVICE_H_

#include "../Vulkan Common/vk_device.h"
#include <octoon/hal/graphics_device_property.h>

namespace octoon
{
	namespace hal
	{
		class VK14Device final : public VKDevice
		{
			OctoonDeclareSubClass(VK14Device, VKDevice)
		public:
			VK14Device() noexcept;
			virtual ~VK14Device() noexcept;

			bool setup(const GraphicsDeviceDesc& desc) noexcept;
			void close() noexcept;

			std::shared_ptr<GraphicsSwapchain> createSwapchain(const GraphicsSwapchainDesc& desc) noexcept override;
			GraphicsContextPtr createDeviceContext(const GraphicsContextDesc& desc) noexcept override;
			GraphicsInputLayoutPtr createInputLayout(const GraphicsInputLayoutDesc& desc) noexcept override;
			GraphicsDataPtr createGraphicsData(const GraphicsDataDesc& desc) noexcept override;
			std::shared_ptr<GraphicsTexture> createTexture(const GraphicsTextureDesc& desc) noexcept override;
			GraphicsSamplerPtr createSampler(const GraphicsSamplerDesc& desc) noexcept override;
			GraphicsFramebufferPtr createFramebuffer(const GraphicsFramebufferDesc& desc) noexcept override;
			GraphicsFramebufferLayoutPtr createFramebufferLayout(const GraphicsFramebufferLayoutDesc& desc) noexcept override;
			GraphicsShaderPtr createShader(const GraphicsShaderDesc& desc) noexcept override;
			GraphicsProgramPtr createProgram(const GraphicsProgramDesc& desc) noexcept override;
			std::shared_ptr<RenderState> createRenderState(const RenderStateDesc& desc) noexcept override;
			GraphicsPipelinePtr createRenderPipeline(const GraphicsPipelineDesc& desc) noexcept override;
			GraphicsDescriptorSetPtr createDescriptorSet(const GraphicsDescriptorSetDesc& desc) noexcept override;
			GraphicsDescriptorSetLayoutPtr createDescriptorSetLayout(const GraphicsDescriptorSetLayoutDesc& desc) noexcept override;
			GraphicsDescriptorPoolPtr createDescriptorPool(const GraphicsDescriptorPoolDesc& desc) noexcept override;

			void copyDescriptorSets(std::shared_ptr<GraphicsDescriptorSet>& source, std::uint32_t descriptorCopyCount, const std::shared_ptr<GraphicsDescriptorSet> descriptorCopies[]) noexcept override;

			const SystemInfo& getSystemInfo() const noexcept override;
			const GraphicsDeviceDesc& getDeviceDesc() const noexcept override;

			VkDevice getLogicalDevice() const noexcept override;
			VkPhysicalDevice getPhysicalDevice() const noexcept override;
			VkQueue getGraphicsQueue() const noexcept override;
			VkQueue getPresentQueue() const noexcept override;
			uint32_t getGraphicsQueueFamily() const noexcept override;
			uint32_t getPresentQueueFamily() const noexcept override;

			VkDevice getDevice() const noexcept;
			VkCommandPool getCommandPool() const noexcept;

		protected:
			bool createLogicalDevice() noexcept override;
			bool pickPhysicalDevice() noexcept override;
			bool createCommandPool() noexcept override;

		private:
			VK14Device(const VK14Device&) noexcept = delete;
			VK14Device& operator=(const VK14Device&) noexcept = delete;

		private:
			VkDevice _device;
			VkPhysicalDevice _physicalDevice;
			VkQueue _graphicsQueue;
			VkQueue _presentQueue;
			uint32_t _graphicsQueueFamily;
			uint32_t _presentQueueFamily;
			VkCommandPool _commandPool;

			GraphicsDeviceDesc _deviceDesc;
			GraphicsContextWeaks _deviceContexts;
			GraphicsDevicePropertyPtr _deviceProperty;
		};
	}
}

#endif