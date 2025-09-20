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
            VkSurfaceKHR getSurface() const noexcept;

            // 图像获取和呈现
            bool acquireNextImage(uint32_t& imageIndex) noexcept;
            bool presentImage(uint32_t imageIndex) noexcept;

            // 交换链重建
            bool needsRecreation() const noexcept;
            bool recreateSwapchain() noexcept;

        private:
            bool createSurface() noexcept;
            void destroySurface() noexcept;

        private:
            VulkanSwapchain(const VulkanSwapchain&) noexcept = delete;
            VulkanSwapchain& operator=(const VulkanSwapchain&) noexcept = delete;

        private:
            VkSwapchainKHR swapchain_;
            VkSurfaceKHR surface_;
            GraphicsSwapchainDesc desc_;
            GraphicsDeviceWeakPtr device_;
            bool needsRecreation_;
        };
    }
}

#endif