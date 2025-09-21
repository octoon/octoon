#include "vk14_device_context.h"
#include "vk14_device.h"
#include "vk14_pipeline.h"
#include <iostream>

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
			_currentImageIndex = 0;
		}

		VK14DeviceContext::~VK14DeviceContext() noexcept
		{
			this->close();
		}

		bool
		VK14DeviceContext::setup(const GraphicsContextDesc& desc) noexcept
		{
			auto device = _deviceRef.lock();
			if (!device)
				return false;

			auto vk14Device = device->downcast_pointer<VK14Device>();
			if (!vk14Device)
				return false;

			// 获取交换链
			auto swapchain = desc.getSwapchain();
			if (swapchain)
			{
				auto vulkanSwapchain = swapchain->downcast_pointer<VulkanSwapchain>();
				if (vulkanSwapchain)
				{
					_swapchain = vulkanSwapchain;
				}
			}

			// 获取命令池
			_commandPool = vk14Device->getCommandPool();
			if (_commandPool == VK_NULL_HANDLE)
				return false;

			// 分配命令缓冲区
			VkCommandBufferAllocateInfo allocInfo = {};
			allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
			allocInfo.commandPool = _commandPool;
			allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
			allocInfo.commandBufferCount = 1;

			if (vkAllocateCommandBuffers(vk14Device->getDevice(), &allocInfo, &_commandBuffer) != VK_SUCCESS)
			{
				std::cerr << "Failed to allocate command buffer!" << std::endl;
				return false;
			}

			return true;
		}

		void
		VK14DeviceContext::close() noexcept
		{
			if (_commandBuffer != VK_NULL_HANDLE && _commandPool != VK_NULL_HANDLE)
			{
				auto device = _deviceRef.lock();
				if (device)
				{
					auto vk14Device = device->downcast_pointer<VK14Device>();
					if (vk14Device)
					{
						vkFreeCommandBuffers(vk14Device->getDevice(), _commandPool, 1, &_commandBuffer);
					}
				}
				_commandBuffer = VK_NULL_HANDLE;
			}
		}

		void
		VK14DeviceContext::renderBegin() noexcept
		{
			// 开始命令缓冲区记录
			this->beginCommandBuffer();

			// 开始渲染通道
			this->beginRenderPass();
		}

		void
		VK14DeviceContext::renderEnd() noexcept
		{
			// 结束渲染通道
			this->endRenderPass();

			// 结束命令缓冲区记录并提交
			this->endCommandBuffer();
			this->submitCommandBuffer();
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
		void VK14DeviceContext::draw(std::uint32_t numVertices, std::uint32_t numInstances, std::uint32_t startVertice, std::uint32_t startInstances) noexcept
		{
			if (_commandBuffer != VK_NULL_HANDLE)
			{
				// 绑定渲染管线
				if (_pipeline)
				{
					auto vk14Pipeline = _pipeline->downcast_pointer<VK14Pipeline>();
					if (vk14Pipeline)
					{
						vkCmdBindPipeline(_commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, vk14Pipeline->getPipeline());
					}
				}

				// 执行绘制命令
				vkCmdDraw(_commandBuffer, numVertices, numInstances, startVertice, startInstances);
			}
		}
		void VK14DeviceContext::drawIndexed(std::uint32_t numIndices, std::uint32_t numInstances, std::uint32_t startIndice, std::uint32_t startVertice, std::uint32_t startInstances) noexcept {}
		void VK14DeviceContext::drawIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept {}
		void VK14DeviceContext::drawIndexedIndirect(const GraphicsDataPtr& data, std::size_t offset, std::uint32_t drawCount, std::uint32_t stride) noexcept {}
		void VK14DeviceContext::present() noexcept
		{
			// 获取当前交换链
			auto swapchain = getSwapchain();
			if (!swapchain)
				return;

			// 检查是否需要重建交换链
			if (swapchain->needsRecreation())
			{
				if (!swapchain->recreateSwapchain())
				{
					std::cerr << "Failed to recreate swapchain!" << std::endl;
					return;
				}
			}

			// 获取下一个图像索引
			uint32_t imageIndex = 0;
			if (!swapchain->acquireNextImage(imageIndex))
			{
				// 如果获取失败，可能需要重建交换链
				if (swapchain->needsRecreation())
				{
					if (swapchain->recreateSwapchain())
					{
						// 重建成功，尝试再次获取图像
						if (!swapchain->acquireNextImage(imageIndex))
						{
							std::cerr << "Failed to acquire next image after recreation!" << std::endl;
							return;
						}
					}
					else
					{
						std::cerr << "Failed to recreate swapchain after acquire failure!" << std::endl;
						return;
					}
				}
				else
				{
					std::cerr << "Failed to acquire next image!" << std::endl;
					return;
				}
			}

			// 呈现图像
			if (!swapchain->presentImage(imageIndex))
			{
				// 如果呈现失败且需要重建，标记下次重建
				if (swapchain->needsRecreation())
				{
					std::cerr << "Swapchain needs recreation after present failure." << std::endl;
				}
				else
				{
					std::cerr << "Failed to present image!" << std::endl;
				}
			}
		}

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
			if (_commandBuffer == VK_NULL_HANDLE)
				return false;

			VkCommandBufferBeginInfo beginInfo = {};
			beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
			beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

			if (vkBeginCommandBuffer(_commandBuffer, &beginInfo) != VK_SUCCESS)
			{
				std::cerr << "Failed to begin recording command buffer!" << std::endl;
				return false;
			}

			return true;
		}

		bool
		VK14DeviceContext::endCommandBuffer() noexcept
		{
			if (_commandBuffer == VK_NULL_HANDLE)
				return false;

			if (vkEndCommandBuffer(_commandBuffer) != VK_SUCCESS)
			{
				std::cerr << "Failed to record command buffer!" << std::endl;
				return false;
			}

			return true;
		}

		bool
		VK14DeviceContext::submitCommandBuffer() noexcept
		{
			if (_commandBuffer == VK_NULL_HANDLE)
				return false;

			auto device = _deviceRef.lock();
			if (!device)
				return false;

			auto vk14Device = device->downcast_pointer<VK14Device>();
			if (!vk14Device)
				return false;

			auto swapchain = getSwapchain();
			if (!swapchain)
				return false;

			// 设置同步信号量
			VkSemaphore waitSemaphores[] = {swapchain->getImageAvailableSemaphore()};
			VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
			VkSemaphore signalSemaphores[] = {swapchain->getRenderFinishedSemaphore()};

			VkSubmitInfo submitInfo = {};
			submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
			submitInfo.waitSemaphoreCount = 1;
			submitInfo.pWaitSemaphores = waitSemaphores;
			submitInfo.pWaitDstStageMask = waitStages;
			submitInfo.commandBufferCount = 1;
			submitInfo.pCommandBuffers = &_commandBuffer;
			submitInfo.signalSemaphoreCount = 1;
			submitInfo.pSignalSemaphores = signalSemaphores;

			VkQueue graphicsQueue = vk14Device->getGraphicsQueue();
			if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE) != VK_SUCCESS)
			{
				std::cerr << "Failed to submit command buffer!" << std::endl;
				return false;
			}

			// 呈现图像
			if (!swapchain->presentImage(_currentImageIndex))
			{
				std::cerr << "Failed to present image!" << std::endl;
				return false;
			}

			// 等待呈现队列空闲
			VkQueue presentQueue = vk14Device->getPresentQueue();
			vkQueueWaitIdle(presentQueue);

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

		std::shared_ptr<VulkanSwapchain>
		VK14DeviceContext::getSwapchain() const noexcept
		{
			return _swapchain.lock();
		}

		bool
		VK14DeviceContext::beginRenderPass() noexcept
		{
			if (_commandBuffer == VK_NULL_HANDLE)
				return false;

			// 获取当前管线的渲染通道
			if (!_pipeline)
				return false;

			auto vk14Pipeline = _pipeline->downcast_pointer<VK14Pipeline>();
			if (!vk14Pipeline)
				return false;

			VkRenderPass renderPass = vk14Pipeline->getRenderPass();
			if (renderPass == VK_NULL_HANDLE)
				return false;

			// 获取交换链
			auto swapchain = getSwapchain();
			if (!swapchain)
				return false;

			// 确保交换链有framebuffers
			if (swapchain->getImageCount() == 0) {
				if (!swapchain->createFramebuffers(renderPass))
					return false;
			}

			// 获取下一个图像索引
			if (!swapchain->acquireNextImage(_currentImageIndex))
				return false;

			VkFramebuffer framebuffer = swapchain->getFramebuffer(_currentImageIndex);
			if (framebuffer == VK_NULL_HANDLE)
				return false;

			// 开始渲染通道
			VkRenderPassBeginInfo renderPassInfo = {};
			renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
			renderPassInfo.renderPass = renderPass;
			renderPassInfo.framebuffer = framebuffer;
			renderPassInfo.renderArea.offset = {0, 0};
			renderPassInfo.renderArea.extent = swapchain->getImageExtent();

			VkClearValue clearColor = {{{0.0f, 0.2f, 0.4f, 1.0f}}}; // 深蓝色背景
			renderPassInfo.clearValueCount = 1;
			renderPassInfo.pClearValues = &clearColor;

			vkCmdBeginRenderPass(_commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

			return true;
		}

		bool
		VK14DeviceContext::endRenderPass() noexcept
		{
			if (_commandBuffer == VK_NULL_HANDLE)
				return false;

			vkCmdEndRenderPass(_commandBuffer);

			return true;
		}
	}
}