#pragma once

#include "Interface/rhi_resource.hpp"
#include "Interface/pipeline_state.hpp"
#include "Interface/vertex_layout.hpp"
#include "enums/format.hpp"
#include <cstddef>
#include <cstdint>
#include <variant>
namespace rhi
{
	class CommandBuffer;
	class Shader;


	class VulkanPipeline;
	

	enum class PipelineType
	{
		PT_Graphics,
		//PT_Compute
	};

	struct ColorAttachment
	{
		ColorBlendAttachment BlendAttachment;
		Format AttachmentFormat;
	};
	struct GraphicsPipelineCreateInfo
	{

		std::vector<VertexLayout> VertexLayouts;
		std::vector<ColorAttachment> ColorAttachment;
		
		Shader* VertexShader = nullptr;
		Shader* FragmentShader = nullptr;
		Shader* GeometryShader = nullptr;
	
		PolygonMode Polygon = PolygonMode::Fill;
		SamplesCount Samples = SamplesCount::X1;
		Format DepthFormat = Format::Undefined;
		Format StencilFormat = Format::Undefined;
	};

	

	class Pipeline : public RHIResource
	{
	public :
		Pipeline(Device* inDevice,GraphicsPipelineCreateInfo graphicsPipelineCreateInfo,bool buildHandle = true);
		~Pipeline() override = default;

		void BuildGpuHandle();
		virtual void DestroyGpuHandle() = 0;

		virtual VulkanPipeline& API_VULKAN();
	protected :
		virtual void BuildGraphicsGpuHandle(const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo) = 0;
	protected :
		std::variant<GraphicsPipelineCreateInfo> createInfo;
		const PipelineType pipelineType;
	
	};
}
