#include "Interface/sampler.hpp"
#include <stdexcept>

namespace RHI
{
	Sampler::Sampler(Device* inDevice, const SamplerDesc& inDesc) :
		RHIDeviceObject(inDevice),
		desc(inDesc)
	{
	}

	VulkanSampler& Sampler::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanSampler");
	}
}
