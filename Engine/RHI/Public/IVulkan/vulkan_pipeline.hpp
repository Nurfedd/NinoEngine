#pragma once
#include "Interface/pipeline.hpp"
#include "vulkan/vulkan.h"
namespace RHI
{
	// Yes the VkPipeline must be provided from external source, 
	// the reason is VkCreateGraphicsPipeline make it possible to create multiple in a single call
	class VulkanPipeline : public Pipeline
	{
	public :
		VulkanPipeline(Device* inDevice, PipelineType inPipelineType, VkPipeline inPipelineHandle);
		~VulkanPipeline() override;
		VulkanPipeline& API_VULKAN() override;
		
	private :
		const VkPipeline pipeline = VK_NULL_HANDLE;
	};
}