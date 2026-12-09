#pragma once

#include "Interface/pipeline_state.hpp"
#include "Interface/vertex_layout.hpp"
#include "enums/format.hpp"
#include <cstddef>
#include <cstdint>
#include <variant>
namespace RHI
{
	
	class Shader;

	enum class PipelineType
	{
		PT_Graphics
		
	};

	struct ColorAttachment
	{
		ColorBlendAttachment BlendAttachment;
		Format AttachmentFormat;
	};

	struct ShaderStageInfo
	{
		ShaderStageInfo(Shader* InModule,const char* InEntryPoint);
		Shader* Module = nullptr;
		const char* EntryPoint = "main";
	};
	struct GraphicsPipelineCreateInfo
	{
		std::vector<VertexLayout>    VertexLayouts;
		std::vector<ColorAttachment> ColorAttachments;

		ShaderStageInfo VertexShader;
		ShaderStageInfo FragmentShader;
		ShaderStageInfo GeometryShader;

		PrimitiveTopology TopologyClass = PrimitiveTopology::TriangleList;
		PolygonMode  Polygon = PolygonMode::Fill;
		SamplesCount Samples = SamplesCount::X1;
		bool         AlphaToCoverage = false;

		Format DepthFormat = Format::Undefined;
		Format StencilFormat = Format::Undefined;

		const char* DebugName = nullptr;
	};
}
