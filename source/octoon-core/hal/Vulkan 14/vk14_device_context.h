#ifndef OCTOON_VK14_DEVICE_CONTEXT_H_
#define OCTOON_VK14_DEVICE_CONTEXT_H_

#include "../Vulkan Common/vk_device_context.h"
#include "../Vulkan Common/vk_swapchain.h"

namespace octoon
{
	namespace hal
	{
		class VK14DeviceContext final : public VKDeviceContext
		{
			OctoonDeclareSubClass(VK14DeviceContext, VKDeviceContext)
		public:
			VK14DeviceContext() noexcept;
			virtual ~VK14DeviceContext() noexcept;

			bool setup(const GraphicsContextDesc& desc) noexcept;
			void close() noexcept;

			void renderBegin() noexcept override;
			void renderEnd() noexcept override;

			void setViewport(std::uint32_t i, const math::float4& viewport) noexcept override;
			const math::float4& getViewport(std::uint32_t i) const noexcept override;

			void setScissor(std::uint32_t i, const math::uint4& scissor) noexcept override;
			const math::uint4& getScissor(std::uint32_t i) const noexcept override;

			void setStencilCompareMask(StencilFaceFlags face, std::uint32_t mask) noexcept override;
			std::uint32_t getStencilCompareMask(StencilFaceFlags face) noexcept override;

			void setStencilReference(StencilFaceFlags face, std::uint32_t reference) noexcept override;
			std::uint32_t getStencilReference(StencilFaceFlags face) noexcept override;

			void setStencilWriteMask(StencilFaceFlags face, std::uint32_t mask) noexcept override;
			std::uint32_t getStencilWriteMask(StencilFaceFlags face) noexcept override;

			void setRenderPipeline(const GraphicsPipelinePtr& pipeline) noexcept override;
			GraphicsPipelinePtr getRenderPipeline() const noexcept override;

			void setDescriptorSet(const GraphicsDescriptorSetPtr& descriptorSet) noexcept override;
			GraphicsDescriptorSetPtr getDescriptorSet() const noexcept override;

			void setVertexBufferData(std::uint32_t i, const GraphicsDataPtr& data, std::intptr_t offset) noexcept override;
			GraphicsDataPtr getVertexBufferData(std::uint32_t i) const noexcept override;

			void setIndexBufferData(const GraphicsDataPtr& data, std::intptr_t offset, IndexFormat indexType) noexcept override;
			GraphicsDataPtr getIndexBufferData() const noexcept override;

			void generateMipmap(const std::shared_ptr<GraphicsTexture>& texture) noexcept override;

			void setFramebuffer(const GraphicsFramebufferPtr& target) noexcept override;
			void clearFramebuffer(std::uint32_t i, ClearFlags flags, const math::float4& color, float depth, std::int32_t stencil) noexcept override;
			void discardFramebuffer(const GraphicsFramebufferPtr& src, ClearFlags flags = ClearFlagBits::AllBit) noexcept override;
			void blitFramebuffer(const GraphicsFramebufferPtr& src, const math::float4& v1, const GraphicsFramebufferPtr& dest, const math::float4& v2, SamplerFilter filter) noexcept override;
			void readFramebuffer(std::uint32_t i, const std::shared_ptr<GraphicsTexture>& texture, std::uint32_t miplevel, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) noexcept override;
			void readFramebufferToCube(std::uint32_t i, std::uint32_t face, const std::shared_ptr<GraphicsTexture>& texture, std::uint32_t miplevel, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) noexcept override;
			GraphicsFramebufferPtr getFramebuffer() const noexcept override;

			void draw(std::uint32_t numVertices, std::uint32_t numInstances, std::uint32_t startVertice, std::uint32_t startInstances) noexcept override;
			void drawIndexed(std::uint32_t numIndices, std::uint32_t numInstances, std::uint32_t startIndice, std::uint32_t startVertice, std::uint32_t startInstances) noexcept override;
			void drawIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept override;
			void drawIndexedIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept override;

			void present() noexcept override;

			VkCommandBuffer getCommandBuffer() const noexcept override;
			VkCommandPool getCommandPool() const noexcept override;

			// 获取交换链
			std::shared_ptr<VulkanSwapchain> getSwapchain() const noexcept;

		protected:
			bool beginCommandBuffer() noexcept override;
			bool endCommandBuffer() noexcept override;
			bool submitCommandBuffer() noexcept override;
			bool beginRenderPass() noexcept;
			bool endRenderPass() noexcept;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VK14DeviceContext(const VK14DeviceContext&) noexcept = delete;
			VK14DeviceContext& operator=(const VK14DeviceContext&) noexcept = delete;

		private:
			VkCommandBuffer _commandBuffer;
			VkCommandPool _commandPool;
			std::vector<math::float4> _viewports;
			std::vector<math::uint4> _scissors;
			std::uint32_t _stencilCompareMask[2];
			std::uint32_t _stencilReference[2];
			std::uint32_t _stencilWriteMask[2];
			GraphicsPipelinePtr _pipeline;
			GraphicsDescriptorSetPtr _descriptorSet;
			std::vector<GraphicsDataPtr> _vertexBuffers;
			GraphicsDataPtr _indexBuffer;
			GraphicsFramebufferPtr _framebuffer;
			GraphicsDeviceWeakPtr _deviceRef;
			std::weak_ptr<VulkanSwapchain> _swapchain;
			uint32_t _currentImageIndex;
		};
	}
}

#endif