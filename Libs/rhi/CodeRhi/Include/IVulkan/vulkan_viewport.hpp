#pragma once
#include "vulkan/vulkan.h"
namespace rhi {
	struct Viewport;
	struct Scissor;
	struct ColorBlendAttachment;

	VkViewport ToVulkanViewPort(const Viewport& viewport);
	VkRect2D ToVulkanScissor(const Scissor& scissor);
	VkPipelineColorBlendAttachmentState ToVulkanColorBlend(const ColorBlendAttachment& colorBlendAttachment);
}