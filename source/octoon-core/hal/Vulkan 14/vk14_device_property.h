#ifndef OCTOON_VK14_DEVICE_PROPERTY_H_
#define OCTOON_VK14_DEVICE_PROPERTY_H_

#include "../Vulkan Common/vk_device_property.h"

namespace octoon
{
	namespace hal
	{
		class VK14DeviceProperty final : public VKDeviceProperty
		{
			OctoonDeclareSubClass(VK14DeviceProperty, VKDeviceProperty)
		public:
			VK14DeviceProperty() noexcept;
			~VK14DeviceProperty() noexcept;

		private:
			bool initDeviceProperties(VkPhysicalDevice physicalDevice) noexcept override;

		private:
			VK14DeviceProperty(const VK14DeviceProperty&) = delete;
			VK14DeviceProperty& operator=(const VK14DeviceProperty&) = delete;
		};
	}
}

#endif