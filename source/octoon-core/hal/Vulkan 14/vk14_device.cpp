#include "vk14_device.h"
#include "vk14_device_context.h"
#include "vk14_device_property.h"
#include "vk14_graphics_data.h"
#include "vk14_texture.h"
#include "vk14_sampler.h"
#include "vk14_framebuffer.h"
#include "vk14_shader.h"
#include "vk14_pipeline.h"
#include "../Vulkan Common/vk_swapchain.h"
#include <octoon/runtime/except.h>

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14Device, VKDevice, "VK14Device")

		VK14Device::VK14Device() noexcept
			: _device(VK_NULL_HANDLE)
			, _physicalDevice(VK_NULL_HANDLE)
			, _graphicsQueue(VK_NULL_HANDLE)
			, _presentQueue(VK_NULL_HANDLE)
			, _graphicsQueueFamily(0)
			, _presentQueueFamily(0)
			, _commandPool(VK_NULL_HANDLE)
		{
		}

		VK14Device::~VK14Device() noexcept
		{
			this->close();
		}

		bool VK14Device::setup(const GraphicsDeviceDesc& desc) noexcept
		{
			_deviceDesc = desc;

			if (!this->pickPhysicalDevice())
				return false;

			if (!this->createLogicalDevice())
				return false;

			if (!this->createCommandPool())
				return false;

			// 创建设备属性
			_deviceProperty = std::make_shared<VK14DeviceProperty>();
			auto vkDeviceProperty = std::static_pointer_cast<VKDeviceProperty>(_deviceProperty);
			vkDeviceProperty->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (!vkDeviceProperty->setup(_physicalDevice))
				return false;

			return true;
		}

		void VK14Device::close() noexcept
		{
			_deviceContexts.clear();
		}

		std::shared_ptr<GraphicsSwapchain> VK14Device::createSwapchain(const GraphicsSwapchainDesc& desc) noexcept
		{
			auto swapchain = std::make_shared<VulkanSwapchain>();
			swapchain->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (swapchain->setup(desc))
				return swapchain;
			return nullptr;
		}

		GraphicsContextPtr VK14Device::createDeviceContext(const GraphicsContextDesc& desc) noexcept
		{
			auto context = std::make_shared<VK14DeviceContext>();
			context->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (context->setup(desc))
			{
				_deviceContexts.push_back(context);
				return context;
			}
			return nullptr;
		}

		GraphicsInputLayoutPtr VK14Device::createInputLayout(const GraphicsInputLayoutDesc& desc) noexcept
		{
			// TODO: 实现VK14InputLayout
			return nullptr;
		}

		GraphicsDataPtr VK14Device::createGraphicsData(const GraphicsDataDesc& desc) noexcept
		{
			auto data = std::make_shared<VK14GraphicsData>();
			data->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (data->setup(desc))
				return data;
			return nullptr;
		}

		std::shared_ptr<GraphicsTexture> VK14Device::createTexture(const GraphicsTextureDesc& desc) noexcept
		{
			auto texture = std::make_shared<VK14Texture>();
			texture->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (texture->setup(desc))
				return texture;
			return nullptr;
		}

		GraphicsSamplerPtr VK14Device::createSampler(const GraphicsSamplerDesc& desc) noexcept
		{
			auto sampler = std::make_shared<VK14Sampler>();
			sampler->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (sampler->setup(desc))
				return sampler;
			return nullptr;
		}

		GraphicsFramebufferPtr VK14Device::createFramebuffer(const GraphicsFramebufferDesc& desc) noexcept
		{
			auto framebuffer = std::make_shared<VK14Framebuffer>();
			framebuffer->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (framebuffer->setup(desc))
				return framebuffer;
			return nullptr;
		}

		GraphicsFramebufferLayoutPtr VK14Device::createFramebufferLayout(const GraphicsFramebufferLayoutDesc& desc) noexcept
		{
			auto layout = std::make_shared<VK14FramebufferLayout>();
			layout->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (layout->setup(desc))
				return layout;
			return nullptr;
		}

		GraphicsShaderPtr VK14Device::createShader(const GraphicsShaderDesc& desc) noexcept
		{
			auto shader = std::make_shared<VK14Shader>();
			shader->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (shader->setup(desc))
				return shader;
			return nullptr;
		}

		GraphicsProgramPtr VK14Device::createProgram(const GraphicsProgramDesc& desc) noexcept
		{
			auto program = std::make_shared<VK14Program>();
			program->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (program->setup(desc))
				return program;
			return nullptr;
		}

		std::shared_ptr<RenderState> VK14Device::createRenderState(const RenderStateDesc& desc) noexcept
		{
			// TODO: 实现VK14RenderState
			return nullptr;
		}

		GraphicsPipelinePtr VK14Device::createRenderPipeline(const GraphicsPipelineDesc& desc) noexcept
		{
			auto pipeline = std::make_shared<VK14Pipeline>();
			pipeline->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (pipeline->setup(desc))
				return pipeline;
			return nullptr;
		}

		GraphicsDescriptorSetPtr VK14Device::createDescriptorSet(const GraphicsDescriptorSetDesc& desc) noexcept
		{
			// TODO: 实现VK14DescriptorSet
			return nullptr;
		}

		GraphicsDescriptorSetLayoutPtr VK14Device::createDescriptorSetLayout(const GraphicsDescriptorSetLayoutDesc& desc) noexcept
		{
			// TODO: 实现VK14DescriptorSetLayout
			return nullptr;
		}

		GraphicsDescriptorPoolPtr VK14Device::createDescriptorPool(const GraphicsDescriptorPoolDesc& desc) noexcept
		{
			// TODO: 实现VK14DescriptorPool
			return nullptr;
		}

		void VK14Device::copyDescriptorSets(std::shared_ptr<GraphicsDescriptorSet>& source, std::uint32_t descriptorCopyCount, const std::shared_ptr<GraphicsDescriptorSet> descriptorCopies[]) noexcept
		{
			// TODO: 实现descriptor sets拷贝
		}

		const SystemInfo& VK14Device::getSystemInfo() const noexcept
		{
			return _deviceProperty->getSystemInfo();
		}

		const GraphicsDeviceDesc& VK14Device::getDeviceDesc() const noexcept
		{
			return _deviceDesc;
		}

		VkDevice VK14Device::getLogicalDevice() const noexcept
		{
			return _device;
		}

		VkDevice VK14Device::getDevice() const noexcept
		{
			return _device;
		}

		VkPhysicalDevice VK14Device::getPhysicalDevice() const noexcept
		{
			return _physicalDevice;
		}

		VkQueue VK14Device::getGraphicsQueue() const noexcept
		{
			return _graphicsQueue;
		}

		VkQueue VK14Device::getPresentQueue() const noexcept
		{
			return _presentQueue;
		}

		uint32_t VK14Device::getGraphicsQueueFamily() const noexcept
		{
			return _graphicsQueueFamily;
		}

		uint32_t VK14Device::getPresentQueueFamily() const noexcept
		{
			return _presentQueueFamily;
		}

		bool VK14Device::createLogicalDevice() noexcept
		{
			// TODO: 创建Vulkan逻辑设备
			return true;
		}

		bool VK14Device::pickPhysicalDevice() noexcept
		{
			// TODO: 选择合适的物理设备
			return true;
		}

		bool VK14Device::createCommandPool() noexcept
		{
			// TODO: 创建命令池
			return true;
		}
	}
}