#include "vk14_pipeline.h"
#include "vk14_device.h"
#include "vk14_shader.h"
#include "vk14_input_layout.h"
#include "vk14_render_state.h"
#include <octoon/runtime/except.h>
#include <iostream>

namespace octoon
{
    namespace hal
    {
        OctoonImplementSubClass(VK14Pipeline, GraphicsPipeline, "VK14Pipeline")

        VK14Pipeline::VK14Pipeline() noexcept
            : _device(VK_NULL_HANDLE)
            , _pipeline(VK_NULL_HANDLE)
            , _pipelineLayout(VK_NULL_HANDLE)
            , _renderPass(VK_NULL_HANDLE)
        {
        }

        VK14Pipeline::~VK14Pipeline() noexcept
        {
            this->close();
        }

        bool VK14Pipeline::setup(const GraphicsPipelineDesc& desc) noexcept
        {
            std::cout << "VK14Pipeline::setup called" << std::endl;
            _pipelineDesc = desc;

            auto device = _deviceRef.lock();
            if (!device)
            {
                std::cerr << "Failed to get device reference" << std::endl;
                return false;
            }

            auto vk14Device = device->downcast_pointer<VK14Device>();
            if (!vk14Device)
            {
                std::cerr << "Failed to cast to VK14Device" << std::endl;
                return false;
            }

            _device = vk14Device->getDevice();
            std::cout << "Device obtained successfully" << std::endl;

            std::cout << "Setting up pipeline layout..." << std::endl;
            if (!this->setupPipelineLayout())
            {
                std::cerr << "Failed to setup pipeline layout" << std::endl;
                return false;
            }

            std::cout << "Setting up vertex input state..." << std::endl;
            if (!this->setupVertexInputState())
            {
                std::cerr << "Failed to setup vertex input state" << std::endl;
                return false;
            }

            std::cout << "Setting up input assembly state..." << std::endl;
            if (!this->setupInputAssemblyState())
            {
                std::cerr << "Failed to setup input assembly state" << std::endl;
                return false;
            }

            std::cout << "Setting up rasterization state..." << std::endl;
            if (!this->setupRasterizationState())
            {
                std::cerr << "Failed to setup rasterization state" << std::endl;
                return false;
            }

            std::cout << "Setting up multisample state..." << std::endl;
            if (!this->setupMultisampleState())
            {
                std::cerr << "Failed to setup multisample state" << std::endl;
                return false;
            }

            std::cout << "Setting up depth stencil state..." << std::endl;
            if (!this->setupDepthStencilState())
            {
                std::cerr << "Failed to setup depth stencil state" << std::endl;
                return false;
            }

            std::cout << "Setting up color blend state..." << std::endl;
            if (!this->setupColorBlendState())
            {
                std::cerr << "Failed to setup color blend state" << std::endl;
                return false;
            }

            std::cout << "Setting up dynamic state..." << std::endl;
            if (!this->setupDynamicState())
            {
                std::cerr << "Failed to setup dynamic state" << std::endl;
                return false;
            }

            // 设置着色器阶段
            std::cout << "Setting up shader stages..." << std::endl;
            if (!this->setupShaderStages())
            {
                std::cerr << "Failed to setup shader stages" << std::endl;
                return false;
            }

            // 设置视口状态
            std::cout << "Setting up viewport state..." << std::endl;
            if (!this->setupViewportState())
            {
                std::cerr << "Failed to setup viewport state" << std::endl;
                return false;
            }

            // 创建简单的renderpass用于三角形渲染
            if (!this->createSimpleRenderPass())
                return false;

            // 创建图形管线
            VkGraphicsPipelineCreateInfo pipelineInfo = {};
            pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
            pipelineInfo.stageCount = static_cast<uint32_t>(_shaderStages.size());
            pipelineInfo.pStages = _shaderStages.data();
            pipelineInfo.pVertexInputState = &_vertexInputState;
            pipelineInfo.pInputAssemblyState = &_inputAssemblyState;
            pipelineInfo.pViewportState = &_viewportState;
            pipelineInfo.pRasterizationState = &_rasterizationState;
            pipelineInfo.pMultisampleState = &_multisampleState;
            pipelineInfo.pDepthStencilState = &_depthStencilState;
            pipelineInfo.pColorBlendState = &_colorBlendState;
            pipelineInfo.pDynamicState = &_dynamicState;
            pipelineInfo.layout = _pipelineLayout;
            pipelineInfo.renderPass = _renderPass; // 使用我们创建的renderpass
            pipelineInfo.subpass = 0;
            pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
            pipelineInfo.basePipelineIndex = -1;

            if (vkCreateGraphicsPipelines(_device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &_pipeline) != VK_SUCCESS)
            {
                std::cerr << "Failed to create graphics pipeline!" << std::endl;
                return false;
            }

            return true;
        }

