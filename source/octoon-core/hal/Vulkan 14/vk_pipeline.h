#ifndef OCTOON_VULKAN_14_PIPELINE_H_
#define OCTOON_VULKAN_14_PIPELINE_H_

#include <octoon/hal/vulkan/vk_basic.h>
#include <octoon/hal/graphics_pipeline.h>

namespace octoon
{
	namespace hal
	{
		class VulkanPipeline14 final : public GraphicsPipeline
		{
		public:
			VulkanPipeline14() noexcept;
			~VulkanPipeline14() noexcept;

			bool setup(const GraphicsPipelineDesc& desc, const GraphicsContextPtr& context) noexcept override;
			void close() noexcept override;

			void bindPipeline(const GraphicsContextPtr& context) noexcept override;
			void setViewport(const Viewport& viewport) noexcept override;
			void setScissor(const Scissor& scissor) noexcept override;

			VkPipeline getPipeline() const noexcept;
			VkPipelineLayout getPipelineLayout() const noexcept;

		private:
			bool setupVertexInputState() noexcept;
			bool setupInputAssemblyState() noexcept;
			bool setupRasterizationState() noexcept;
			bool setupMultisampleState() noexcept;
			bool setupDepthStencilState() noexcept;
			bool setupColorBlendState() noexcept;
			bool setupDynamicState() noexcept;
			bool setupPipelineLayout() noexcept;

		private:
			VulkanPipeline14(const VulkanPipeline14&) = delete;
			VulkanPipeline14& operator=(const VulkanPipeline14&) = delete;

		private:
			VkPipeline _pipeline;
			VkPipelineLayout _pipelineLayout;
			GraphicsPipelineDesc _pipelineDesc;
		};
	}
}

#endif
