#include "IVulkan/enums/vulkan_rasterizer_state.hpp"

namespace RHI 
{
	VkPolygonMode ToVulkanPolygonMode(PolygonMode polygonMode) 
	{
		return gPolygonModeToVk[static_cast<uint32_t>(polygonMode)];
	}

	PolygonMode FromVulkanPolygonMode(VkPolygonMode vkPolygonMode) 
	{
		switch (vkPolygonMode) 
		{
		case VK_POLYGON_MODE_FILL:  return PolygonMode::Fill;
		case VK_POLYGON_MODE_LINE:  return PolygonMode::Line;
		case VK_POLYGON_MODE_POINT: return PolygonMode::Point;
		default: return PolygonMode::Fill;
		}
	}

	VkPrimitiveTopology ToVulkanPrimitiveTopology(PrimitiveTopology primitiveTopology)
	{
		switch (primitiveTopology)
		{
		case PrimitiveTopology::PointList:
			return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
		case PrimitiveTopology::LineList:
			return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
		case PrimitiveTopology::LineStrip:
			return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
		case PrimitiveTopology::TriangleList:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		case PrimitiveTopology::TriangleStrip:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
		case PrimitiveTopology::TriangleFan:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
		}
	}

	VkCompareOp ToVulkanCompareOp(DepthOperator depthOperator)
	{
		switch (depthOperator)
		{
		case DepthOperator::Never:
			return VK_COMPARE_OP_NEVER;
		case DepthOperator::Less:
			return VK_COMPARE_OP_LESS;
		case DepthOperator::Equal:
			return VK_COMPARE_OP_EQUAL;
		case DepthOperator::LessOrEqual:
			return VK_COMPARE_OP_LESS_OR_EQUAL;
		case DepthOperator::Greater:
			return VK_COMPARE_OP_GREATER;
		case DepthOperator::NotEqual:
			return VK_COMPARE_OP_NOT_EQUAL;
		case DepthOperator::GreaterOrEqual:
			return VK_COMPARE_OP_GREATER_OR_EQUAL;
		case DepthOperator::Always:
			return VK_COMPARE_OP_ALWAYS;
		}
	}

	VkStencilOp ToVulkanStencilOp(StencilOperator stencilOperator)
	{
		switch (stencilOperator)
		{
		case StencilOperator::Keep:
			return VK_STENCIL_OP_KEEP;
		case StencilOperator::Zero:
			return VK_STENCIL_OP_ZERO;
		case StencilOperator::Replace:
			return VK_STENCIL_OP_REPLACE;
		case StencilOperator::IncrementAndClamp:
			return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
		case StencilOperator::DecrementAndClamp:
			return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
		case StencilOperator::Invert:
			return VK_STENCIL_OP_INVERT;
		case StencilOperator::IncrementAndWarp:
			return VK_STENCIL_OP_INCREMENT_AND_WRAP;
		case StencilOperator::DecrementAndWarp:
			return VK_STENCIL_OP_DECREMENT_AND_WRAP;
		}
	}

	VkFrontFace ToVulkanFrontFace(FrontFace frontFace)
	{
		return gFrontFaceToVk[static_cast<uint32_t>(frontFace)];
	}

	FrontFace FromVulkanFrontFace(VkFrontFace vkFrontFace) 
	{
		switch (vkFrontFace) 
		{
		case VK_FRONT_FACE_CLOCKWISE: return FrontFace::Clockwise;
		case VK_FRONT_FACE_COUNTER_CLOCKWISE: return FrontFace::CounterClockwise;
		default: return FrontFace::Clockwise;
		}
	}

	VkCullModeFlags ToVulkanCullModeFlags(CullModeFlags cullModeFlags) 
	{
		VkCullModeFlags flags = 0;

		if (HasFlag(cullModeFlags, CullModeFlags::BackFace))
			flags |= VK_CULL_MODE_BACK_BIT;

		if (HasFlag(cullModeFlags, CullModeFlags::FrontFace))
			flags |= VK_CULL_MODE_FRONT_BIT;

		return flags;
	}

