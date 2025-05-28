#ifndef OCTOON_VK_SWAPCHAIN_H_
#define OCTOON_VK_SWAPCHAIN_H_

#include <octoon/hal/graphics_swapchain.h>
#include "vk_basic.h"

namespace octoon
{
    namespace hal
    {
        class VulkanSwapchain final : public GraphicsSwapchain
        {
            OctoonDeclareSubClass(VulkanSwapchain, GraphicsSwapchain)
        public:
            VulkanSwapchain() noexcept;
            ~VulkanSwapchain() noexcept;

            bool setup(const GraphicsSwapchainDesc& desc) noexcept override;
            void close() noexcept override;

            VkSwapchainKHR getSwapchain() const noexcept;

        private:
            VulkanSwapchain(const VulkanSwapchain&) noexcept = delete;
            VulkanSwapchain& operator=(const VulkanSwapchain&) noexcept = delete;

        private:
            VkSwapchainKHR swapchain_;
        };
    }
}

#endif