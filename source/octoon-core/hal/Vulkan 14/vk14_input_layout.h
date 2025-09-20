#ifndef OCTOON_VK14_INPUT_LAYOUT_H_
#define OCTOON_VK14_INPUT_LAYOUT_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_input_layout.h>

namespace octoon
{
	namespace hal
	{
		class VK14InputLayout final : public GraphicsInputLayout
		{
			OctoonDeclareSubClass(VK14InputLayout, GraphicsInputLayout)
		public:
			VK14InputLayout() noexcept;
			~VK14InputLayout() noexcept;

			bool setup(const GraphicsInputLayoutDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsInputLayoutDesc& getInputLayoutDesc() const noexcept override;

			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

			const std::vector<VkVertexInputBindingDescription>& getVertexInputBindings() const noexcept;
			const std::vector<VkVertexInputAttributeDescription>& getVertexInputAttributes() const noexcept;

		private:
			VK14InputLayout(const VK14InputLayout&) = delete;
			VK14InputLayout& operator=(const VK14InputLayout&) = delete;

		private:
			GraphicsInputLayoutDesc _desc;
			GraphicsDeviceWeakPtr _device;
			std::vector<VkVertexInputBindingDescription> _vertexBindings;
			std::vector<VkVertexInputAttributeDescription> _vertexAttributes;
		};
	}
}

#endif