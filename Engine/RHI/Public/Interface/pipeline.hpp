#pragma once
#include "RHI.hpp"
#include "Interface/rhi_device_object.hpp"
namespace RHI
{
	enum class PipelineType;
	class VulkanPipeline;

	class NINO_RHI_API Pipeline : public RHIDeviceObject
	{
	public :
		Pipeline(Device* inDevice,PipelineType inPipelineType);
		PipelineType GetPipelineType() const;

		virtual VulkanPipeline& API_VULKAN();
	protected :
		const PipelineType pipelineType;
	};
}