#pragma once

#include <octoon/hal/graphics_device.h>
#include <octoon/hal/graphics_context.h>
#include <octoon/hal/graphics_swapchain.h>
#include <octoon/hal/graphics_pipeline.h>
#include <octoon/hal/graphics_shader.h>
#include <octoon/hal/graphics_input_layout.h>
#include <octoon/hal/render_state.h>
#include <octoon/hal/graphics_system.h>
#include <octoon/hal/graphics_types.h>
#include <octoon/math/math.h>
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

class VulkanTriangleTest
{
public:
    VulkanTriangleTest();
    ~VulkanTriangleTest();

    bool initialize(void* windowHandle, uint32_t width, uint32_t height);
    void cleanup();
    void render();
    void resize(uint32_t width, uint32_t height);

private:
    bool createDevice();
    bool createSwapchain(void* windowHandle, uint32_t width, uint32_t height);
    bool createShaders();
    bool createInputLayout();
    bool createRenderState();
    bool createPipeline();
    bool createRenderContext();

    void setupVertexData();

private:
    // Octoon HAL objects
    octoon::GraphicsDevicePtr device_;
    std::shared_ptr<octoon::GraphicsSwapchain> swapchain_;
    octoon::GraphicsContextPtr context_;
    octoon::GraphicsShaderPtr vertexShader_;
    octoon::GraphicsShaderPtr fragmentShader_;
    octoon::GraphicsProgramPtr program_;
    octoon::GraphicsInputLayoutPtr inputLayout_;
    std::shared_ptr<octoon::RenderState> renderState_;
    octoon::GraphicsPipelinePtr pipeline_;

    // Test data
    uint32_t width_;
    uint32_t height_;
    bool initialized_;
};