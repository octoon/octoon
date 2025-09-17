#ifndef OCTOON_VK14_GRAPHICS_DATA_H_
#define OCTOON_VK14_GRAPHICS_DATA_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_data.h>

namespace octoon
{
	namespace hal
	{
		class VK14GraphicsData final : public GraphicsData
		{
			OctoonDeclareSubClass(VK14GraphicsData, GraphicsData)
		public:
			VK14GraphicsData() noexcept;
			~VK14GraphicsData() noexcept;

			bool setup(const GraphicsDataDesc& desc) noexcept;
			void close() noexcept;

			bool map(std::ptrdiff_t offset, std::ptrdiff_t count, void** data) noexcept override;
			void unmap() noexcept override;

			const GraphicsDataDesc& getDataDesc() const noexcept override;

			VkBuffer getBuffer() const noexcept;
			VkDeviceMemory getBufferMemory() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VK14GraphicsData(const VK14GraphicsData&) = delete;
			VK14GraphicsData& operator=(const VK14GraphicsData&) = delete;

		private:
			VkDevice _device;
			VkBuffer _buffer;
			VkDeviceMemory _bufferMemory;
			GraphicsDataDesc _desc;
			void* _mappedData;
			GraphicsDeviceWeakPtr _deviceRef;
		};
	}
}

#endif