#ifndef OCTOON_VK14_TEXTURE_H_
#define OCTOON_VK14_TEXTURE_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_texture.h>

namespace octoon
{
	namespace hal
	{
		class VK14Texture final : public GraphicsTexture
		{
			OctoonDeclareSubClass(VK14Texture, GraphicsTexture)
		public:
			VK14Texture() noexcept;
			~VK14Texture() noexcept;

			bool setup(const GraphicsTextureDesc& desc) noexcept;
			void close() noexcept;

			bool map(std::uint32_t x, std::uint32_t y, std::uint32_t w, std::uint32_t h, std::uint32_t mipLevel, void** data) noexcept override;
			void unmap() noexcept override;

			const std::uint64_t handle() const noexcept override;
			const GraphicsTextureDesc& getTextureDesc() const noexcept override;

			VkImage getImage() const noexcept;
			VkImageView getImageView() const noexcept;
			VkDeviceMemory getImageMemory() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			bool createImage() noexcept;
			bool createImageView() noexcept;
			bool allocateMemory() noexcept;

		private:
			VK14Texture(const VK14Texture&) = delete;
			VK14Texture& operator=(const VK14Texture&) = delete;

		private:
			VkDevice _device;
			VkImage _image;
			VkImageView _imageView;
			VkDeviceMemory _imageMemory;
			GraphicsTextureDesc _desc;
			GraphicsDeviceWeakPtr _deviceRef;
		};
	}
}

#endif