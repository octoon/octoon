#ifndef OCTOON_VK14_SYSTEM_H_
#define OCTOON_VK14_SYSTEM_H_

#include <octoon/runtime/singleton.h>
#include "../Vulkan Common/vk_basic.h"
#include <vector>

namespace octoon
{
    namespace hal
    {
        class VulkanSystem final
        {
            OctoonDeclareSingleton(VulkanSystem)
        public:
            VulkanSystem() noexcept;
            ~VulkanSystem() noexcept;

            bool open(bool enableValidationLayers = false) noexcept;
            void close() noexcept;

            VkInstance getInstance() const noexcept;
            bool isInitialized() const noexcept;

            // Static helper functions
            static bool checkValidationLayerSupport() noexcept;
            static std::vector<const char*> getValidationLayers() noexcept;
            static std::vector<const char*> getRequiredExtensions(bool enableValidationLayers) noexcept;

        private:
            VulkanSystem(const VulkanSystem&) = delete;
            VulkanSystem& operator=(const VulkanSystem&) = delete;

        private:
            VkInstance instance_;
            bool initialized_;
            bool enableValidationLayers_;
            std::vector<const char*> validationLayers_;
            std::vector<const char*> requiredExtensions_;
        };
    }
}

#endif