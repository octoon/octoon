#include "vk14_descriptor.h"
#include "vk14_device.h"
#include "../Vulkan Common/vk_basic.h"
#include <octoon/hal/graphics_shader.h>
#include <iostream>

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14DescriptorSetLayout, GraphicsDescriptorSetLayout, "VK14DescriptorSetLayout")
		OctoonImplementSubClass(VK14DescriptorPool, GraphicsDescriptorPool, "VK14DescriptorPool")
		OctoonImplementSubClass(VK14DescriptorSet, GraphicsDescriptorSet, "VK14DescriptorSet")

		// VK14DescriptorSetLayout implementation
		VK14DescriptorSetLayout::VK14DescriptorSetLayout() noexcept
			: _descriptorSetLayout(VK_NULL_HANDLE)
		{
		}

		VK14DescriptorSetLayout::~VK14DescriptorSetLayout() noexcept
		{
			this->close();
		}

		void VK14DescriptorSetLayout::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_devicePtr = device;
		}

		GraphicsDevicePtr VK14DescriptorSetLayout::getDevice() const noexcept
		{
			return _devicePtr.lock();
		}

		bool VK14DescriptorSetLayout::setup(const GraphicsDescriptorSetLayoutDesc& desc) noexcept
		{
			auto device = this->getDevice()->downcast<VK14Device>();
			VkDevice vkDevice = device->getDevice();

			std::vector<VkDescriptorSetLayoutBinding> bindings;

			for (const auto& uniform : desc.getUniformComponents())
			{
				VkDescriptorSetLayoutBinding binding = {};
				binding.binding = uniform->getBindingPoint();
				binding.descriptorCount = 1;
				binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

				switch (uniform->getType())
				{
				case UniformAttributeFormat::UniformBuffer:
					binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
					break;
				case UniformAttributeFormat::StorageBuffer:
					binding.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
					break;
				case UniformAttributeFormat::CombinedImageSampler:
					binding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
					break;
				case UniformAttributeFormat::StorageImage:
					binding.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
					break;
				default:
					binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
					break;
				}

				bindings.push_back(binding);
			}

			VkDescriptorSetLayoutCreateInfo layoutInfo = {};
			layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
			layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
			layoutInfo.pBindings = bindings.data();

			if (vkCreateDescriptorSetLayout(vkDevice, &layoutInfo, nullptr, &_descriptorSetLayout) != VK_SUCCESS)
			{
				std::cerr << "ERROR: Failed to create descriptor set layout!" << std::endl;
				return false;
			}

			_desc = desc;
			return true;
		}

		void VK14DescriptorSetLayout::close() noexcept
		{
			if (_descriptorSetLayout != VK_NULL_HANDLE)
			{
				auto device = this->getDevice();
				if (device)
				{
					auto vk14Device = device->downcast<VK14Device>();
					VkDevice vkDevice = vk14Device->getDevice();
					if (vkDevice != VK_NULL_HANDLE && vkDestroyDescriptorSetLayout)
					{
						vkDestroyDescriptorSetLayout(vkDevice, _descriptorSetLayout, nullptr);
					}
				}
				_descriptorSetLayout = VK_NULL_HANDLE;
			}
		}

		const GraphicsDescriptorSetLayoutDesc& VK14DescriptorSetLayout::getDescriptorSetLayoutDesc() const noexcept
		{
			return _desc;
		}

		VkDescriptorSetLayout VK14DescriptorSetLayout::getDescriptorSetLayout() const noexcept
		{
			return _descriptorSetLayout;
		}

		// VK14DescriptorPool implementation
		VK14DescriptorPool::VK14DescriptorPool() noexcept
			: _descriptorPool(VK_NULL_HANDLE)
		{
		}

		VK14DescriptorPool::~VK14DescriptorPool() noexcept
		{
			this->close();
		}

		void VK14DescriptorPool::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_devicePtr = device;
		}

		GraphicsDevicePtr VK14DescriptorPool::getDevice() const noexcept
		{
			return _devicePtr.lock();
		}

		bool VK14DescriptorPool::setup(const GraphicsDescriptorPoolDesc& desc) noexcept
		{
			auto device = this->getDevice()->downcast<VK14Device>();
			VkDevice vkDevice = device->getDevice();

			std::vector<VkDescriptorPoolSize> poolSizes;

			// Create pool sizes for different descriptor types
			VkDescriptorPoolSize uniformBufferPoolSize = {};
			uniformBufferPoolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			uniformBufferPoolSize.descriptorCount = 1000; // Default size
			poolSizes.push_back(uniformBufferPoolSize);

			VkDescriptorPoolSize samplerPoolSize = {};
			samplerPoolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
			samplerPoolSize.descriptorCount = 1000; // Default size
			poolSizes.push_back(samplerPoolSize);

			VkDescriptorPoolCreateInfo poolInfo = {};
			poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
			poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
			poolInfo.maxSets = 1000; // Default max sets
			poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
			poolInfo.pPoolSizes = poolSizes.data();

			if (vkCreateDescriptorPool(vkDevice, &poolInfo, nullptr, &_descriptorPool) != VK_SUCCESS)
			{
				std::cerr << "ERROR: Failed to create descriptor pool!" << std::endl;
				return false;
			}

			_desc = desc;
			return true;
		}

		void VK14DescriptorPool::close() noexcept
		{
			if (_descriptorPool != VK_NULL_HANDLE)
			{
				auto device = this->getDevice();
				if (device)
				{
					auto vk14Device = device->downcast<VK14Device>();
					VkDevice vkDevice = vk14Device->getDevice();
					if (vkDevice != VK_NULL_HANDLE && vkDestroyDescriptorPool)
					{
						vkDestroyDescriptorPool(vkDevice, _descriptorPool, nullptr);
					}
				}
				_descriptorPool = VK_NULL_HANDLE;
			}
		}

		const GraphicsDescriptorPoolDesc& VK14DescriptorPool::getDescriptorPoolDesc() const noexcept
		{
			return _desc;
		}

		VkDescriptorPool VK14DescriptorPool::getDescriptorPool() const noexcept
		{
			return _descriptorPool;
		}

		// VK14DescriptorSet implementation
		VK14DescriptorSet::VK14DescriptorSet() noexcept
			: _descriptorSet(VK_NULL_HANDLE)
			, _descriptorPool(VK_NULL_HANDLE)
		{
		}

		VK14DescriptorSet::~VK14DescriptorSet() noexcept
		{
			this->close();
		}

		void VK14DescriptorSet::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_devicePtr = device;
		}

		GraphicsDevicePtr VK14DescriptorSet::getDevice() const noexcept
		{
			return _devicePtr.lock();
		}

		bool VK14DescriptorSet::setup(const GraphicsDescriptorSetDesc& desc) noexcept
		{
			auto device = this->getDevice()->downcast<VK14Device>();
			VkDevice vkDevice = device->getDevice();

			auto layout = desc.getDescriptorSetLayout()->downcast<VK14DescriptorSetLayout>();
			if (!layout)
			{
				std::cerr << "ERROR: Invalid descriptor set layout!" << std::endl;
				return false;
			}

			// Create a default descriptor pool if not provided
			// TODO: This should be managed by the device or pass a proper pool
			VkDescriptorPoolSize poolSize = {};
			poolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			poolSize.descriptorCount = 1;

			VkDescriptorPoolCreateInfo poolInfo = {};
			poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
			poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
			poolInfo.maxSets = 1;
			poolInfo.poolSizeCount = 1;
			poolInfo.pPoolSizes = &poolSize;

			VkDescriptorPool descriptorPool;
			if (vkCreateDescriptorPool(vkDevice, &poolInfo, nullptr, &descriptorPool) != VK_SUCCESS)
			{
				std::cerr << "ERROR: Failed to create temporary descriptor pool!" << std::endl;
				return false;
			}

			// Store the descriptor pool so we can clean it up later
			_descriptorPool = descriptorPool;

			VkDescriptorSetLayout vkLayout = layout->getDescriptorSetLayout();
			VkDescriptorSetAllocateInfo allocInfo = {};
			allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
			allocInfo.descriptorPool = descriptorPool;
			allocInfo.descriptorSetCount = 1;
			allocInfo.pSetLayouts = &vkLayout;

			if (vkAllocateDescriptorSets(vkDevice, &allocInfo, &_descriptorSet) != VK_SUCCESS)
			{
				std::cerr << "ERROR: Failed to allocate descriptor set!" << std::endl;
				vkDestroyDescriptorPool(vkDevice, _descriptorPool, nullptr);
				_descriptorPool = VK_NULL_HANDLE;
				return false;
			}

			// Note: The descriptor pool is now properly stored and will be cleaned up in close()

			_desc = desc;
			return true;
		}

		void VK14DescriptorSet::close() noexcept
		{
			// Descriptor sets are automatically freed when the pool is destroyed
			_descriptorSet = VK_NULL_HANDLE;

			// Destroy the descriptor pool which will free all descriptor sets allocated from it
			if (_descriptorPool != VK_NULL_HANDLE)
			{
				auto device = this->getDevice();
				if (device)
				{
					auto vk14Device = device->downcast<VK14Device>();
					VkDevice vkDevice = vk14Device->getDevice();
					if (vkDevice != VK_NULL_HANDLE && vkDestroyDescriptorPool)
					{
						vkDestroyDescriptorPool(vkDevice, _descriptorPool, nullptr);
					}
				}
				_descriptorPool = VK_NULL_HANDLE;
			}
		}

		const GraphicsUniformSets& VK14DescriptorSet::getUniformSets() const noexcept
		{
			return _uniformSets;
		}

		const GraphicsDescriptorSetDesc& VK14DescriptorSet::getDescriptorSetDesc() const noexcept
		{
			return _desc;
		}

		VkDescriptorSet VK14DescriptorSet::getDescriptorSet() noexcept
		{
			return _descriptorSet;
		}
	}
}