#include "Interface/pipeline.hpp"

namespace rhi
{
	
	Pipeline::Pipeline(Device* inDevice, GraphicsPipelineCreateInfo graphicsPipelineCreateInfo, bool buildHandle) 
		: RHIResource(inDevice), pipelineType(PipelineType::PT_Graphics), createInfo(graphicsPipelineCreateInfo)
	{
		if (buildHandle) BuildGpuHandle();
	}
	void Pipeline::BuildGpuHandle()
	{
		switch (pipelineType)
		{
		case PipelineType::PT_Graphics: BuildGraphicsGpuHandle(std::get<GraphicsPipelineCreateInfo>(createInfo));
		}
	}

	VulkanPipeline& Pipeline::API_VULKAN()
	{
		throw std::exception("Bad API Call: object is not a VulkanPipeline");
	}
}
