#include "vk_device.h"
#include "vk_swapchain.h"
#include <algorithm>
#include <map>

namespace octoon
{
    namespace hal
    {
        OctoonImplementSubClass(VulkanDevice, GraphicsDevice, "VulkanDevice")

        VulkanDevice::VulkanDevice() noexcept
            : device_(VK_NULL_HANDLE)
            , physicalDevice_(VK_NULL_HANDLE)
        {
        }

        VulkanDevice::~VulkanDevice() noexcept
        {
            this->close();
        }

        // Helper function to score devices based on our preferences
        int rateDeviceSuitability(VkPhysicalDevice device) 
        {
            VkPhysicalDeviceProperties deviceProperties;
            VkPhysicalDeviceFeatures deviceFeatures;
            vkGetPhysicalDeviceProperties(device, &deviceProperties);
            vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

            int score = 0;

            // Discrete GPUs have a significant performance advantage
            if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                score += 1000;
            }

            // Maximum possible size of textures affects graphics quality
            score += deviceProperties.limits.maxImageDimension2D;

            // Application can't function without geometry shaders
            if (!deviceFeatures.geometryShader) {
                return 0;
            }

            return score;
        }

        bool
        VulkanDevice::setup(const GraphicsDeviceDesc& desc) noexcept
        {
            auto vkSystem = VulkanSystem::instance();
            if (!vkSystem->open())
                return false;

            uint32_t deviceCount = 0;
            vkEnumeratePhysicalDevices(vkSystem->getInstance(), &deviceCount, nullptr);

            if (deviceCount == 0)
                return false;

            std::vector<VkPhysicalDevice> devices(deviceCount);
            vkEnumeratePhysicalDevices(vkSystem->getInstance(), &deviceCount, devices.data());

            // Use an ordered map to automatically sort candidates by increasing score
            std::multimap<int, VkPhysicalDevice> candidates;

            for (const auto& device : devices) {
                int score = rateDeviceSuitability(device);
                candidates.insert(std::make_pair(score, device));
            }

            // Check if the best candidate is suitable at all
            if (candidates.rbegin()->first > 0) {
                physicalDevice_ = candidates.rbegin()->second;
            } else {
                return false;
            }

            // Find queue family with graphics capabilities
            uint32_t queueFamilyCount = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &queueFamilyCount, nullptr);

            std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
            vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &queueFamilyCount, queueFamilies.data());

            uint32_t graphicsQueueFamilyIndex = UINT32_MAX;
            for (uint32_t i = 0; i < queueFamilyCount; i++) {
                if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                    graphicsQueueFamilyIndex = i;
                    break;
                }
            }

            if (graphicsQueueFamilyIndex == UINT32_MAX) {
                return false;
            }

            float queuePriorities[] = {0.0f};
            VkDeviceQueueCreateInfo queueCreateInfo = {};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = queuePriorities;

            // Enable required device features
            VkPhysicalDeviceFeatures deviceFeatures = {};
            deviceFeatures.geometryShader = VK_TRUE;

            // Enable required extensions
            std::vector<const char*> deviceExtensions = {
                VK_KHR_SWAPCHAIN_EXTENSION_NAME
            };

            VkDeviceCreateInfo deviceCreateInfo = {};
            deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
            deviceCreateInfo.queueCreateInfoCount = 1;
            deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
            deviceCreateInfo.pEnabledFeatures = &deviceFeatures;
            deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
            deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions.data();

            if (vkCreateDevice(physicalDevice_, &deviceCreateInfo, nullptr, &device_) != VK_SUCCESS)
                return false;

            return true;
        }

        void
        VulkanDevice::close() noexcept
        {
            if (device_)
            {
                vkDestroyDevice(device_, nullptr);
                device_ = VK_NULL_HANDLE;
            }
        }

        std::shared_ptr<GraphicsSwapchain>
        VulkanDevice::createSwapchain(const GraphicsSwapchainDesc& desc) noexcept
        {
            auto swapchain = std::make_shared<VulkanSwapchain>();
            swapchain->setDevice(this->downcast_pointer<GraphicsDevice>());
            if (swapchain->setup(desc))
                return swapchain;
            return nullptr;
        }

        VkDevice
        VulkanDevice::getDevice() const noexcept
        {
            return device_;
        }

        VkPhysicalDevice
        VulkanDevice::getPhysicalDevice() const noexcept
        {
            return physicalDevice_;
        }
    }
}