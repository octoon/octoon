#include "vk14_device_context.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubInterface(VK14DeviceContext, VKDeviceContext, "VK14DeviceContext")

		VK14DeviceContext::VK14DeviceContext() noexcept
			: _commandBuffer(VK_NULL_HANDLE)
			, _commandPool(VK_NULL_HANDLE)
		{
			_stencilCompareMask[0] = _stencilCompareMask[1] = 0;
			_stencilReference[0] = _stencilReference[1] = 0;
			_stencilWriteMask[0] = _stencilWriteMask[1] = 0;
		}

		VK14DeviceContext::~VK14DeviceContext() noexcept
		{
			this->close();
		}

		bool
		VK14DeviceContext::setup(const GraphicsContextDesc& desc) noexcept
		{
			// TODO: Create command buffer from command pool
			return true;
		}

		void
		VK14DeviceContext::close() noexcept
		{
			// TODO: Cleanup command buffer
		}

		void
		VK14DeviceContext::renderBegin() noexcept
		{
			// TODO: Begin render pass
		}

		void
		VK14DeviceContext::renderEnd() noexcept
		{
			// TODO: End render pass
		}

		void
		VK14DeviceContext::setViewport(std::uint32_t i, const math::float4& viewport) noexcept
		{
			if (i < _viewports.size())
				_viewports[i] = viewport;
			else
			{
				_viewports.resize(i + 1);
				_viewports[i] = viewport;
			}
		}

		const math::float4&
		VK14DeviceContext::getViewport(std::uint32_t i) const noexcept
		{
			static math::float4 empty(0, 0, 0, 0);
			if (i < _viewports.size())
				return _viewports[i];
			return empty;
		}

		void
		VK14DeviceContext::setScissor(std::uint32_t i, const math::uint4& scissor) noexcept
		{
			if (i < _scissors.size())
				_scissors[i] = scissor;
			else
			{
				_scissors.resize(i + 1);
				_scissors[i] = scissor;
			}
		}

		const math::uint4&
		VK14DeviceContext::getScissor(std::uint32_t i) const noexcept
		{
			static math::uint4 empty(0, 0, 0, 0);
			if (i < _scissors.size())
				return _scissors[i];
			return empty;
		}

		// TODO: Implement all other methods...
		// For now, adding minimal implementations to resolve abstract class errors

		void VK14DeviceContext::setStencilCompareMask(StencilFaceFlags face, std::uint32_t mask) noexcept {}
		std::uint32_t VK14DeviceContext::getStencilCompareMask(StencilFaceFlags face) noexcept { return 0; }
		void VK14DeviceContext::setStencilReference(StencilFaceFlags face, std::uint32_t reference) noexcept {}
		std::uint32_t VK14DeviceContext::getStencilReference(StencilFaceFlags face) noexcept { return 0; }
		void VK14DeviceContext::setStencilWriteMask(StencilFaceFlags face, std::uint32_t mask) noexcept {}
		std::uint32_t VK14DeviceContext::getStencilWriteMask(StencilFaceFlags face) noexcept { return 0; }
		void VK14DeviceContext::setRenderPipeline(const GraphicsPipelinePtr& pipeline) noexcept { _pipeline = pipeline; }
		GraphicsPipelinePtr VK14DeviceContext::getRenderPipeline() const noexcept { return _pipeline; }
		void VK14DeviceContext::setDescriptorSet(const GraphicsDescriptorSetPtr& descriptorSet) noexcept { _descriptorSet = descriptorSet; }
		GraphicsDescriptorSetPtr VK14DeviceContext::getDescriptorSet() const noexcept { return _descriptorSet; }
		void VK14DeviceContext::setVertexBufferData(std::uint32_t i, const GraphicsDataPtr& data, std::intptr_t offset) noexcept {}
		GraphicsDataPtr VK14DeviceContext::getVertexBufferData(std::uint32_t i) const noexcept { return nullptr; }
		void VK14DeviceContext::setIndexBufferData(const GraphicsDataPtr& data, std::intptr_t offset, IndexFormat indexType) noexcept { _indexBuffer = data; }
		GraphicsDataPtr VK14DeviceContext::getIndexBufferData() const noexcept { return _indexBuffer; }
		void VK14DeviceContext::generateMipmap(const std::shared_ptr<GraphicsTexture>& texture) noexcept {}
		void VK14DeviceContext::setFramebuffer(const GraphicsFramebufferPtr& target) noexcept { _framebuffer = target; }
		void VK14DeviceContext::clearFramebuffer(std::uint32_t i, ClearFlags flags, const math::float4& color, float depth, std::int32_t stencil) noexcept {}
		void VK14DeviceContext::discardFramebuffer(const GraphicsFramebufferPtr& src, ClearFlags flags) noexcept {}
		void VK14DeviceContext::blitFramebuffer(const GraphicsFramebufferPtr& src, const math::float4& v1, const GraphicsFramebufferPtr& dest, const math::float4& v2, SamplerFilter filter) noexcept {}
		void VK14DeviceContext::readFramebuffer(std::uint32_t i, const std::shared_ptr<GraphicsTexture>& texture, std::uint32_t miplevel, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) noexcept {}
		void VK14DeviceContext::readFramebufferToCube(std::uint32_t i, std::uint32_t face, const std::shared_ptr<GraphicsTexture>& texture, std::uint32_t miplevel, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height) noexcept {}
		GraphicsFramebufferPtr VK14DeviceContext::getFramebuffer() const noexcept { return _framebuffer; }
		void VK14DeviceContext::draw(std::uint32_t numVertices, std::uint32_t numInstances, std::uint32_t startVertice, std::uint32_t startInstances) noexcept {}
		void VK14DeviceContext::drawIndexed(std::uint32_t numIndices, std::uint32_t numInstances, std::uint32_t startIndice, std::uint32_t startVertice, std::uint32_t startInstances) noexcept {}
		void VK14DeviceContext::drawIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept {}
		void VK14DeviceContext::drawIndexedIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept {}
		void VK14DeviceContext::present() noexcept {}

		VkCommandBuffer
		VK14DeviceContext::getCommandBuffer() const noexcept
		{
			return _commandBuffer;
		}

		VkCommandPool
		VK14DeviceContext::getCommandPool() const noexcept
		{
			return _commandPool;
		}

		bool
		VK14DeviceContext::beginCommandBuffer() noexcept
		{
			// TODO: Begin command buffer recording
			return true;
		}

		bool
		VK14DeviceContext::endCommandBuffer() noexcept
		{
			// TODO: End command buffer recording
			return true;
		}

		bool
		VK14DeviceContext::submitCommandBuffer() noexcept
		{
			// TODO: Submit command buffer to queue
			return true;
		}

		void
		VK14DeviceContext::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_deviceRef = device;
		}

		GraphicsDevicePtr
		VK14DeviceContext::getDevice() const noexcept
		{
			return _deviceRef.lock();
		}
	}
}