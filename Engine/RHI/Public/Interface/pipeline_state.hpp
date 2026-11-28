#pragma once
#include <vector>
#include "enums/rasterizer_state.hpp"
#include "Interface/viewport.hpp"
namespace RHI
{
	

	struct GraphicsPipelineDynamicState
	{
		std::vector<Viewport> Viewports;
		std::vector<Scissor> Scissors;

		BlendConstant BlendingConstants;
		CullModeFlags CullingFlags;
		FrontFace Face;
		PrimitiveTopology Topology;
		DepthOperator DepthCompareOperator;

		StencilFaceState StencilFrontFaceState;
		StencilFaceState StencilBackFaceState;

		DepthBias DepthStateBias;

		bool DepthTestEnabled;
		bool DepthWriteEnabled;
		bool DepthBiasEnabled;
		bool StencilTestEnabled;

	};
}