#include "Interface/fence.hpp"
#include <stdexcept>

namespace RHI
{
	Fence::Fence(Device* inDevice, const FenceDesc& inDesc) :
		RHIDeviceObject(inDevice),
		desc(inDesc)
	{
	}

	VulkanFence& Fence::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanFence");
	}
}
