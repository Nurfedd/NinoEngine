#include "Interface/descriptor_pool.hpp"
#include "Interface/descriptor_set.hpp"
#include <stdexcept>

namespace RHI
{
	DescriptorPool::DescriptorPool(Device* inDevice, const DescriptorPoolDesc& inDesc) :
		RHIDeviceObject(inDevice),
		desc(inDesc)
	{
	}

	VulkanDescriptorPool& DescriptorPool::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanDescriptorPool");
	}
}