        void VK14Pipeline::close() noexcept
        {
            if (_pipeline != VK_NULL_HANDLE)
            {
                vkDestroyPipeline(_device, _pipeline, nullptr);
                _pipeline = VK_NULL_HANDLE;
            }

            if (_pipelineLayout != VK_NULL_HANDLE)
            {
                vkDestroyPipelineLayout(_device, _pipelineLayout, nullptr);
                _pipelineLayout = VK_NULL_HANDLE;
            }
        }

        const GraphicsPipelineDesc& VK14Pipeline::getPipelineDesc() const noexcept
        {
            return _pipelineDesc;
        }

        VkPipeline VK14Pipeline::getPipeline() const noexcept
        {
            return _pipeline;
        }

        VkPipelineLayout VK14Pipeline::getPipelineLayout() const noexcept
        {
            return _pipelineLayout;
        }

        bool VK14Pipeline::setupVertexInputState() noexcept
        {
            auto inputLayout = _pipelineDesc.getInputLayout();
            if (inputLayout)
            {
                auto vk14InputLayout = inputLayout->downcast_pointer<VK14InputLayout>();
                if (vk14InputLayout)
                {
                    _vertexBindings = vk14InputLayout->getVertexInputBindings();
                    _vertexAttributes = vk14InputLayout->getVertexInputAttributes();
                }
            }

            _vertexInputState = {};
            _vertexInputState.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
            _vertexInputState.vertexBindingDescriptionCount = static_cast<uint32_t>(_vertexBindings.size());
            _vertexInputState.pVertexBindingDescriptions = _vertexBindings.data();
            _vertexInputState.vertexAttributeDescriptionCount = static_cast<uint32_t>(_vertexAttributes.size());
            _vertexInputState.pVertexAttributeDescriptions = _vertexAttributes.data();

            return true;
        }

        bool VK14Pipeline::setupInputAssemblyState() noexcept
        {
            _inputAssemblyState = {};
            _inputAssemblyState.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
            _inputAssemblyState.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; // Default to triangle list
            _inputAssemblyState.primitiveRestartEnable = VK_FALSE;
            return true;
        }

        bool VK14Pipeline::setupRasterizationState() noexcept
        {
            auto renderState = _pipelineDesc.getGraphicsState();
            if (!renderState)
                return false;

            auto vk14RenderState = renderState->downcast_pointer<VK14RenderState>();
            if (!vk14RenderState)
                return false;

            _rasterizationState = vk14RenderState->getRasterizationState();
            return true;
        }

        bool VK14Pipeline::setupMultisampleState() noexcept
        {
            auto renderState = _pipelineDesc.getGraphicsState();
            if (!renderState)
                return false;

            auto vk14RenderState = renderState->downcast_pointer<VK14RenderState>();
            if (!vk14RenderState)
                return false;

            _multisampleState = vk14RenderState->getMultisampleState();
            return true;
        }

        bool VK14Pipeline::setupDepthStencilState() noexcept
        {
            auto renderState = _pipelineDesc.getGraphicsState();
            if (!renderState)
                return false;

            auto vk14RenderState = renderState->downcast_pointer<VK14RenderState>();
            if (!vk14RenderState)
                return false;

            _depthStencilState = vk14RenderState->getDepthStencilState();
            return true;
        }

        bool VK14Pipeline::setupColorBlendState() noexcept
        {
            auto renderState = _pipelineDesc.getGraphicsState();
            if (!renderState)
                return false;

            auto vk14RenderState = renderState->downcast_pointer<VK14RenderState>();
            if (!vk14RenderState)
                return false;

            // Create a vector with single color blend attachment
            _colorBlendAttachments.clear();
            _colorBlendAttachments.push_back(vk14RenderState->getColorBlendAttachment());

            _colorBlendState = vk14RenderState->getColorBlendState();
            _colorBlendState.attachmentCount = static_cast<uint32_t>(_colorBlendAttachments.size());
            _colorBlendState.pAttachments = _colorBlendAttachments.data();

            return true;
        }

