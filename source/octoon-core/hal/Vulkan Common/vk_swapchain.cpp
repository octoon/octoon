#include "vk_swapchain.h"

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
            auto device = this->getDevice()->downcast_pointer<VulkanDevice>();
            if (!device)
                return false;

            return true;
        }

        void
        VulkanSwapchain::close() noexcept
        {
            if (swapchain_)
            {
                auto device = this->getDevice()->downcast_pointer<VulkanDevice>();
                if (device)
                    vkDestroySwapchainKHR(device->getDevice(), swapchain_, nullptr);
                swapchain_ = VK_NULL_HANDLE;
            }
        }

        VkSwapchainKHR
        VulkanSwapchain::getSwapchain() const noexcept
        {
            return swapchain_;
        }
    }
}