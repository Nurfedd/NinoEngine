#pragma once

#include "Interface/rhi_device_object.hpp"
#include "enums/input_fomat.hpp"
#include <memory>
#include <vector>
#include <cstdint>

namespace RHI
{
	class SetLayout;
	class DescriptorSet;
	class VulkanDescriptorPool;

	struct DescriptorPoolDesc
	{
	public :
		DescriptorPoolDesc() = default;
		DescriptorPoolDesc(std::vector<SetLayout*> inLayouts, uint32_t inMaxSets) :
			Layouts(std::move(inLayouts)),
			MaxSets(inMaxSets)
		{
		}

	public :
		std::vector<SetLayout*> Layouts;
		uint32_t MaxSets = 0;
	};

	class DescriptorPool : public RHIDeviceObject
	{
	public :
		DescriptorPool(Device* inDevice, const DescriptorPoolDesc& inDesc);
		~DescriptorPool() override = default;

		virtual std::vector<DescriptorSet*> AllocateSets(SetLayout** inLayouts, uint32_t inSetCount, uint32_t* inVariableCounts = nullptr) = 0;
		virtual void Reset() = 0;

		virtual VulkanDescriptorPool& API_VULKAN();

	protected :
		std::vector<std::unique_ptr<DescriptorSet>> allocatedSets;
		DescriptorPoolDesc desc;
	};
}
