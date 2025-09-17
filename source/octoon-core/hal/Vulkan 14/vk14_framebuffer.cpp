#include "vk14_framebuffer.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14FramebufferLayout, GraphicsFramebufferLayout, "VK14FramebufferLayout")

		VK14FramebufferLayout::VK14FramebufferLayout() noexcept
			: _device(VK_NULL_HANDLE)
			, _renderPass(VK_NULL_HANDLE)
		{
		}

		VK14FramebufferLayout::~VK14FramebufferLayout() noexcept
		{
			this->close();
		}

		bool
		VK14FramebufferLayout::setup(const GraphicsFramebufferLayoutDesc& desc) noexcept
		{
			_desc = desc;
			return true;
		}

		void
		VK14FramebufferLayout::close() noexcept
		{
			if (_renderPass != VK_NULL_HANDLE)
			{
				vkDestroyRenderPass(_device, _renderPass, nullptr);
				_renderPass = VK_NULL_HANDLE;
			}
		}

		const GraphicsFramebufferLayoutDesc&
		VK14FramebufferLayout::getFramebufferLayoutDesc() const noexcept
		{
			return _desc;
		}

		VkRenderPass
		VK14FramebufferLayout::getRenderPass() const noexcept
		{
			return _renderPass;
		}

		void
		VK14FramebufferLayout::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14FramebufferLayout::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}

		OctoonImplementSubClass(VK14Framebuffer, GraphicsFramebuffer, "VK14Framebuffer")

		VK14Framebuffer::VK14Framebuffer() noexcept
			: _device(VK_NULL_HANDLE)
			, _framebuffer(VK_NULL_HANDLE)
		{
		}

		VK14Framebuffer::~VK14Framebuffer() noexcept
		{
			this->close();
		}

		bool
		VK14Framebuffer::setup(const GraphicsFramebufferDesc& desc) noexcept
		{
			_desc = desc;
			return true;
		}

		void
		VK14Framebuffer::close() noexcept
		{
			if (_framebuffer != VK_NULL_HANDLE)
			{
				vkDestroyFramebuffer(_device, _framebuffer, nullptr);
				_framebuffer = VK_NULL_HANDLE;
			}
		}

		const std::uint64_t
		VK14Framebuffer::handle() const noexcept
		{
			return reinterpret_cast<std::uint64_t>(_framebuffer);
		}

		std::uint32_t
		VK14Framebuffer::getFramebufferWidth() const noexcept
		{
			return _desc.getWidth();
		}

		std::uint32_t
		VK14Framebuffer::getFramebufferHeight() const noexcept
		{
			return _desc.getHeight();
		}

		const GraphicsFramebufferDesc&
		VK14Framebuffer::getFramebufferDesc() const noexcept
		{
			return _desc;
		}

		VkFramebuffer
		VK14Framebuffer::getFramebuffer() const noexcept
		{
			return _framebuffer;
		}

		void
		VK14Framebuffer::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14Framebuffer::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}
	}
}