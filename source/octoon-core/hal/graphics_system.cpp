#include <octoon/hal/graphics_system.h>
#include <octoon/hal/graphics_device.h>

#if defined(OCTOON_FEATURE_HAL_USE_OPENGL20)
#	include "OpenGL 20/gl20_device.h"
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL30)
#	include "OpenGL 30/gl30_device.h"
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL32)
#	include "OpenGL 32/gl32_device.h"
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL33)
#	include "OpenGL 33/gl33_device.h"
#endif
#if defined(OCTOON_FEATURE_HAL_USE_VULKAN14)
#   include "Vulkan 14/vk14_system.h"
#	include "Vulkan 14/vk14_device.h"
#endif

namespace octoon
{
	OctoonImplementSingleton(GraphicsSystem)

	GraphicsSystem::GraphicsSystem() noexcept
	{
	}

	GraphicsSystem::~GraphicsSystem() noexcept
	{
		this->close();
	}

	void
	GraphicsSystem::close() noexcept
	{
		for (auto& it : _devices)
			it.reset();
	}

	GraphicsDevicePtr
	GraphicsSystem::createDevice(const GraphicsDeviceDesc& deviceDesc) noexcept
	{
		GraphicsDeviceType deviceType = deviceDesc.getDeviceType();

#if defined(OCTOON_FEATURE_HAL_USE_OPENGL20)
		if (deviceType == GraphicsDeviceType::OpenGL20)
		{
			auto device = std::make_shared<hal::GL20Device>();
			if (device->setup(deviceDesc))
			{
				_devices.push_back(device);
				return device;
			}

			return nullptr;
		}
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL30)
		if (deviceType == GraphicsDeviceType::OpenGL30)
		{
			auto device = std::make_shared<hal::GL30Device>();
			if (device->setup(deviceDesc))
			{
				_devices.push_back(device);
				return device;
			}

			return nullptr;
		}
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL32)
		if (deviceType == GraphicsDeviceType::OpenGL32)
		{
			auto device = std::make_shared<hal::GL32Device>();
			if (device->setup(deviceDesc))
			{
				_devices.push_back(device);
				return device;
			}

			return nullptr;
		}
#endif
#if defined(OCTOON_FEATURE_HAL_USE_OPENGL33)
		if (deviceType == GraphicsDeviceType::OpenGL45 ||
			deviceType == GraphicsDeviceType::OpenGL33)
		{
			auto device = std::make_shared<hal::GL33Device>();
			if (device->setup(deviceDesc))
			{
				_devices.push_back(device);
				return device;
			}

			return nullptr;
		}

#endif
#if defined(OCTOON_FEATURE_HAL_USE_VULKAN14)
		if (deviceType == GraphicsDeviceType::Vulkan)
		{
			if (!hal::VulkanSystem::instance()->open(deviceDesc.isEnabledDebugControl()))
				return nullptr;

			auto device = std::make_shared<hal::VK14Device>();
			if (device->setup(deviceDesc))
			{
				_devices.push_back(device);
				return device;
			}

			return nullptr;
		}
#endif
		return nullptr;
	}
}