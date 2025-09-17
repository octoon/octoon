#include "vk14_system.h"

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
            if (initialized_)
                return true;

            enableValidationLayers_ = enableValidationLayers;
            validationLayers_ = getValidationLayers();
            requiredExtensions_ = getRequiredExtensions(enableValidationLayers_);

            if (enableValidationLayers_ && !checkValidationLayerSupport())
                return false;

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
                close();
                return false;
            }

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
                vkDestroyInstance(instance_, nullptr);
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
