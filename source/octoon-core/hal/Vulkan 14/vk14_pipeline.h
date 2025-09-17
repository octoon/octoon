#ifndef OCTOON_VK14_PIPELINE_H_
#define OCTOON_VK14_PIPELINE_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_pipeline.h>

namespace octoon
{
	namespace hal
	{
		class VK14Pipeline final : public GraphicsPipeline
		{
			OctoonDeclareSubClass(VK14Pipeline, GraphicsPipeline)
		public:
			VK14Pipeline() noexcept;
			~VK14Pipeline() noexcept;

			bool setup(const GraphicsPipelineDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsPipelineDesc& getPipelineDesc() const noexcept override;

			VkPipeline getPipeline() const noexcept;
			VkPipelineLayout getPipelineLayout() const noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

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
			VK14Pipeline(const VK14Pipeline&) = delete;
			VK14Pipeline& operator=(const VK14Pipeline&) = delete;

		private:
			VkDevice _device;
			VkPipeline _pipeline;
			VkPipelineLayout _pipelineLayout;
			GraphicsPipelineDesc _pipelineDesc;
			GraphicsDeviceWeakPtr _deviceRef;
		};
	}
}

#endif
