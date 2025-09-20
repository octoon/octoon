#include "vk_swapchain.h"
#include "../Vulkan 14/vk14_device.h"
#include "../Vulkan 14/vk14_system.h"
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#include <vulkan/vulkan_win32.h>
#endif

namespace octoon
{
    namespace hal
    {
        OctoonImplementSubClass(VulkanSwapchain, GraphicsSwapchain, "VulkanSwapchain")

        VulkanSwapchain::VulkanSwapchain() noexcept
            : swapchain_(VK_NULL_HANDLE)
            , surface_(VK_NULL_HANDLE)
            , needsRecreation_(false)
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

            // 首先创建Surface
            if (!createSurface())
            {
                std::cerr << "Failed to create Vulkan surface!" << std::endl;
                return false;
            }

            VkDevice logicalDevice = vk14Device->getDevice();
            VkPhysicalDevice physicalDevice = vk14Device->getPhysicalDevice();

            // 查询Surface能力
            VkSurfaceCapabilitiesKHR surfaceCapabilities;
            vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface_, &surfaceCapabilities);

            // 查询Surface格式
            uint32_t formatCount;
            vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface_, &formatCount, nullptr);
            std::vector<VkSurfaceFormatKHR> availableFormats(formatCount);
            vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface_, &formatCount, availableFormats.data());

            // 查询呈现模式
            uint32_t presentModeCount;
            vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface_, &presentModeCount, nullptr);
            std::vector<VkPresentModeKHR> availablePresentModes(presentModeCount);
            vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface_, &presentModeCount, availablePresentModes.data());

            // 选择最佳表面格式
            VkSurfaceFormatKHR surfaceFormat = availableFormats[0];
            for (const auto& format : availableFormats) {
                if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                    surfaceFormat = format;
                    break;
                }
            }

            // 选择最佳呈现模式
            VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR; // 默认垂直同步
            for (const auto& mode : availablePresentModes) {
                if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
                    presentMode = mode;
                    break;
                }
            }

            // 选择交换链范围
            VkExtent2D extent;
            if (surfaceCapabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
                extent = surfaceCapabilities.currentExtent;
            } else {
                extent.width = std::max(surfaceCapabilities.minImageExtent.width,
                                       std::min(surfaceCapabilities.maxImageExtent.width, desc_.getWidth()));
                extent.height = std::max(surfaceCapabilities.minImageExtent.height,
                                        std::min(surfaceCapabilities.maxImageExtent.height, desc_.getHeight()));
            }

            // 选择图像数量
            uint32_t imageCount = desc_.getImageNums();
            if (imageCount < surfaceCapabilities.minImageCount) {
                imageCount = surfaceCapabilities.minImageCount;
            }
            if (surfaceCapabilities.maxImageCount > 0 && imageCount > surfaceCapabilities.maxImageCount) {
                imageCount = surfaceCapabilities.maxImageCount;
            }

            // 创建交换链
            VkSwapchainCreateInfoKHR createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
            createInfo.surface = surface_;
            createInfo.minImageCount = imageCount;
            createInfo.imageFormat = surfaceFormat.format;
            createInfo.imageColorSpace = surfaceFormat.colorSpace;
            createInfo.imageExtent = extent;
            createInfo.imageArrayLayers = 1;
            createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

            uint32_t queueFamilyIndices[] = {vk14Device->getGraphicsQueueFamily(), vk14Device->getPresentQueueFamily()};

            if (vk14Device->getGraphicsQueueFamily() != vk14Device->getPresentQueueFamily()) {
                createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
                createInfo.queueFamilyIndexCount = 2;
                createInfo.pQueueFamilyIndices = queueFamilyIndices;
            } else {
                createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
                createInfo.queueFamilyIndexCount = 0;
                createInfo.pQueueFamilyIndices = nullptr;
            }

            createInfo.preTransform = surfaceCapabilities.currentTransform;
            createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
            createInfo.presentMode = presentMode;
            createInfo.clipped = VK_TRUE;
            createInfo.oldSwapchain = VK_NULL_HANDLE;

            if (vkCreateSwapchainKHR(logicalDevice, &createInfo, nullptr, &swapchain_) != VK_SUCCESS) {
                std::cerr << "Failed to create swap chain!" << std::endl;
                return false;
            }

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

            destroySurface();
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

        VkSurfaceKHR
        VulkanSwapchain::getSurface() const noexcept
        {
            return surface_;
        }

        bool
        VulkanSwapchain::createSurface() noexcept
        {
            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            // 获取Vulkan实例 - 需要从VulkanSystem获取
            auto vkSystem = VulkanSystem::instance();
            if (!vkSystem)
                return false;

            VkInstance instance = vkSystem->getInstance();
            WindHandle windowHandle = desc_.getWindHandle();

            if (!windowHandle)
            {
                std::cerr << "Invalid window handle!" << std::endl;
                return false;
            }

#ifdef _WIN32
            // Windows平台使用Win32Surface
            VkWin32SurfaceCreateInfoKHR createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
            createInfo.hwnd = static_cast<HWND>(windowHandle);
            createInfo.hinstance = GetModuleHandle(nullptr);

            if (vkCreateWin32SurfaceKHR(instance, &createInfo, nullptr, &surface_) != VK_SUCCESS)
            {
                std::cerr << "Failed to create Win32 surface!" << std::endl;
                return false;
            }
#else
            std::cerr << "Surface creation not implemented for this platform!" << std::endl;
            return false;
#endif

            return true;
        }

        void
        VulkanSwapchain::destroySurface() noexcept
        {
            if (surface_)
            {
                auto device = device_.lock();
                if (device)
                {
                    auto vk14Device = device->downcast_pointer<VK14Device>();
                    if (vk14Device)
                    {
                        auto vkSystem = VulkanSystem::instance();
                        if (vkSystem)
                        {
                            VkInstance instance = vkSystem->getInstance();
                            vkDestroySurfaceKHR(instance, surface_, nullptr);
                        }
                    }
                }
                surface_ = VK_NULL_HANDLE;
            }
        }

        bool
        VulkanSwapchain::acquireNextImage(uint32_t& imageIndex) noexcept
        {
            if (swapchain_ == VK_NULL_HANDLE)
                return false;

            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            VkResult result = vkAcquireNextImageKHR(
                vk14Device->getDevice(),
                swapchain_,
                UINT64_MAX,  // 无限超时
                VK_NULL_HANDLE,  // 信号量
                VK_NULL_HANDLE,  // 栅栏
                &imageIndex
            );

            if (result == VK_ERROR_OUT_OF_DATE_KHR)
            {
                needsRecreation_ = true;
                return false;
            }
            else if (result == VK_SUBOPTIMAL_KHR)
            {
                needsRecreation_ = true;
                // 继续使用当前交换链，但标记需要重建
            }
            else if (result != VK_SUCCESS)
            {
                std::cerr << "Failed to acquire next image: " << result << std::endl;
                return false;
            }

            return true;
        }

        bool
        VulkanSwapchain::presentImage(uint32_t imageIndex) noexcept
        {
            if (swapchain_ == VK_NULL_HANDLE)
                return false;

            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            VkPresentInfoKHR presentInfo = {};
            presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            presentInfo.waitSemaphoreCount = 0;
            presentInfo.pWaitSemaphores = nullptr;
            presentInfo.swapchainCount = 1;
            presentInfo.pSwapchains = &swapchain_;
            presentInfo.pImageIndices = &imageIndex;
            presentInfo.pResults = nullptr;

            VkQueue presentQueue = vk14Device->getPresentQueue();
            VkResult result = vkQueuePresentKHR(presentQueue, &presentInfo);

            if (result == VK_ERROR_OUT_OF_DATE_KHR)
            {
                needsRecreation_ = true;
                return false;
            }
            else if (result == VK_SUBOPTIMAL_KHR)
            {
                needsRecreation_ = true;
                // 继续处理，但标记需要重建
            }
            else if (result != VK_SUCCESS)
            {
                std::cerr << "Failed to present image: " << result << std::endl;
                return false;
            }

            return true;
        }

        bool
        VulkanSwapchain::needsRecreation() const noexcept
        {
            return needsRecreation_;
        }

        bool
        VulkanSwapchain::recreateSwapchain() noexcept
        {
            if (!needsRecreation_)
                return true;

            // 等待设备空闲
            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            vkDeviceWaitIdle(vk14Device->getDevice());

            // 销毁当前交换链
            if (swapchain_ != VK_NULL_HANDLE)
            {
                vkDestroySwapchainKHR(vk14Device->getDevice(), swapchain_, nullptr);
                swapchain_ = VK_NULL_HANDLE;
            }

            // 重新创建交换链
            bool result = this->setup(desc_);
            if (result)
            {
                needsRecreation_ = false;
            }

            return result;
        }
    }
}