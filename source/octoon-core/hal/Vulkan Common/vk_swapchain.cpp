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
            , imageAvailableSemaphore_(VK_NULL_HANDLE)
            , renderFinishedSemaphore_(VK_NULL_HANDLE)
            , needsRecreation_(false)
            , imageFormat_(VK_FORMAT_UNDEFINED)
            , imageExtent_{0, 0}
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

            // 保存格式和大小信息
            imageFormat_ = surfaceFormat.format;
            imageExtent_ = extent;

            // 获取交换链图像
            uint32_t swapchainImageCount;
            vkGetSwapchainImagesKHR(logicalDevice, swapchain_, &swapchainImageCount, nullptr);
            swapchainImages_.resize(swapchainImageCount);
            vkGetSwapchainImagesKHR(logicalDevice, swapchain_, &swapchainImageCount, swapchainImages_.data());

            // 创建图像视图
            swapchainImageViews_.resize(swapchainImages_.size());
            for (size_t i = 0; i < swapchainImages_.size(); i++) {
                VkImageViewCreateInfo viewInfo = {};
                viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
                viewInfo.image = swapchainImages_[i];
                viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
                viewInfo.format = imageFormat_;
                viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                viewInfo.subresourceRange.baseMipLevel = 0;
                viewInfo.subresourceRange.levelCount = 1;
                viewInfo.subresourceRange.baseArrayLayer = 0;
                viewInfo.subresourceRange.layerCount = 1;

                if (vkCreateImageView(logicalDevice, &viewInfo, nullptr, &swapchainImageViews_[i]) != VK_SUCCESS) {
                    std::cerr << "Failed to create image view!" << std::endl;
                    return false;
                }
            }

            // 创建信号量用于同步
            VkSemaphoreCreateInfo semaphoreInfo = {};
            semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

            if (vkCreateSemaphore(logicalDevice, &semaphoreInfo, nullptr, &imageAvailableSemaphore_) != VK_SUCCESS ||
                vkCreateSemaphore(logicalDevice, &semaphoreInfo, nullptr, &renderFinishedSemaphore_) != VK_SUCCESS) {
                std::cerr << "Failed to create semaphores!" << std::endl;
                return false;
            }

            return true;
        }

        void
        VulkanSwapchain::close() noexcept
        {
            auto device = device_.lock();
            if (device)
            {
                auto vk14Device = device->downcast_pointer<VK14Device>();
                if (vk14Device)
                {
                    VkDevice logicalDevice = vk14Device->getDevice();

                    // 等待设备完成所有操作
                    vkDeviceWaitIdle(logicalDevice);

                    // 清理framebuffers
                    destroyFramebuffers();

                    // 清理图像视图
                    for (auto& imageView : swapchainImageViews_) {
                        vkDestroyImageView(logicalDevice, imageView, nullptr);
                    }
                    swapchainImageViews_.clear();
                    swapchainImages_.clear();

                    // 清理信号量
                    if (imageAvailableSemaphore_ != VK_NULL_HANDLE)
                    {
                        vkDestroySemaphore(logicalDevice, imageAvailableSemaphore_, nullptr);
                        imageAvailableSemaphore_ = VK_NULL_HANDLE;
                    }
                    if (renderFinishedSemaphore_ != VK_NULL_HANDLE)
                    {
                        vkDestroySemaphore(logicalDevice, renderFinishedSemaphore_, nullptr);
                        renderFinishedSemaphore_ = VK_NULL_HANDLE;
                    }

                    // 清理交换链
                    if (swapchain_ != VK_NULL_HANDLE)
                    {
                        vkDestroySwapchainKHR(logicalDevice, swapchain_, nullptr);
                        swapchain_ = VK_NULL_HANDLE;
                    }
                }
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

        VkSemaphore
        VulkanSwapchain::getImageAvailableSemaphore() const noexcept
        {
            return imageAvailableSemaphore_;
        }

        VkSemaphore
        VulkanSwapchain::getRenderFinishedSemaphore() const noexcept
        {
            return renderFinishedSemaphore_;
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
                imageAvailableSemaphore_,  // 图像可用信号量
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

            VkSemaphore waitSemaphores[] = {renderFinishedSemaphore_};

            VkPresentInfoKHR presentInfo = {};
            presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            presentInfo.waitSemaphoreCount = 1;
            presentInfo.pWaitSemaphores = waitSemaphores;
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

        bool
        VulkanSwapchain::createFramebuffers(VkRenderPass renderPass) noexcept
        {
            if (renderPass == VK_NULL_HANDLE || swapchainImageViews_.empty())
                return false;

            auto device = device_.lock();
            if (!device)
                return false;

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
                return false;

            VkDevice logicalDevice = vk14Device->getDevice();

            // 清理之前的framebuffers
            destroyFramebuffers();

            framebuffers_.resize(swapchainImageViews_.size());

            for (size_t i = 0; i < swapchainImageViews_.size(); i++) {
                VkImageView attachments[] = {
                    swapchainImageViews_[i]
                };

                VkFramebufferCreateInfo framebufferInfo = {};
                framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
                framebufferInfo.renderPass = renderPass;
                framebufferInfo.attachmentCount = 1;
                framebufferInfo.pAttachments = attachments;
                framebufferInfo.width = imageExtent_.width;
                framebufferInfo.height = imageExtent_.height;
                framebufferInfo.layers = 1;

                if (vkCreateFramebuffer(logicalDevice, &framebufferInfo, nullptr, &framebuffers_[i]) != VK_SUCCESS) {
                    std::cerr << "Failed to create framebuffer!" << std::endl;
                    return false;
                }
            }

            return true;
        }

        void
        VulkanSwapchain::destroyFramebuffers() noexcept
        {
            auto device = device_.lock();
            if (device)
            {
                auto vk14Device = device->downcast_pointer<VK14Device>();
                if (vk14Device)
                {
                    VkDevice logicalDevice = vk14Device->getDevice();
                    for (auto& framebuffer : framebuffers_) {
                        vkDestroyFramebuffer(logicalDevice, framebuffer, nullptr);
                    }
                }
            }
            framebuffers_.clear();
        }

        VkFramebuffer
        VulkanSwapchain::getFramebuffer(uint32_t imageIndex) const noexcept
        {
            if (imageIndex >= framebuffers_.size())
                return VK_NULL_HANDLE;
            return framebuffers_[imageIndex];
        }

        uint32_t
        VulkanSwapchain::getImageCount() const noexcept
        {
            return static_cast<uint32_t>(swapchainImages_.size());
        }

        VkFormat
        VulkanSwapchain::getImageFormat() const noexcept
        {
            return imageFormat_;
        }

        VkExtent2D
        VulkanSwapchain::getImageExtent() const noexcept
        {
            return imageExtent_;
        }
    }
}