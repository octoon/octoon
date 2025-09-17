#ifndef OCTOON_VK_DEVICE_PROPERTY_H_
#define OCTOON_VK_DEVICE_PROPERTY_H_

#include "vk_basic.h"
#include <octoon/hal/graphics_device_property.h>

namespace octoon
{
	namespace hal
	{
		class VKDeviceProperty : public GraphicsDeviceProperty
		{
		public:
			VKDeviceProperty() noexcept;
			~VKDeviceProperty() noexcept;

			bool setup(VkPhysicalDevice physicalDevice) noexcept;
			void close() noexcept;

			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept;

			const SystemInfo& getSystemInfo() const noexcept override;

		protected:
			virtual bool initDeviceProperties(VkPhysicalDevice physicalDevice) noexcept = 0;

		protected:
			SystemInfo _systemInfo;
			GraphicsDeviceWeakPtr _device;
		};
	}
}

#endif