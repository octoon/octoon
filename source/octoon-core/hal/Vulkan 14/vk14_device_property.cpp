#include "vk14_device_property.h"
#include <octoon/runtime/except.h>

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14DeviceProperty, VKDeviceProperty, "VK14DeviceProperty")

		VK14DeviceProperty::VK14DeviceProperty() noexcept
		{
		}

		VK14DeviceProperty::~VK14DeviceProperty() noexcept
		{
		}

		bool VK14DeviceProperty::initDeviceProperties(VkPhysicalDevice physicalDevice) noexcept
		{
			// TODO: 查询物理设备属性和特性
			// VkPhysicalDeviceProperties deviceProperties;
			// vkGetPhysicalDeviceProperties(physicalDevice, &deviceProperties);

			// 设置系统信息
			_systemInfo.graphicsDeviceName = "Vulkan 1.4 Device";
			_systemInfo.graphicsDeviceVendor = "Unknown";
			_systemInfo.graphicsDeviceVersion = "1.4.0";

			return true;
		}
	}
}