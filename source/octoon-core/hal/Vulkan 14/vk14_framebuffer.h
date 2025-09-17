#ifndef OCTOON_VK14_FRAMEBUFFER_H_
#define OCTOON_VK14_FRAMEBUFFER_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_framebuffer.h>

namespace octoon
{
	namespace hal
	{
		class VK14FramebufferLayout final : public GraphicsFramebufferLayout
		{
			OctoonDeclareSubClass(VK14FramebufferLayout, GraphicsFramebufferLayout)
		public:
			VK14FramebufferLayout() noexcept;
			~VK14FramebufferLayout() noexcept;

			bool setup(const GraphicsFramebufferLayoutDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsFramebufferLayoutDesc& getFramebufferLayoutDesc() const noexcept override;

			VkRenderPass getRenderPass() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VK14FramebufferLayout(const VK14FramebufferLayout&) = delete;
			VK14FramebufferLayout& operator=(const VK14FramebufferLayout&) = delete;

		private:
			VkDevice _device;
			VkRenderPass _renderPass;
			GraphicsFramebufferLayoutDesc _desc;
			GraphicsDeviceWeakPtr _deviceRef;
		};

		class VK14Framebuffer final : public GraphicsFramebuffer
		{
			OctoonDeclareSubClass(VK14Framebuffer, GraphicsFramebuffer)
		public:
			VK14Framebuffer() noexcept;
			~VK14Framebuffer() noexcept;

			bool setup(const GraphicsFramebufferDesc& desc) noexcept;
			void close() noexcept;

			const std::uint64_t handle() const noexcept override;
			std::uint32_t getFramebufferWidth() const noexcept;
			std::uint32_t getFramebufferHeight() const noexcept;

			const GraphicsFramebufferDesc& getFramebufferDesc() const noexcept override;

			VkFramebuffer getFramebuffer() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VK14Framebuffer(const VK14Framebuffer&) = delete;
			VK14Framebuffer& operator=(const VK14Framebuffer&) = delete;

		private:
			VkDevice _device;
			VkFramebuffer _framebuffer;
			GraphicsFramebufferDesc _desc;
			GraphicsDeviceWeakPtr _deviceRef;
		};
	}
}

#endif