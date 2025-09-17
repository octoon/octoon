#ifndef OCTOON_VK_DEVICE_CONTEXT_H_
#define OCTOON_VK_DEVICE_CONTEXT_H_

#include "vk_basic.h"
#include <octoon/hal/graphics_context.h>

namespace octoon
{
    namespace hal
    {
        class VKDeviceContext : public GraphicsContext
        {
            OctoonDeclareSubInterface(VKDeviceContext, GraphicsContext)
        public:
            VKDeviceContext() noexcept = default;
            virtual ~VKDeviceContext() = default;

            virtual VkCommandBuffer getCommandBuffer() const noexcept = 0;
            virtual VkCommandPool getCommandPool() const noexcept = 0;

        protected:
            virtual bool beginCommandBuffer() noexcept = 0;
            virtual bool endCommandBuffer() noexcept = 0;
            virtual bool submitCommandBuffer() noexcept = 0;

        private:
            VKDeviceContext(const VKDeviceContext&) noexcept = delete;
            VKDeviceContext& operator=(const VKDeviceContext&) noexcept = delete;
        };
    }
}

#endif