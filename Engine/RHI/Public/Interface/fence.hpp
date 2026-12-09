#pragma once

#include "Interface/rhi_device_object.hpp"
#include <cstdint>

namespace RHI
{
	class VulkanFence;

	struct FenceDesc
	{
	public :
		FenceDesc() = default;
		FenceDesc(bool inSignaled) :
			Signaled(inSignaled)
		{
		}

	public :
		bool Signaled = true;
	};

	class Fence : public RHIDeviceObject
	{
	public :
		Fence(Device* inDevice, const FenceDesc& inDesc);
		~Fence() override = default;

		virtual bool IsReady() = 0;
		virtual void Reset() = 0;
		virtual void Wait(uint64_t inTimeout = UINT64_MAX) = 0;

		virtual VulkanFence& API_VULKAN();

	protected :
		FenceDesc desc;
	};
}
