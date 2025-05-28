#ifndef OCTOON_VK14_TYPES_H_
#define OCTOON_VK14_TYPES_H_

#include <vulkan/vulkan.h>
#include <vector>

namespace octoon
{
    namespace hal
    {
        class VKTypes
        {
        public:
            static VkFormat asVertexFormat(GraphicsFormat format) noexcept;
            static VkFormat asTextureFormat(GraphicsFormat format) noexcept;
            static VkCompareOp asCompareFunction(CompareFunction func) noexcept;
            static VkBlendFactor asBlendFactor(BlendMode func) noexcept;
            static VkBlendOp asBlendOperation(BlendOp op) noexcept;
            static VkCullModeFlags asCullMode(CullMode mode) noexcept;
            static VkFrontFace asFrontFace(FrontFace face) noexcept;
            static VkPolygonMode asFillMode(PolygonMode mode) noexcept;
            static VkStencilOp asStencilOperation(StencilOp stencilop) noexcept;
            static VkSamplerAddressMode asSamplerWrap(SamplerWrap wrap) noexcept;
            static VkFilter asSamplerFilter(SamplerFilter filter) noexcept;
            static VkImageLayout asImageLayout(GraphicsImageLayout layout) noexcept;
            static VkShaderStageFlagBits asShaderStage(ShaderStageFlags stage) noexcept;
            static VkDescriptorType asDescriptorType(UniformAttributeFormat type) noexcept;
        };

        typedef std::shared_ptr<class VKDevice> VKDevicePtr;
        typedef std::shared_ptr<class VKDeviceContext> VKDeviceContextPtr;
        typedef std::shared_ptr<class VKFramebufferLayout> VKFramebufferLayoutPtr;
        typedef std::shared_ptr<class VKFramebuffer> VKFramebufferPtr;
        typedef std::shared_ptr<class VKShader> VKShaderPtr;
        typedef std::shared_ptr<class VKProgram> VKProgramPtr;
        typedef std::shared_ptr<class VKGraphicsData> VKGraphicsDataPtr;
        typedef std::shared_ptr<class VKInputLayout> VKInputLayoutPtr;
        typedef std::shared_ptr<class VKPipeline> VKPipelinePtr;
        typedef std::shared_ptr<class VKTexture> VKTexturePtr;
        typedef std::shared_ptr<class VKSampler> VKSamplerPtr;
        typedef std::shared_ptr<class VKDescriptorSetPool> VKDescriptorSetPoolPtr;
        typedef std::shared_ptr<class VKDescriptorSet> VKDescriptorSetPtr;
        typedef std::shared_ptr<class VKDescriptorSetLayout> VKDescriptorSetLayoutPtr;

        typedef std::vector<VKShaderPtr> VKShaders;

        struct VKVertexBuffer
        {
            std::intptr_t offset;
            VKGraphicsDataPtr vbo;
        };

        typedef std::vector<VKVertexBuffer> VKVertexBuffers;
    }
}

#endif