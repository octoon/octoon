#ifndef OCTOON_VK14_DESCRIPTOR_H_
#define OCTOON_VK14_DESCRIPTOR_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_descriptor.h>

namespace octoon
{
	namespace hal
	{
		class VK14DescriptorSetLayout final : public GraphicsDescriptorSetLayout
		{
			OctoonDeclareSubClass(VK14DescriptorSetLayout, GraphicsDescriptorSetLayout)
		public:
			VK14DescriptorSetLayout() noexcept;
			~VK14DescriptorSetLayout() noexcept;

			bool setup(const GraphicsDescriptorSetLayoutDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsDescriptorSetLayoutDesc& getDescriptorSetLayoutDesc() const noexcept override;

			VkDescriptorSetLayout getDescriptorSetLayout() const noexcept;

		private:
			VK14DescriptorSetLayout(const VK14DescriptorSetLayout&) = delete;
			VK14DescriptorSetLayout& operator=(const VK14DescriptorSetLayout&) = delete;

		private:
			VkDevice _device;
			VkDescriptorSetLayout _descriptorSetLayout;
			GraphicsDescriptorSetLayoutDesc _desc;
		};

		class VK14DescriptorPool final : public GraphicsDescriptorPool
		{
			OctoonDeclareSubClass(VK14DescriptorPool, GraphicsDescriptorPool)
		public:
			VK14DescriptorPool() noexcept;
			~VK14DescriptorPool() noexcept;

			bool setup(const GraphicsDescriptorPoolDesc& desc) noexcept;
			void close() noexcept;

			const GraphicsDescriptorPoolDesc& getDescriptorPoolDesc() const noexcept override;

			VkDescriptorPool getDescriptorPool() const noexcept;

		private:
			VK14DescriptorPool(const VK14DescriptorPool&) = delete;
			VK14DescriptorPool& operator=(const VK14DescriptorPool&) = delete;

		private:
			VkDevice _device;
			VkDescriptorPool _descriptorPool;
			GraphicsDescriptorPoolDesc _desc;
		};

		class VK14DescriptorSet final : public GraphicsDescriptorSet
		{
			OctoonDeclareSubClass(VK14DescriptorSet, GraphicsDescriptorSet)
		public:
			VK14DescriptorSet() noexcept;
			~VK14DescriptorSet() noexcept;

			bool setup(const GraphicsDescriptorSetDesc& desc) noexcept;
			void close() noexcept;

			void copy(std::uint32_t descriptorCopyCount, const GraphicsDescriptorSetPtr descriptorCopies[]) noexcept override;

			const GraphicsDescriptorSetPtr& getDescriptorSet() const noexcept override;
			const GraphicsDescriptorSetDesc& getDescriptorSetDesc() const noexcept override;

			VkDescriptorSet getDescriptorSet() noexcept;

		private:
			VK14DescriptorSet(const VK14DescriptorSet&) = delete;
			VK14DescriptorSet& operator=(const VK14DescriptorSet&) = delete;

		private:
			VkDevice _device;
			VkDescriptorSet _descriptorSet;
			GraphicsDescriptorSetDesc _desc;
		};
	}
}

#endif