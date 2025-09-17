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

            bool setup(const GraphicsSwapchainDesc& desc) noexcept;
            void close() noexcept;

            void setSwapInterval(GraphicsSwapInterval interval) noexcept override;
            GraphicsSwapInterval getSwapInterval() const noexcept override;

            void setWindowResolution(std::uint32_t w, std::uint32_t h) noexcept override;
            void getWindowResolution(std::uint32_t& w, std::uint32_t& h) const noexcept override;

            const GraphicsSwapchainDesc& getGraphicsSwapchainDesc() const noexcept override;

            void setDevice(const GraphicsDevicePtr& device) noexcept;
            GraphicsDevicePtr getDevice() const noexcept override;

            VkSwapchainKHR getSwapchain() const noexcept;

        private:
            VulkanSwapchain(const VulkanSwapchain&) noexcept = delete;
            VulkanSwapchain& operator=(const VulkanSwapchain&) noexcept = delete;

        private:
            VkSwapchainKHR swapchain_;
            GraphicsSwapchainDesc desc_;
            GraphicsDeviceWeakPtr device_;
        };
    }
}

#endif