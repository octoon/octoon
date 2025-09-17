#include "vk_swapchain.h"
#include "../Vulkan 14/vk14_device.h"

namespace octoon
{
    namespace hal
    {
        OctoonImplementSubClass(VulkanSwapchain, GraphicsSwapchain, "VulkanSwapchain")

        VulkanSwapchain::VulkanSwapchain() noexcept
            : swapchain_(VK_NULL_HANDLE)
        {
        }

        VulkanSwapchain::~VulkanSwapchain() noexcept
        {
            this->close();
        }

        bool
        VulkanSwapchain::setup(const GraphicsSwapchainDesc& desc) noexcept
        {
            desc_ = desc;
            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            return true;
        }

        void
        VulkanSwapchain::close() noexcept
        {
            if (swapchain_)
            {
                auto device = device_.lock();
                if (device)
                {
                    auto vk14Device = device->downcast_pointer<VK14Device>();
                    if (vk14Device)
                        vkDestroySwapchainKHR(vk14Device->getDevice(), swapchain_, nullptr);
                }
                swapchain_ = VK_NULL_HANDLE;
            }
        }

        void
        VulkanSwapchain::setSwapInterval(GraphicsSwapInterval interval) noexcept
        {
            desc_.setSwapInterval(interval);
        }

        GraphicsSwapInterval
        VulkanSwapchain::getSwapInterval() const noexcept
        {
            return desc_.getSwapInterval();
        }

        void
        VulkanSwapchain::setWindowResolution(std::uint32_t w, std::uint32_t h) noexcept
        {
            desc_.setWidth(w);
            desc_.setHeight(h);
        }

        void
        VulkanSwapchain::getWindowResolution(std::uint32_t& w, std::uint32_t& h) const noexcept
        {
            w = desc_.getWidth();
            h = desc_.getHeight();
        }

        const GraphicsSwapchainDesc&
        VulkanSwapchain::getGraphicsSwapchainDesc() const noexcept
        {
            return desc_;
        }

        void
        VulkanSwapchain::setDevice(const GraphicsDevicePtr& device) noexcept
        {
            device_ = device;
        }

        GraphicsDevicePtr
        VulkanSwapchain::getDevice() const noexcept
        {
            return device_.lock();
        }

        VkSwapchainKHR
        VulkanSwapchain::getSwapchain() const noexcept
        {
            return swapchain_;
        }
    }
}