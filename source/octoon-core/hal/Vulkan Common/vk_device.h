#ifndef OCTOON_VK_DEVICE_H_
#define OCTOON_VK_DEVICE_H_

#include <octoon/hal/graphics_device.h>
#include "vk_basic.h"

namespace octoon
{
    namespace hal
    {
        class VulkanDevice final : public GraphicsDevice
        {
            OctoonDeclareSubClass(VulkanDevice, GraphicsDevice)
        public:
            VulkanDevice() noexcept;
            ~VulkanDevice() noexcept;

            std::shared_ptr<GraphicsSwapchain> createSwapchain(const GraphicsSwapchainDesc& desc) noexcept override;

            VkDevice getDevice() const noexcept;
            VkPhysicalDevice getPhysicalDevice() const noexcept;

        private:
            bool setup(const GraphicsDeviceDesc& desc) noexcept;
            void close() noexcept;

        private:
            VulkanDevice(const VulkanDevice&) = delete;
            VulkanDevice& operator=(const VulkanDevice&) = delete;

        private:
            VkDevice device_;
            VkPhysicalDevice physicalDevice_;
        };
    }
}

#endif