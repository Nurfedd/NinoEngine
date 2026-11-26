#pragma once
#include "vulkan/vulkan.h"
namespace RHI {
	struct Viewport;
	struct Scissor;
	struct ColorBlendAttachment;

	VkViewport ToVulkanViewPort(const Viewport& viewport);
	VkRect2D ToVulkanScissor(const Scissor& scissor);
	VkPipelineColorBlendAttachmentState ToVulkanColorBlend(const ColorBlendAttachment& colorBlendAttachment);
}