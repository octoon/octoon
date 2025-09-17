#include "vk14_pipeline.h"
#include "vk14_device.h"
#include <octoon/runtime/except.h>

namespace octoon
{
    namespace hal
    {
        OctoonImplementSubClass(VK14Pipeline, GraphicsPipeline, "VK14Pipeline")

        VK14Pipeline::VK14Pipeline() noexcept
            : _device(VK_NULL_HANDLE)
            , _pipeline(VK_NULL_HANDLE)
            , _pipelineLayout(VK_NULL_HANDLE)
        {
        }

        VK14Pipeline::~VK14Pipeline() noexcept
        {
            this->close();
        }

        bool VK14Pipeline::setup(const GraphicsPipelineDesc& desc) noexcept
        {
            _pipelineDesc = desc;

            if (!this->setupPipelineLayout())
                return false;

            if (!this->setupVertexInputState())
                return false;

            if (!this->setupInputAssemblyState())
                return false;

            if (!this->setupRasterizationState())
                return false;

            if (!this->setupMultisampleState())
                return false;

            if (!this->setupDepthStencilState())
                return false;

            if (!this->setupColorBlendState())
                return false;

            if (!this->setupDynamicState())
                return false;

            // TODO: 创建实际的Vulkan管道
            // VkGraphicsPipelineCreateInfo pipelineInfo{};
            // vkCreateGraphicsPipelines(_device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &_pipeline);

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
            // TODO: 设置顶点输入状态
            return true;
        }

        bool VK14Pipeline::setupInputAssemblyState() noexcept
        {
            // TODO: 设置输入装配状态
            return true;
        }

        bool VK14Pipeline::setupRasterizationState() noexcept
        {
            // TODO: 设置光栅化状态
            return true;
        }

        bool VK14Pipeline::setupMultisampleState() noexcept
        {
            // TODO: 设置多重采样状态
            return true;
        }

        bool VK14Pipeline::setupDepthStencilState() noexcept
        {
            // TODO: 设置深度模板状态
            return true;
        }

        bool VK14Pipeline::setupColorBlendState() noexcept
        {
            // TODO: 设置颜色混合状态
            return true;
        }

        bool VK14Pipeline::setupDynamicState() noexcept
        {
            // TODO: 设置动态状态
            return true;
        }

        bool VK14Pipeline::setupPipelineLayout() noexcept
        {
            // TODO: 创建管道布局
            VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
            pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

            // VkResult result = vkCreatePipelineLayout(_device, &pipelineLayoutInfo, nullptr, &_pipelineLayout);
            // return result == VK_SUCCESS;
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
    }
}
