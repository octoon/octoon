#ifndef OCTOON_VK_BASIC_H_
#define OCTOON_VK_BASIC_H_

#include <octoon/hal/graphics_system.h>
#include <octoon/hal/graphics_device.h>
#include <octoon/hal/graphics_device_property.h>
#include <octoon/hal/graphics_swapchain.h>
#include <octoon/hal/graphics_context.h>
#include <octoon/hal/graphics_data.h>
#include <octoon/hal/render_state.h>
#include <octoon/hal/graphics_sampler.h>
#include <octoon/hal/graphics_texture.h>
#include <octoon/hal/graphics_framebuffer.h>
#include <octoon/hal/graphics_shader.h>
#include <octoon/hal/graphics_pipeline.h>
#include <octoon/hal/graphics_descriptor.h>
#include <octoon/hal/graphics_input_layout.h>
#include <octoon/hal/uniform_holder.h>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>

namespace octoon
{
    namespace hal
    {
        bool initVkExtenstion() noexcept;
    }
}

#endif