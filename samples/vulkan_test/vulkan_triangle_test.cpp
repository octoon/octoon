#include "vulkan_triangle_test.h"


using namespace octoon;

VulkanTriangleTest::VulkanTriangleTest()
    : width_(800)
    , height_(600)
    , initialized_(false)
{
}

VulkanTriangleTest::~VulkanTriangleTest()
{
    cleanup();
}

bool VulkanTriangleTest::initialize(void* windowHandle, uint32_t width, uint32_t height)
{
    width_ = width;
    height_ = height;

    std::cout << "Initializing Vulkan Triangle Test..." << std::endl;

    if (!createDevice())
    {
        std::cerr << "Failed to create Vulkan device!" << std::endl;
        return false;
    }

    if (!createSwapchain(windowHandle, width, height))
    {
        std::cerr << "Failed to create swapchain!" << std::endl;
        return false;
    }

    if (!createShaders())
    {
        std::cerr << "Failed to create shaders!" << std::endl;
        return false;
    }

    if (!createInputLayout())
    {
        std::cerr << "Failed to create input layout!" << std::endl;
        return false;
    }

    if (!createRenderState())
    {
        std::cerr << "Failed to create render state!" << std::endl;
        return false;
    }

    if (!createPipeline())
    {
        std::cerr << "Failed to create pipeline!" << std::endl;
        return false;
    }

    if (!createRenderContext())
    {
        std::cerr << "Failed to create render context!" << std::endl;
        return false;
    }

    setupVertexData();

    initialized_ = true;
    std::cout << "Vulkan Triangle Test initialized successfully!" << std::endl;
    return true;
}

void VulkanTriangleTest::cleanup()
{
    if (initialized_)
    {
        context_.reset();
        pipeline_.reset();
        renderState_.reset();
        inputLayout_.reset();
        program_.reset();
        fragmentShader_.reset();
        vertexShader_.reset();
        swapchain_.reset();
        device_.reset();

        initialized_ = false;
        std::cout << "Vulkan Triangle Test cleaned up." << std::endl;
    }
}

void VulkanTriangleTest::render()
{
    if (!initialized_ || !context_)
        return;

    // 开始渲染
    context_->renderBegin();

    // 设置视口
    octoon::math::float4 viewport(0, 0, static_cast<float>(width_), static_cast<float>(height_));
    context_->setViewport(0, viewport);

    // 设置裁剪区域
    octoon::math::uint4 scissor(0, 0, width_, height_);
    context_->setScissor(0, scissor);

    // 设置渲染管线
    context_->setRenderPipeline(pipeline_);

    // 绘制三角形（3个顶点）
    context_->draw(3, 1, 0, 0);

    // 结束渲染
    context_->renderEnd();

    // 呈现
    context_->present();
}

void VulkanTriangleTest::resize(uint32_t width, uint32_t height)
{
    width_ = width;
    height_ = height;

    if (swapchain_)
    {
        swapchain_->setWindowResolution(width, height);
    }
}

