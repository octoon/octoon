#ifndef OCTOON_VK_DEVICE_H_
#define OCTOON_VK_DEVICE_H_

#include "vk_basic.h"
#include <octoon/hal/graphics_device.h>

namespace octoon
{
    namespace hal
    {
        class VKDevice : public GraphicsDevice
        {
            OctoonDeclareSubInterface(VKDevice, GraphicsDevice)
        public:
            VKDevice() noexcept = default;
            virtual ~VKDevice() = default;

            virtual VkDevice getLogicalDevice() const noexcept = 0;
            virtual VkPhysicalDevice getPhysicalDevice() const noexcept = 0;
            virtual VkQueue getGraphicsQueue() const noexcept = 0;
            virtual VkQueue getPresentQueue() const noexcept = 0;
            virtual uint32_t getGraphicsQueueFamily() const noexcept = 0;
            virtual uint32_t getPresentQueueFamily() const noexcept = 0;

        protected:
            virtual bool createLogicalDevice() noexcept = 0;
            virtual bool pickPhysicalDevice() noexcept = 0;
            virtual bool createCommandPool() noexcept = 0;

        private:
            VKDevice(const VKDevice&) noexcept = delete;
            VKDevice& operator=(const VKDevice&) noexcept = delete;
        };
    }
}

#endif