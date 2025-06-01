// source/octoon-core/hal/Vulkan/vk_system.h
#ifndef OCTOON_VK_SYSTEM_H_
#define OCTOON_VK_SYSTEM_H_

#include <octoon/runtime/singleton.h>
#include <vulkan/vulkan.h>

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

            const std::vector<const char*>& getValidationLayers() const noexcept;
            const std::vector<const char*>& getRequiredExtensions() const noexcept;

        private:
            bool checkValidationLayerSupport() const noexcept;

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
