#include "vk14_graphics_data.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14GraphicsData, GraphicsData, "VK14GraphicsData")

		VK14GraphicsData::VK14GraphicsData() noexcept
			: _device(VK_NULL_HANDLE)
			, _buffer(VK_NULL_HANDLE)
			, _bufferMemory(VK_NULL_HANDLE)
			, _mappedData(nullptr)
		{
		}

		VK14GraphicsData::~VK14GraphicsData() noexcept
		{
			this->close();
		}

		bool
		VK14GraphicsData::setup(const GraphicsDataDesc& desc) noexcept
		{
			_desc = desc;
			// TODO: Create buffer and allocate memory
			return true;
		}

		void
		VK14GraphicsData::close() noexcept
		{
			// TODO: Cleanup Vulkan resources
		}

		bool
		VK14GraphicsData::map(std::ptrdiff_t offset, std::ptrdiff_t count, void** data) noexcept
		{
			// TODO: Map buffer memory
			return false;
		}

		void
		VK14GraphicsData::unmap() noexcept
		{
			// TODO: Unmap buffer memory
		}

		const GraphicsDataDesc&
		VK14GraphicsData::getDataDesc() const noexcept
		{
			return _desc;
		}

		VkBuffer
		VK14GraphicsData::getBuffer() const noexcept
		{
			return _buffer;
		}

		VkDeviceMemory
		VK14GraphicsData::getBufferMemory() const noexcept
		{
			return _bufferMemory;
		}

		void
		VK14GraphicsData::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14GraphicsData::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}
	}
}