	CullModeFlags FromVulkanCullModeFlags(VkCullModeFlags vkCullModeFlags) 
	{
		CullModeFlags flags = CullModeFlags::None;
		
		if (vkCullModeFlags & VK_CULL_MODE_BACK_BIT)
			flags |= CullModeFlags::BackFace;

		if (vkCullModeFlags & VK_CULL_MODE_FRONT_BIT)
			flags |= CullModeFlags::FrontFace;

		return flags;
	}
	VkBlendFactor ToVulkanBlendFactor(BlendFactor blendFactor)
	{
		switch (blendFactor)
		{
		case BlendFactor::Zero:                  return VK_BLEND_FACTOR_ZERO;
		case BlendFactor::One:                   return VK_BLEND_FACTOR_ONE;
		case BlendFactor::SrcColor:              return VK_BLEND_FACTOR_SRC_COLOR;
		case BlendFactor::OneMinusSrcColor:      return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
		case BlendFactor::DstColor:              return VK_BLEND_FACTOR_DST_COLOR;
		case BlendFactor::OneMinusDstColor:      return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
		case BlendFactor::SrcAlpha:              return VK_BLEND_FACTOR_SRC_ALPHA;
		case BlendFactor::OneMinusSrcAlpha:      return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
		case BlendFactor::DstAlpha:              return VK_BLEND_FACTOR_DST_ALPHA;
		case BlendFactor::OneMinusDstAlpha:      return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
		case BlendFactor::ConstantColor:         return VK_BLEND_FACTOR_CONSTANT_COLOR;
		case BlendFactor::OneMinusConstantColor: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
		case BlendFactor::ConstantAlpha:         return VK_BLEND_FACTOR_CONSTANT_ALPHA;
		case BlendFactor::OneMinusConstantAlpha: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
		case BlendFactor::SrcAlphaSaturate:      return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
		}

		return VK_BLEND_FACTOR_ONE;
	}

	VkBlendOp ToVulkanBlendOp(BlendOp blendOp)
	{
		switch (blendOp)
		{
		case BlendOp::Add:             return VK_BLEND_OP_ADD;
		case BlendOp::Subtract:        return VK_BLEND_OP_SUBTRACT;
		case BlendOp::ReverseSubtract: return VK_BLEND_OP_REVERSE_SUBTRACT;
		case BlendOp::Min:             return VK_BLEND_OP_MIN;
		case BlendOp::Max:             return VK_BLEND_OP_MAX;
		}
		return VK_BLEND_OP_ADD;
	}
	VkSampleCountFlags ToVulkanSamplesCountFlags(SamplesCount sampleCount)
	{
		VkSampleCountFlags result = 0;

		if (HasFlag(sampleCount, SamplesCount::X1))  result |= VK_SAMPLE_COUNT_1_BIT;
		if (HasFlag(sampleCount, SamplesCount::X2))  result |= VK_SAMPLE_COUNT_2_BIT;
		if (HasFlag(sampleCount, SamplesCount::X4))  result |= VK_SAMPLE_COUNT_4_BIT;
		if (HasFlag(sampleCount, SamplesCount::X8))  result |= VK_SAMPLE_COUNT_8_BIT;
		if (HasFlag(sampleCount, SamplesCount::X16)) result |= VK_SAMPLE_COUNT_16_BIT;
		if (HasFlag(sampleCount, SamplesCount::X32)) result |= VK_SAMPLE_COUNT_32_BIT;
		if (HasFlag(sampleCount, SamplesCount::X64)) result |= VK_SAMPLE_COUNT_64_BIT;

		return result;
	}

	VkSampleCountFlagBits ToVulkanSamplesCount(SamplesCount sampleCount)
	{
		switch (sampleCount)
		{
		case RHI::SamplesCount::X1:
			return VK_SAMPLE_COUNT_1_BIT;
		case RHI::SamplesCount::X2:
			return VK_SAMPLE_COUNT_2_BIT;
		case RHI::SamplesCount::X4:
			return VK_SAMPLE_COUNT_4_BIT;
		case RHI::SamplesCount::X8:
			return VK_SAMPLE_COUNT_8_BIT;
		case RHI::SamplesCount::X16:
			return VK_SAMPLE_COUNT_16_BIT;
		case RHI::SamplesCount::X32:
			return VK_SAMPLE_COUNT_32_BIT;
		case RHI::SamplesCount::X64:
			return VK_SAMPLE_COUNT_64_BIT;
		}
	}
}