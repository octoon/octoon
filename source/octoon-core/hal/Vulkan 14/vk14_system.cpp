#include "vk14_system.h"
#include "../Vulkan Common/vk_basic.h"
#include <iostream>

namespace octoon
{
    namespace hal
    {
        OctoonImplementSingleton(VulkanSystem);

        VulkanSystem::VulkanSystem() noexcept
            : instance_(VK_NULL_HANDLE)
            , initialized_(false)
        {
        }

        VulkanSystem::~VulkanSystem() noexcept
        {
            this->close();
        }

        bool
        VulkanSystem::open(bool enableValidationLayers) noexcept
        {
            std::cout << "VulkanSystem::open called with enableValidationLayers=" << enableValidationLayers << std::endl;
            if (initialized_)
            {
                std::cout << "VulkanSystem already initialized, returning true" << std::endl;
                return true;
            }

            // 首先初始化Vulkan函数指针
            if (!initVkExtension())
            {
                std::cerr << "Failed to initialize Vulkan extensions" << std::endl;
                return false;
            }

            enableValidationLayers_ = enableValidationLayers;
            validationLayers_ = getValidationLayers();
            requiredExtensions_ = getRequiredExtensions(enableValidationLayers_);

            std::cout << "Required Vulkan extensions (" << requiredExtensions_.size() << "):" << std::endl;
            for (const auto& ext : requiredExtensions_)
            {
                std::cout << "  - " << ext << std::endl;
            }

            if (enableValidationLayers_ && !checkValidationLayerSupport())
            {
                std::cerr << "Validation layers requested, but not available!" << std::endl;
                return false;
            }

            VkApplicationInfo appInfo = {};
            appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
            appInfo.pApplicationName = "Octoon";
            appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
            appInfo.pEngineName = "Octoon Engine";
            appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
            appInfo.apiVersion = VK_API_VERSION_1_4;

            VkInstanceCreateInfo createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            createInfo.pApplicationInfo = &appInfo;
            createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions_.size());
            createInfo.ppEnabledExtensionNames = requiredExtensions_.data();

            if (enableValidationLayers_)
            {
                createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers_.size());
                createInfo.ppEnabledLayerNames = validationLayers_.data();
            }
            else
            {
                createInfo.enabledLayerCount = 0;
            }

            if (vkCreateInstance(&createInfo, nullptr, &instance_) != VK_SUCCESS)
            {
                std::cerr << "Failed to create Vulkan instance!" << std::endl;
                close();
                return false;
            }

            // 加载实例相关函数
            loadInstanceFunctions(instance_);

            initialized_ = true;
            return true;
        }

        bool
        VulkanSystem::checkValidationLayerSupport() noexcept
        {
            uint32_t layerCount;
            vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

            std::vector<VkLayerProperties> availableLayers(layerCount);
            vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

            std::vector<const char*> validationLayers = {
                "VK_LAYER_KHRONOS_validation"
            };

            for (const char* layerName : validationLayers)
            {
                bool layerFound = false;

                for (const auto& layerProperties : availableLayers)
                {
                    if (strcmp(layerName, layerProperties.layerName) == 0)
                    {
                        layerFound = true;
                        break;
                    }
                }

                if (!layerFound)
                    return false;
            }

            return true;
        }

        std::vector<const char*>
        VulkanSystem::getValidationLayers() noexcept
        {
            return {
                "VK_LAYER_KHRONOS_validation"
            };
        }

        std::vector<const char*>
        VulkanSystem::getRequiredExtensions(bool enableValidationLayers) noexcept
        {
            return VulkanHelper::getRequiredExtensions(enableValidationLayers);
        }

        void
        VulkanSystem::close() noexcept
        {
            if (instance_)
            {
                if (vkDestroyInstance)
                {
                    vkDestroyInstance(instance_, nullptr);
                }
                instance_ = VK_NULL_HANDLE;
            }
            initialized_ = false;
        }

        VkInstance
        VulkanSystem::getInstance() const noexcept
        {
            return instance_;
        }

        bool
        VulkanSystem::isInitialized() const noexcept
        {
            return initialized_;
        }
    }
}
