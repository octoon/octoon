#ifndef OCTOON_VK_BASIC_H_
#define OCTOON_VK_BASIC_H_

#include <vector>
#include <memory>
#include <octoon/hal/graphics.h>
#include <octoon/hal/graphics_types.h>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>

namespace octoon
{
    namespace hal
    {
        // Vulkan扩展函数指针定义
        extern PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessengerEXT;
        extern PFN_vkDestroyDebugUtilsMessengerEXT vkDestroyDebugUtilsMessengerEXT;
        extern PFN_vkCmdBeginDebugUtilsLabelEXT vkCmdBeginDebugUtilsLabelEXT;
        extern PFN_vkCmdEndDebugUtilsLabelEXT vkCmdEndDebugUtilsLabelEXT;

        // Vulkan基础工具类
        class VulkanHelper final
        {
        public:
            static VkFormat findSupportedFormat(
                VkPhysicalDevice physicalDevice,
                const std::vector<VkFormat>& candidates,
                VkImageTiling tiling,
                VkFormatFeatureFlags features) noexcept;

            static uint32_t findMemoryType(
                VkPhysicalDevice physicalDevice,
                uint32_t typeFilter,
                VkMemoryPropertyFlags properties) noexcept;

            static VkSampleCountFlagBits getMaxUsableSampleCount(VkPhysicalDevice physicalDevice) noexcept;
            
            static std::vector<const char*> getRequiredExtensions(bool enableValidationLayers) noexcept;
        };

        // 初始化Vulkan扩展
        bool initVkExtension() noexcept;

        // 检查设备扩展支持
        bool checkDeviceExtensionSupport(VkPhysicalDevice device, const std::vector<const char*>& extensions) noexcept;

        // 创建调试工具
        VkResult createDebugUtilsMessengerEXT(
            VkInstance instance,
            const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
            const VkAllocationCallbacks* pAllocator,
            VkDebugUtilsMessengerEXT* pDebugMessenger) noexcept;

        // 销毁调试工具
        void destroyDebugUtilsMessengerEXT(
            VkInstance instance,
            VkDebugUtilsMessengerEXT debugMessenger,
            const VkAllocationCallbacks* pAllocator) noexcept;
    }
}

#endif
