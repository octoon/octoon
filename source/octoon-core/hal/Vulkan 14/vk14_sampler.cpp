#include "vk14_sampler.h"
#include "vk14_device.h"

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14Sampler, GraphicsSampler, "VK14Sampler")

		VK14Sampler::VK14Sampler() noexcept
			: sampler_(VK_NULL_HANDLE)
		{
		}

		VK14Sampler::~VK14Sampler() noexcept
		{
			this->close();
		}

		bool
		VK14Sampler::setup(const GraphicsSamplerDesc& desc) noexcept
		{
			samplerDesc_ = desc;

			auto device = device_.lock();
			if (!device)
				return false;

			auto vk14Device = device->downcast_pointer<VK14Device>();
			if (!vk14Device)
				return false;

			VkSamplerCreateInfo samplerInfo = {};
			samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
			samplerInfo.magFilter = VK14Types::asFilter(desc.getSamplerMagFilter());
			samplerInfo.minFilter = VK14Types::asFilter(desc.getSamplerMinFilter());
			samplerInfo.addressModeU = VK14Types::asAddressMode(desc.getSamplerWrap());
			samplerInfo.addressModeV = VK14Types::asAddressMode(desc.getSamplerWrap());
			samplerInfo.addressModeW = VK14Types::asAddressMode(desc.getSamplerWrap());
			samplerInfo.anisotropyEnable = desc.getSamplerAnis() != GraphicsSamplerAnis::Anis0 ? VK_TRUE : VK_FALSE;
			samplerInfo.maxAnisotropy = static_cast<float>(desc.getSamplerAnis());
			samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
			samplerInfo.unnormalizedCoordinates = VK_FALSE;
			samplerInfo.compareEnable = VK_FALSE;
			samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
			samplerInfo.mipmapMode = VK14Types::asMipmapMode(desc.getSamplerMinFilter());

			if (vkCreateSampler(vk14Device->getDevice(), &samplerInfo, nullptr, &sampler_) != VK_SUCCESS)
			{
				this->close();
				return false;
			}

			return true;
		}

		void
		VK14Sampler::close() noexcept
		{
			if (sampler_ != VK_NULL_HANDLE)
			{
				auto device = device_.lock();
				if (device)
				{
					auto vk14Device = device->downcast_pointer<VK14Device>();
					if (vk14Device)
						vkDestroySampler(vk14Device->getDevice(), sampler_, nullptr);
				}
				sampler_ = VK_NULL_HANDLE;
			}
		}

		VkSampler
		VK14Sampler::getSampler() const noexcept
		{
			return sampler_;
		}

		const GraphicsSamplerDesc&
		VK14Sampler::getSamplerDesc() const noexcept
		{
			return samplerDesc_;
		}

		void
		VK14Sampler::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			device_ = device;
		}

		GraphicsDevicePtr
		VK14Sampler::getDevice() const noexcept
		{
			return device_.lock();
		}
	}
}