#include "IVulkan/vulkan_viewport.hpp"
#include "IVulkan/enums/vulkan_rasterizer_state.hpp"
#include "Interface/viewport.hpp"

namespace RHI
{
	VkViewport ToVulkanViewPort(const Viewport& viewport)
	{
		VkViewport vulkanViewport{};
		vulkanViewport.height = viewport.Height;
		vulkanViewport.maxDepth = viewport.MaxDepth;
		vulkanViewport.minDepth = viewport.MinDepth;
		vulkanViewport.width = viewport.Width;
		vulkanViewport.height = viewport.Height;
		vulkanViewport.x = viewport.X;
		vulkanViewport.y = viewport.Y;

		return vulkanViewport;
	}

	VkRect2D ToVulkanScissor(const Scissor& scissor)
	{
		VkRect2D vulkanScissor{};
		vulkanScissor.extent.height = scissor.Height;
		vulkanScissor.extent.width = scissor.Width;
		vulkanScissor.offset.x = scissor.X;
		vulkanScissor.offset.y = scissor.Y;

		return vulkanScissor;
	}
	VkPipelineColorBlendAttachmentState ToVulkanColorBlend(const ColorBlendAttachment& colorBlendAttachment)
	{
		VkPipelineColorBlendAttachmentState vulkanColorBlendAttachmentState{};
		vulkanColorBlendAttachmentState.alphaBlendOp = ToVulkanBlendOp(colorBlendAttachment.AlphaOp);
		vulkanColorBlendAttachmentState.blendEnable = colorBlendAttachment.BlendEnable;
		vulkanColorBlendAttachmentState.colorBlendOp = ToVulkanBlendOp(colorBlendAttachment.ColorOp);
		vulkanColorBlendAttachmentState.colorWriteMask = static_cast<VkColorComponentFlags>(colorBlendAttachment.WriteMask);
		vulkanColorBlendAttachmentState.dstAlphaBlendFactor = ToVulkanBlendFactor(colorBlendAttachment.DstAlpha);
		vulkanColorBlendAttachmentState.dstColorBlendFactor = ToVulkanBlendFactor(colorBlendAttachment.DstColor);
		vulkanColorBlendAttachmentState.srcAlphaBlendFactor = ToVulkanBlendFactor(colorBlendAttachment.SrcAlpha);
		vulkanColorBlendAttachmentState.srcColorBlendFactor = ToVulkanBlendFactor(colorBlendAttachment.SrcColor);
		 
		return vulkanColorBlendAttachmentState;
	}
}
