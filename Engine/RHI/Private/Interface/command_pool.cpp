#include "Interface/command_pool.hpp"
#include <stdexcept>

namespace RHI
{
	CommandPool::CommandPool(Device* inDevice, const CommandPoolDesc& inDesc) :
		RHIDeviceObject(inDevice),
		desc(inDesc),
		queue(inDesc.Queue)
	{
	}

	VulkanCommandPool& CommandPool::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanCommandPool");
	}
}

