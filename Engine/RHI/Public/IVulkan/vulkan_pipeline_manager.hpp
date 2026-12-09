#pragma once
#include "Interface/pipeline_manager.hpp"
#include "IVulkan/vulkan_pipeline_builder.hpp"

namespace RHI
{
	class VulkanPipelineManager;
	class VulkanDevice;
	struct GraphicsPipelineCreateInfo;

	class VulkanPipelineManager : public PipelineManager
	{

	protected :
		class VulkanPreparedPipeline : public PipelineManager::PreparedPipeline
		{
		public : 
			VulkanPreparedPipeline(VulkanDevice& vulkanDevice, const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo);
			VulkanPipelineBuilder vulkanPipelineBuilder;
		};

	protected :
		std::vector<PipelineResult> RequestGraphicsPipelines(const std::vector<PipelineRequest>& pipelineRequests) override;
		std::unique_ptr<PreparedPipeline> GetPreparedPipeline(const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo) override;
		
		std::vector<VulkanPreparedPipeline*> GetVulkanPreparedPipelinesFromPipelineRequest(const std::vector<PipelineRequest>& pipelineRequests);
	};
}