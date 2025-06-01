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

#endif#ifndef OCTOON_VULKAN_SWAPCHAIN_H_
#define OCTOON_VULKAN_SWAPCHAIN_H_

#include <octoon/hal/vulkan/vk_basic.h>

namespace octoon
{
	namespace hal
	{
		class VulkanSwapchain final
		{
		public:
			VulkanSwapchain() noexcept;
			~VulkanSwapchain() noexcept;

			bool setup(const GraphicsSwapchainDesc& desc, const VulkanDevice& device) noexcept;
			void close() noexcept;

			VkSwapchainKHR getSwapchain() const noexcept;
			VkFormat getSwapchainFormat() const noexcept;
			VkExtent2D getSwapchainExtent() const noexcept;

		private:
			bool setupSurface() noexcept;
			bool setupSwapchain() noexcept;
			bool setupImageViews() noexcept;

		private:
			VulkanSwapchain(const VulkanSwapchain&) = delete;
			VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;

		private:
			VkSwapchainKHR _swapchain;
			VkSurfaceKHR _surface;
			VkFormat _format;
			VkExtent2D _extent;
			std::vector<VkImage> _images;
			std::vector<VkImageView> _imageViews;
			const VulkanDevice* _device;
		};
	}
}

#endif