        bool VK14Pipeline::setupDynamicState() noexcept
        {
            _dynamicStates = {
                VK_DYNAMIC_STATE_VIEWPORT,
                VK_DYNAMIC_STATE_SCISSOR
            };

            _dynamicState = {};
            _dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
            _dynamicState.dynamicStateCount = static_cast<uint32_t>(_dynamicStates.size());
            _dynamicState.pDynamicStates = _dynamicStates.data();

            return true;
        }

        bool VK14Pipeline::setupPipelineLayout() noexcept
        {
            VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
            pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
            pipelineLayoutInfo.setLayoutCount = 0;
            pipelineLayoutInfo.pSetLayouts = nullptr;
            pipelineLayoutInfo.pushConstantRangeCount = 0;
            pipelineLayoutInfo.pPushConstantRanges = nullptr;

            VkResult result = vkCreatePipelineLayout(_device, &pipelineLayoutInfo, nullptr, &_pipelineLayout);
            if (result != VK_SUCCESS)
            {
                std::cerr << "Failed to create pipeline layout!" << std::endl;
                return false;
            }

            return true;
        }

        void VK14Pipeline::setDevice(const GraphicsDevicePtr& device) noexcept
        {
            _deviceRef = device;
        }

        GraphicsDevicePtr VK14Pipeline::getDevice() const noexcept
        {
            return _deviceRef.lock();
        }

        bool VK14Pipeline::setupShaderStages() noexcept
        {
            auto program = _pipelineDesc.getProgram();
            if (!program)
            {
                std::cerr << "Program is null in pipeline desc!" << std::endl;
                return false;
            }
            std::cout << "Program obtained from pipeline desc" << std::endl;

            auto vk14Program = program->downcast_pointer<VK14Program>();
            if (!vk14Program)
            {
                std::cerr << "Failed to downcast program to VK14Program!" << std::endl;
                return false;
            }
            std::cout << "Successfully downcast to VK14Program" << std::endl;

            const auto& shaders = vk14Program->getShaders();
            std::cout << "Found " << shaders.size() << " shaders in program" << std::endl;

            if (shaders.empty())
            {
                std::cerr << "No shaders found in program!" << std::endl;
                return false;
            }

            _shaderStages.clear();
            _shaderStages.reserve(shaders.size());

            for (const auto& shader : shaders)
            {
                VkPipelineShaderStageCreateInfo shaderStageInfo = {};
                shaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
                shaderStageInfo.stage = shader->getShaderStage();
                shaderStageInfo.module = shader->getShaderModule();
                shaderStageInfo.pName = "main";

                _shaderStages.push_back(shaderStageInfo);
            }

            return !_shaderStages.empty();
        }

        bool VK14Pipeline::setupViewportState() noexcept
        {
            _viewportState = {};
            _viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
            _viewportState.viewportCount = 1;
            _viewportState.pViewports = nullptr; // 使用动态状态
            _viewportState.scissorCount = 1;
            _viewportState.pScissors = nullptr; // 使用动态状态

            return true;
        }

        bool VK14Pipeline::createSimpleRenderPass() noexcept
        {
            // 创建简单的颜色附件
            VkAttachmentDescription colorAttachment = {};
            colorAttachment.format = VK_FORMAT_B8G8R8A8_UNORM; // 匹配swapchain格式
            colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
            colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
            colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

            VkAttachmentReference colorAttachmentRef = {};
            colorAttachmentRef.attachment = 0;
            colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

            VkSubpassDescription subpass = {};
            subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
            subpass.colorAttachmentCount = 1;
            subpass.pColorAttachments = &colorAttachmentRef;

            VkSubpassDependency dependency = {};
            dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
            dependency.dstSubpass = 0;
            dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
            dependency.srcAccessMask = 0;
            dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
            dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

            VkRenderPassCreateInfo renderPassInfo = {};
            renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
            renderPassInfo.attachmentCount = 1;
            renderPassInfo.pAttachments = &colorAttachment;
            renderPassInfo.subpassCount = 1;
            renderPassInfo.pSubpasses = &subpass;
            renderPassInfo.dependencyCount = 1;
            renderPassInfo.pDependencies = &dependency;

            if (vkCreateRenderPass(_device, &renderPassInfo, nullptr, &_renderPass) != VK_SUCCESS)
            {
                std::cerr << "Failed to create render pass!" << std::endl;
                return false;
            }

            std::cout << "Simple render pass created successfully" << std::endl;
            return true;
        }
    }
}
