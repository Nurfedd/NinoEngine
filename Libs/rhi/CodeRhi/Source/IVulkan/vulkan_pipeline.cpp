#include "IVulkan/vulkan_pipeline.hpp"
#include "Volk/volk.h"
#include "IVulkan/vulkan_device.hpp"
#include "volk.h"
namespace rhi {
	VulkanPipeline::VulkanPipeline(Device* inDevice, GraphicsPipelineCreateInfo graphicsPipelineCreateInfo, bool buildHandle) 
		: Pipeline(inDevice,graphicsPipelineCreateInfo,buildHandle), vulkanDevice(inDevice->API_VULKAN())
	{
		
	}
	void VulkanPipeline::DestroyGpuHandle()
	{
		if (pipelineHandle != VK_NULL_HANDLE)
		{
			vkDestroyPipeline(vulkanDevice, pipelineHandle, nullptr);
		}
	}
	void VulkanPipeline::BuildGraphicsGpuHandle(const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo)
	{
		
	}
}