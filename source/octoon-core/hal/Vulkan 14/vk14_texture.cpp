#include "vk14_texture.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14Texture, GraphicsTexture, "VK14Texture")

		VK14Texture::VK14Texture() noexcept
			: _device(VK_NULL_HANDLE)
			, _image(VK_NULL_HANDLE)
			, _imageView(VK_NULL_HANDLE)
			, _imageMemory(VK_NULL_HANDLE)
		{
		}

		VK14Texture::~VK14Texture() noexcept
		{
			this->close();
		}

		bool
		VK14Texture::setup(const GraphicsTextureDesc& desc) noexcept
		{
			_desc = desc;
			// TODO: Create image, image view and allocate memory
			return true;
		}

		void
		VK14Texture::close() noexcept
		{
			// TODO: Cleanup Vulkan resources
		}

		bool
		VK14Texture::map(std::uint32_t x, std::uint32_t y, std::uint32_t w, std::uint32_t h, std::uint32_t mipLevel, void** data) noexcept
		{
			// TODO: Map texture memory
			return false;
		}

		void
		VK14Texture::unmap() noexcept
		{
			// TODO: Unmap texture memory
		}

		const std::uint64_t
		VK14Texture::handle() const noexcept
		{
			return reinterpret_cast<std::uint64_t>(_image);
		}

		const GraphicsTextureDesc&
		VK14Texture::getTextureDesc() const noexcept
		{
			return _desc;
		}

		VkImage
		VK14Texture::getImage() const noexcept
		{
			return _image;
		}

		VkImageView
		VK14Texture::getImageView() const noexcept
		{
			return _imageView;
		}

		VkDeviceMemory
		VK14Texture::getImageMemory() const noexcept
		{
			return _imageMemory;
		}

		void
		VK14Texture::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14Texture::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}

		bool
		VK14Texture::createImage() noexcept
		{
			// TODO: Create VkImage
			return true;
		}

		bool
		VK14Texture::createImageView() noexcept
		{
			// TODO: Create VkImageView
			return true;
		}

		bool
		VK14Texture::allocateMemory() noexcept
		{
			// TODO: Allocate device memory for image
			return true;
		}
	}
}