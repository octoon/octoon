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

            bool open() noexcept;
            void close() noexcept;

            VkInstance getInstance() const noexcept;
            bool isInitialized() const noexcept;

        private:
            VulkanSystem(const VulkanSystem&) = delete;
            VulkanSystem& operator=(const VulkanSystem&) = delete;

        private:
            VkInstance instance_;
            bool initialized_;
        };
    }
}

#endif#ifndef OCTOON_VK_SYSTEM_H_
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

            bool open() noexcept;
            void close() noexcept;

            VkInstance getInstance() const noexcept;
            bool isInitialized() const noexcept;

        private:
            VulkanSystem(const VulkanSystem&) = delete;
            VulkanSystem& operator=(const VulkanSystem&) = delete;

        private:
            VkInstance instance_;
            bool initialized_;
        };
    }
}

#endif
