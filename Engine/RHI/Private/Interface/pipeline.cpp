#include "Interface/pipeline.hpp"
#include "Interface/pipeline_builder.hpp"
#include <exception>

namespace RHI
{
	Pipeline::Pipeline(Device* inDevice, PipelineType inPipelineType)
		: RHIDeviceObject(inDevice),pipelineType(inPipelineType)
	{

	}

	PipelineType Pipeline::GetPipelineType() const
	{
		return pipelineType;
	}

	VulkanPipeline& Pipeline::API_VULKAN()
	{
		throw std::exception("Bad API Call: object is not a VulkanPipeline");
	}
}