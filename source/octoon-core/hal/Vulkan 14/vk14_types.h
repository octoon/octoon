#ifndef OCTOON_VK14_TYPES_H_
#define OCTOON_VK14_TYPES_H_

#include "../Vulkan Common/vk_basic.h"
#include <octoon/hal/graphics_types.h>

namespace octoon
{
	namespace hal
	{
		// Vulkan 1.4版本特定的类型转换函数
		class VK14Types final
		{
		public:
			static VkFormat asVertexFormat(UniformAttributeFormat format) noexcept;
			static VkFormat asIndexFormat(IndexFormat format) noexcept;
			static VkFormat asTextureFormat(GraphicsFormat format) noexcept;
			static VkImageLayout asImageLayout(GraphicsImageLayout layout) noexcept;
			static VkSampleCountFlagBits asSampleCount(GraphicsSampleFlags samples) noexcept;

			static VkPrimitiveTopology asPrimitiveTopology(VertexType type) noexcept;
			static VkPolygonMode asPolygonMode(PolygonMode mode) noexcept;
			static VkCullModeFlags asCullMode(CullMode mode) noexcept;
			static VkFrontFace asFrontFace(FrontFace face) noexcept;

			static VkCompareOp asCompareOp(CompareFunction func) noexcept;
			static VkStencilOp asStencilOp(StencilOp op) noexcept;
			static VkBlendFactor asBlendFactor(BlendMode factor) noexcept;
			static VkBlendOp asBlendOp(BlendOp op) noexcept;

			static VkFilter asFilter(SamplerFilter filter) noexcept;
			static VkSamplerMipmapMode asMipmapMode(SamplerFilter filter) noexcept;
			static VkSamplerAddressMode asAddressMode(SamplerWrap wrap) noexcept;

			static VkBufferUsageFlags asBufferUsage(GraphicsUsageFlags usage) noexcept;
			static VkImageUsageFlags asImageUsage(GraphicsUsageFlags usage) noexcept;
			static VkMemoryPropertyFlags asMemoryProperty(GraphicsUsageFlags usage) noexcept;

			static VkShaderStageFlagBits asShaderStage(ShaderStageFlags stage) noexcept;
			static VkDescriptorType asDescriptorType(UniformAttributeFormat type) noexcept;

			static GraphicsFormat asGraphicsFormat(VkFormat format) noexcept;
			static GraphicsImageLayout asGraphicsImageLayout(VkImageLayout layout) noexcept;
		};

		// Vulkan 1.4特定的类型定义
		typedef std::shared_ptr<class VK14Device> VK14DevicePtr;
		typedef std::shared_ptr<class VK14DeviceContext> VK14DeviceContextPtr;
		typedef std::shared_ptr<class VK14Framebuffer> VK14FramebufferPtr;
		typedef std::shared_ptr<class VK14FramebufferLayout> VK14FramebufferLayoutPtr;
		typedef std::shared_ptr<class VK14Shader> VK14ShaderPtr;
		typedef std::shared_ptr<class VK14Program> VK14ProgramPtr;
		typedef std::shared_ptr<class VK14GraphicsData> VK14GraphicsDataPtr;
		typedef std::shared_ptr<class VK14InputLayout> VK14InputLayoutPtr;
		typedef std::shared_ptr<class VK14Pipeline> VK14PipelinePtr;
		typedef std::shared_ptr<class VK14Texture> VK14TexturePtr;
		typedef std::shared_ptr<class VK14Sampler> VK14SamplerPtr;
		typedef std::shared_ptr<class VK14DescriptorPool> VK14DescriptorPoolPtr;
		typedef std::shared_ptr<class VK14DescriptorSet> VK14DescriptorSetPtr;
		typedef std::shared_ptr<class VK14DescriptorSetLayout> VK14DescriptorSetLayoutPtr;
		typedef std::shared_ptr<class VK14Swapchain> VK14SwapchainPtr;

		struct VK14VertexBuffer
		{
			std::intptr_t offset;
			VK14GraphicsDataPtr vbo;
		};

		typedef std::vector<VK14VertexBuffer> VK14VertexBuffers;
	}
}

#endif