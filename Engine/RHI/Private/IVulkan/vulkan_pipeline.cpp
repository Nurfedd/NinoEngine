#include "IVulkan/vulkan_pipeline.hpp"
#include "IVulkan/vulkan_device.hpp"
#include "volk.h"
namespace RHI
{
	VulkanPipeline::VulkanPipeline(Device* inDevice, PipelineType inPipelineType, VkPipeline inPipelineHandle)
		: Pipeline(inDevice,inPipelineType),pipeline(inPipelineHandle)
	{
		
	}

	VulkanPipeline::~VulkanPipeline()
	{
		if (pipeline)
		{
			vkDestroyPipeline(device->API_VULKAN(), pipeline, nullptr);
		}
	}
	VulkanPipeline& VulkanPipeline::API_VULKAN()
	{
		return *(this);
	}
}