bool VulkanTriangleTest::createDevice()
{
    try
    {
        octoon::GraphicsDeviceDesc deviceDesc;
        deviceDesc.setDeviceType(octoon::GraphicsDeviceType::Vulkan);

        auto graphicsSystem = octoon::GraphicsSystem::instance();
        if (!graphicsSystem)
        {
            std::cerr << "Failed to get graphics system instance!" << std::endl;
            return false;
        }

        device_ = graphicsSystem->createDevice(deviceDesc);
        if (!device_)
        {
            std::cerr << "Failed to create graphics device!" << std::endl;
            return false;
        }

        std::cout << "Vulkan device created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createDevice: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createSwapchain(void* windowHandle, uint32_t width, uint32_t height)
{
    try
    {
        octoon::GraphicsSwapchainDesc swapchainDesc;
        swapchainDesc.setWidth(width);
        swapchainDesc.setHeight(height);
        swapchainDesc.setImageNums(2); // 双缓冲
        swapchainDesc.setColorFormat(octoon::GraphicsFormat::B8G8R8A8UNorm);
        swapchainDesc.setDepthStencilFormat(octoon::GraphicsFormat::D24UNorm_S8UInt);
        swapchainDesc.setWindHandle(windowHandle);
        swapchainDesc.setSwapInterval(octoon::GraphicsSwapInterval::Free);

        swapchain_ = device_->createSwapchain(swapchainDesc);
        if (!swapchain_)
        {
            std::cerr << "Failed to create swapchain!" << std::endl;
            return false;
        }

        std::cout << "Swapchain created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createSwapchain: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createShaders()
{
    try
    {
        // 简单的顶点着色器（GLSL，需要编译为SPIR-V）
        std::string vertexShaderSource = R"(
            #version 450

            vec2 positions[3] = vec2[](
                vec2(0.0, -0.5),
                vec2(0.5, 0.5),
                vec2(-0.5, 0.5)
            );

            vec3 colors[3] = vec3[](
                vec3(1.0, 0.0, 0.0),
                vec3(0.0, 1.0, 0.0),
                vec3(0.0, 0.0, 1.0)
            );

            layout(location = 0) out vec3 fragColor;

            void main() {
                gl_Position = vec4(positions[gl_VertexIndex], 0.0, 1.0);
                fragColor = colors[gl_VertexIndex];
            }
        )";

        // 简单的片段着色器
        std::string fragmentShaderSource = R"(
            #version 450

            layout(location = 0) in vec3 fragColor;
            layout(location = 0) out vec4 outColor;

            void main() {
                outColor = vec4(fragColor, 1.0);
            }
        )";

        // 创建顶点着色器
        octoon::GraphicsShaderDesc vertexShaderDesc;
        vertexShaderDesc.setStage(octoon::ShaderStageFlagBits::VertexBit);
        vertexShaderDesc.setLanguage(octoon::ShaderLanguage::GLSL);
        vertexShaderDesc.setByteCodes(vertexShaderSource);

        vertexShader_ = device_->createShader(vertexShaderDesc);
        if (!vertexShader_)
        {
            std::cerr << "Failed to create vertex shader!" << std::endl;
            return false;
        }

        // 创建片段着色器
        octoon::GraphicsShaderDesc fragmentShaderDesc;
        fragmentShaderDesc.setStage(octoon::ShaderStageFlagBits::FragmentBit);
        fragmentShaderDesc.setLanguage(octoon::ShaderLanguage::GLSL);
        fragmentShaderDesc.setByteCodes(fragmentShaderSource);

        fragmentShader_ = device_->createShader(fragmentShaderDesc);
        if (!fragmentShader_)
        {
            std::cerr << "Failed to create fragment shader!" << std::endl;
            return false;
        }

        // 创建着色器程序
        octoon::GraphicsProgramDesc programDesc;
        programDesc.addShader(vertexShader_);
        programDesc.addShader(fragmentShader_);

        program_ = device_->createProgram(programDesc);
        if (!program_)
        {
            std::cerr << "Failed to create shader program!" << std::endl;
            return false;
        }

        std::cout << "Shaders created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createShaders: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createInputLayout()
{
    try
    {
        // 对于这个简单的三角形测试，我们不需要顶点缓冲区
        // 顶点位置在着色器中硬编码
        octoon::GraphicsInputLayoutDesc inputLayoutDesc;
        // 空的输入布局，因为我们在顶点着色器中硬编码顶点数据

        inputLayout_ = device_->createInputLayout(inputLayoutDesc);
        if (!inputLayout_)
        {
            std::cerr << "Failed to create input layout!" << std::endl;
            return false;
        }

        std::cout << "Input layout created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createInputLayout: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createRenderState()
{
    try
    {
        octoon::RenderStateDesc renderStateDesc;
        // 设置基本的渲染状态
        renderStateDesc.setCullMode(octoon::CullMode::Off);
        renderStateDesc.setPolygonMode(octoon::PolygonMode::Solid);
        renderStateDesc.setFrontFace(octoon::FrontFace::CCW);
        renderStateDesc.setDepthEnable(false);
        renderStateDesc.setBlendEnable(false);

        renderState_ = device_->createRenderState(renderStateDesc);
        if (!renderState_)
        {
            std::cerr << "Failed to create render state!" << std::endl;
            return false;
        }

        std::cout << "Render state created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createRenderState: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createPipeline()
{
    try
    {
        octoon::GraphicsPipelineDesc pipelineDesc;
        pipelineDesc.setProgram(program_);
        pipelineDesc.setInputLayout(inputLayout_);
        pipelineDesc.setRenderState(renderState_);

        pipeline_ = device_->createRenderPipeline(pipelineDesc);
        if (!pipeline_)
        {
            std::cerr << "Failed to create pipeline!" << std::endl;
            return false;
        }

        std::cout << "Pipeline created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createPipeline: " << e.what() << std::endl;
        return false;
    }
}

bool VulkanTriangleTest::createRenderContext()
{
    try
    {
        octoon::GraphicsContextDesc contextDesc;
        contextDesc.setSwapchain(swapchain_);

        context_ = device_->createDeviceContext(contextDesc);
        if (!context_)
        {
            std::cerr << "Failed to create render context!" << std::endl;
            return false;
        }

        std::cout << "Render context created successfully." << std::endl;
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception in createRenderContext: " << e.what() << std::endl;
        return false;
    }
}

void VulkanTriangleTest::setupVertexData()
{
    // 对于这个简单测试，顶点数据在着色器中硬编码
    // 不需要创建顶点缓冲区
    std::cout << "Vertex data setup (hardcoded in shader)." << std::endl;
}