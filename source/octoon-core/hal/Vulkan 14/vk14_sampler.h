#ifndef OCTOON_VK14_SAMPLER_H_
#define OCTOON_VK14_SAMPLER_H_

#include "vk14_types.h"
#include <octoon/hal/graphics_sampler.h>

namespace octoon
{
	namespace hal
	{
		class VK14Sampler final : public GraphicsSampler
		{
			OctoonDeclareSubClass(VK14Sampler, GraphicsSampler)
		public:
			VK14Sampler() noexcept;
			~VK14Sampler() noexcept;

			bool setup(const GraphicsSamplerDesc& desc) noexcept;
			void close() noexcept;

			VkSampler getSampler() const noexcept;

			const GraphicsSamplerDesc& getSamplerDesc() const noexcept override;

		private:
			friend class VK14Device;
			void setDevice(const GraphicsDevicePtr& device) noexcept;
			GraphicsDevicePtr getDevice() const noexcept override;

		private:
			VkSampler sampler_;
			GraphicsSamplerDesc samplerDesc_;
			GraphicsDeviceWeakPtr device_;
		};
	}
}

#endif