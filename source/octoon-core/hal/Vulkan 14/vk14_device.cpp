#include "vk14_device.h"
#include "vk14_device_context.h"
#include "vk14_device_property.h"
#include "vk14_graphics_data.h"
#include "vk14_texture.h"
#include "vk14_sampler.h"
#include "vk14_framebuffer.h"
#include "vk14_shader.h"
#include "vk14_pipeline.h"
#include "vk14_descriptor.h"
#include "vk14_input_layout.h"
#include "vk14_render_state.h"
#include "vk14_system.h"
#include "../Vulkan Common/vk_swapchain.h"
#include <octoon/runtime/except.h>
#include <iostream>
#include <vector>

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
			// 清理设备上下文 - 这会强制释放相关资源
			_deviceContexts.clear();

			// 清理设备属性
			_deviceProperty.reset();

			// 销毁命令池
			if (_commandPool != VK_NULL_HANDLE && vkDestroyCommandPool && _device != VK_NULL_HANDLE)
			{
				vkDestroyCommandPool(_device, _commandPool, nullptr);
				_commandPool = VK_NULL_HANDLE;
			}

			if (_device != VK_NULL_HANDLE)
			{
				// 等待设备空闲，确保所有操作完成
				if (vkDeviceWaitIdle)
				{
					VkResult result = vkDeviceWaitIdle(_device);
					if (result != VK_SUCCESS)
					{
						std::cerr << "WARNING: vkDeviceWaitIdle failed with result: " << result << std::endl;
					}
				}

				// 确保vkDestroyDevice函数指针可用
				if (vkDestroyDevice)
				{
					vkDestroyDevice(_device, nullptr);
				}
				_device = VK_NULL_HANDLE;
			}

			_physicalDevice = VK_NULL_HANDLE;
			_graphicsQueue = VK_NULL_HANDLE;
			_presentQueue = VK_NULL_HANDLE;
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
			auto layout = std::make_shared<VK14InputLayout>();
			layout->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (layout->setup(desc))
				return layout;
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
			auto renderState = std::make_shared<VK14RenderState>();
			renderState->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (renderState->setup(desc))
				return renderState;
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
			auto descriptorSet = std::make_shared<VK14DescriptorSet>();
			descriptorSet->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (descriptorSet->setup(desc))
				return descriptorSet;
			return nullptr;
		}

		GraphicsDescriptorSetLayoutPtr VK14Device::createDescriptorSetLayout(const GraphicsDescriptorSetLayoutDesc& desc) noexcept
		{
			auto layout = std::make_shared<VK14DescriptorSetLayout>();
			layout->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (layout->setup(desc))
				return layout;
			return nullptr;
		}

		GraphicsDescriptorPoolPtr VK14Device::createDescriptorPool(const GraphicsDescriptorPoolDesc& desc) noexcept
		{
			auto pool = std::make_shared<VK14DescriptorPool>();
			pool->setDevice(this->downcast_pointer<GraphicsDevice>());
			if (pool->setup(desc))
				return pool;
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

		VkCommandPool VK14Device::getCommandPool() const noexcept
		{
			return _commandPool;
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
			static int callCount = 0;
			callCount++;
			std::cout << "=== createLogicalDevice called " << callCount << " times ===" << std::endl;

			// 临时实现：获取第一个可用的物理设备并创建逻辑设备
			auto system = VulkanSystem::instance();
			if (!system || !system->isInitialized())
			{
				std::cerr << "VulkanSystem not initialized" << std::endl;
				return false;
			}

			// 检查vkGetDeviceProcAddr是否已经加载
			if (!vkGetDeviceProcAddr)
			{
				std::cerr << "ERROR: vkGetDeviceProcAddr is null! VulkanSystem may not be properly initialized." << std::endl;
				return false;
			}

			VkInstance instance = system->getInstance();

			// 枚举物理设备
			uint32_t deviceCount = 0;
			vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
			if (deviceCount == 0)
			{
				std::cerr << "Failed to find GPUs with Vulkan support!" << std::endl;
				return false;
			}

			std::vector<VkPhysicalDevice> devices(deviceCount);
			vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

			// 使用第一个设备
			_physicalDevice = devices[0];

			// 打印物理设备信息
			VkPhysicalDeviceProperties deviceProperties;
			vkGetPhysicalDeviceProperties(_physicalDevice, &deviceProperties);
			std::cout << "Selected physical device: " << deviceProperties.deviceName << std::endl;

			// 查找队列族
			uint32_t queueFamilyCount = 0;
			vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueFamilyCount, nullptr);
			std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
			vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueFamilyCount, queueFamilies.data());

			std::cout << "Found " << queueFamilyCount << " queue families:" << std::endl;
			for (uint32_t i = 0; i < queueFamilyCount; i++)
			{
				std::cout << "Queue family " << i << ": count=" << queueFamilies[i].queueCount
					<< ", flags=0x" << std::hex << queueFamilies[i].queueFlags << std::dec << std::endl;
			}

			// 找到支持图形的队列族
			bool foundGraphicsQueue = false;
			std::cout << "Looking for VK_QUEUE_GRAPHICS_BIT (0x" << std::hex << VK_QUEUE_GRAPHICS_BIT << std::dec << ")" << std::endl;
			for (uint32_t i = 0; i < queueFamilyCount; i++)
			{
				std::cout << "Checking queue family " << i << ": flags=0x" << std::hex << queueFamilies[i].queueFlags
					<< ", AND result=0x" << (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) << std::dec << std::endl;
				if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
				{
					_graphicsQueueFamily = i;
					_presentQueueFamily = i; // 临时假设同一个队列族
					foundGraphicsQueue = true;
					std::cout << "Found graphics queue family: " << i << std::endl;
					std::cout << "Setting foundGraphicsQueue to true" << std::endl;
					break;
				}
			}

			std::cout << "After loop: foundGraphicsQueue = " << (foundGraphicsQueue ? "true" : "false") << std::endl;

			if (!foundGraphicsQueue)
			{
				std::cerr << "Could not find queue families with required properties on physical device " << std::hex << _physicalDevice << "!" << std::endl;
				return false;
			}

			// 创建逻辑设备
			VkDeviceQueueCreateInfo queueCreateInfo = {};
			queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
			queueCreateInfo.queueFamilyIndex = _graphicsQueueFamily;
			queueCreateInfo.queueCount = 1;
			float queuePriority = 1.0f;
			queueCreateInfo.pQueuePriorities = &queuePriority;

			VkPhysicalDeviceFeatures deviceFeatures = {};

			// 启用设备扩展
			std::vector<const char*> deviceExtensions = {
				VK_KHR_SWAPCHAIN_EXTENSION_NAME
			};

			VkDeviceCreateInfo createInfo = {};
			createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
			createInfo.pQueueCreateInfos = &queueCreateInfo;
			createInfo.queueCreateInfoCount = 1;
			createInfo.pEnabledFeatures = &deviceFeatures;
			createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
			createInfo.ppEnabledExtensionNames = deviceExtensions.data();

			std::cout << "Enabling device extensions:" << std::endl;
			for (const auto& ext : deviceExtensions)
			{
				std::cout << "  - " << ext << std::endl;
			}

			if (vkCreateDevice(_physicalDevice, &createInfo, nullptr, &_device) != VK_SUCCESS)
			{
				std::cerr << "Failed to create logical device!" << std::endl;
				return false;
			}

			// 先加载设备相关函数
			loadDeviceFunctions(_device);

			// 验证函数指针是否已加载
			if (!vkGetDeviceQueue)
			{
				std::cerr << "ERROR: vkGetDeviceQueue is still null after loading!" << std::endl;
				return false;
			}

			// 然后获取队列句柄
			vkGetDeviceQueue(_device, _graphicsQueueFamily, 0, &_graphicsQueue);
			vkGetDeviceQueue(_device, _presentQueueFamily, 0, &_presentQueue);

			return true;
		}

		bool VK14Device::pickPhysicalDevice() noexcept
		{
			// TODO: 选择合适的物理设备
			return true;
		}

		bool VK14Device::createCommandPool() noexcept
		{
			VkCommandPoolCreateInfo poolInfo = {};
			poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
			poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
			poolInfo.queueFamilyIndex = _graphicsQueueFamily;

			if (vkCreateCommandPool(_device, &poolInfo, nullptr, &_commandPool) != VK_SUCCESS)
			{
				std::cerr << "Failed to create command pool!" << std::endl;
				return false;
			}

			return true;
		}
	}
}