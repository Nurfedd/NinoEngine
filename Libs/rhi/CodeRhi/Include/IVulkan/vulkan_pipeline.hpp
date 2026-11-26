#pragma once
#include "vulkan/vulkan.h"
#include "Interface/pipeline.hpp"
#include <variant>
namespace rhi {
	class VulkanDevice;

	class VulkanPipeline : public Pipeline 
	{
	public :
		VulkanPipeline(Device* inDevice, GraphicsPipelineCreateInfo graphicsPipelineCreateInfo, bool buildHandle = true);
		VulkanPipeline& API_VULKAN()  override { return *(this); };
	protected :
		void DestroyGpuHandle() override;
		void BuildGraphicsGpuHandle(const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo) override;
	private :
		VulkanDevice& vulkanDevice;
		VkPipeline pipelineHandle = VK_NULL_HANDLE;
	};
}