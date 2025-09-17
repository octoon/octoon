#include "vk_device_property.h"

namespace octoon
{
	namespace hal
	{
		VKDeviceProperty::VKDeviceProperty() noexcept
		{
		}

		VKDeviceProperty::~VKDeviceProperty() noexcept
		{
		}

		bool
		VKDeviceProperty::setup(VkPhysicalDevice physicalDevice) noexcept
		{
			if (!this->initDeviceProperties(physicalDevice))
				return false;

			return true;
		}

		void
		VKDeviceProperty::close() noexcept
		{
		}

		void
		VKDeviceProperty::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_device = device;
		}

		GraphicsDevicePtr
		VKDeviceProperty::getDevice() const noexcept
		{
			return _device.lock();
		}

		const SystemInfo&
		VKDeviceProperty::getSystemInfo() const noexcept
		{
			return _systemInfo;
		}
	}
}