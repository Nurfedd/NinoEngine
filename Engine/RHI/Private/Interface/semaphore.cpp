#include "Interface/semaphore.hpp"
#include <stdexcept>

namespace RHI
{
	Semaphore::Semaphore(Device* inDevice, const SemaphoreDesc& inDesc) :
		RHIDeviceObject(inDevice),
		desc(inDesc)
	{
	}

	bool Semaphore::IsBinary() const
	{
		return desc.Type == SemaphoreType::Binary;
	}

	VulkanSemaphore& Semaphore::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanSemaphore");
	}
}
