#ifndef OCTOON_VK14_RENDER_STATE_H_
#define OCTOON_VK14_RENDER_STATE_H_

#include "vk14_types.h"
#include <octoon/hal/render_state.h>

namespace octoon
{
	namespace hal
	{
		class VK14RenderState final : public RenderState
		{
			OctoonDeclareSubClass(VK14RenderState, RenderState)
		public:
			VK14RenderState() noexcept;
			~VK14RenderState() noexcept;

			bool setup(const RenderStateDesc& desc) noexcept;
			void close() noexcept;

			const RenderStateDesc& getStateDesc() const noexcept override;

			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

			VkPipelineRasterizationStateCreateInfo getRasterizationState() const noexcept;
			VkPipelineColorBlendStateCreateInfo getColorBlendState() const noexcept;
			VkPipelineDepthStencilStateCreateInfo getDepthStencilState() const noexcept;
			VkPipelineMultisampleStateCreateInfo getMultisampleState() const noexcept;
			const VkPipelineColorBlendAttachmentState& getColorBlendAttachment() const noexcept;

		private:
			VK14RenderState(const VK14RenderState&) = delete;
			VK14RenderState& operator=(const VK14RenderState&) = delete;

		private:
			RenderStateDesc _desc;
			GraphicsDeviceWeakPtr _device;
			VkPipelineRasterizationStateCreateInfo _rasterizationState;
			VkPipelineColorBlendStateCreateInfo _colorBlendState;
			VkPipelineColorBlendAttachmentState _colorBlendAttachment;
			VkPipelineDepthStencilStateCreateInfo _depthStencilState;
			VkPipelineMultisampleStateCreateInfo _multisampleState;
		};
	}
}

#endif