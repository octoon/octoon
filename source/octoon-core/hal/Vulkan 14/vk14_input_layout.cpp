#include "vk14_input_layout.h"
#include "vk14_device.h"
#include <iostream>

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14InputLayout, GraphicsInputLayout, "VK14InputLayout")

		VK14InputLayout::VK14InputLayout() noexcept
		{
		}

		VK14InputLayout::~VK14InputLayout() noexcept
		{
			this->close();
		}

		bool
		VK14InputLayout::setup(const GraphicsInputLayoutDesc& desc) noexcept
		{
			_desc = desc;

			const auto& vertexLayouts = desc.getVertexLayouts();

			_vertexBindings.clear();
			_vertexAttributes.clear();

			uint32_t binding = 0;
			uint32_t location = 0;

			for (const auto& layout : vertexLayouts)
			{
				VkVertexInputBindingDescription bindingDescription = {};
				bindingDescription.binding = binding;
				bindingDescription.stride = layout.getVertexSize();
				bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

				_vertexBindings.push_back(bindingDescription);

				VkVertexInputAttributeDescription attributeDescription = {};
				attributeDescription.binding = binding;
				attributeDescription.location = location++;
				attributeDescription.offset = layout.getVertexOffset();

				// 根据格式设置Vulkan格式
				switch (layout.getVertexFormat())
				{
				case GraphicsFormat::R32G32B32SFloat:
					attributeDescription.format = VK_FORMAT_R32G32B32_SFLOAT;
					break;
				case GraphicsFormat::R32G32SFloat:
					attributeDescription.format = VK_FORMAT_R32G32_SFLOAT;
					break;
				case GraphicsFormat::R32SFloat:
					attributeDescription.format = VK_FORMAT_R32_SFLOAT;
					break;
				case GraphicsFormat::R8G8B8A8UNorm:
					attributeDescription.format = VK_FORMAT_R8G8B8A8_UNORM;
					break;
				default:
					std::cerr << "Unsupported vertex format!" << std::endl;
					return false;
				}

				_vertexAttributes.push_back(attributeDescription);
				binding++;
			}

			return true;
		}

		void
		VK14InputLayout::close() noexcept
		{
			_vertexBindings.clear();
			_vertexAttributes.clear();
		}

		const GraphicsInputLayoutDesc&
		VK14InputLayout::getInputLayoutDesc() const noexcept
		{
			return _desc;
		}

		const std::vector<VkVertexInputBindingDescription>&
		VK14InputLayout::getVertexInputBindings() const noexcept
		{
			return _vertexBindings;
		}

		const std::vector<VkVertexInputAttributeDescription>&
		VK14InputLayout::getVertexInputAttributes() const noexcept
		{
			return _vertexAttributes;
		}

		void
		VK14InputLayout::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_device = device;
		}

		GraphicsDevicePtr
		VK14InputLayout::getDevice() const noexcept
		{
			return _device.lock();
		}
	}
}