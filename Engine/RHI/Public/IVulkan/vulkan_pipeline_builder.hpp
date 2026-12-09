#pragma once
#include "vulkan/vulkan.h"
#include "Interface/pipeline_builder.hpp"
#include <variant>
#include <vector>
#include "class_definition.hpp"
namespace RHI {
	class VulkanDevice;

	// helper to create VkPipelineInfo
	class VulkanPipelineBuilder
	{
	public :
		NINO_NONCOPYABLE(VulkanPipelineBuilder);
		VulkanPipelineBuilder(VulkanDevice& vulkanDevice, const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo);
		VkGraphicsPipelineCreateInfo GetGraphicsPipelineInfo() const;
		std::vector<uint8_t> GetPipelineKey() const;
	private :
		std::vector<uint8_t> CreatePipelineKey(VulkanDevice& vulkanDevice, PipelineType pipelineType);
		void FillShaderStage(const ShaderStageInfo& info,VkShaderStageFlagBits stage,VkPipelineShaderStageCreateInfo& outStage);
		uint32_t FillGraphicsShaderStages(const GraphicsPipelineCreateInfo& info,VkPipelineShaderStageCreateInfo* outStages);

		VkPipelineCreateInfoKHR GetPipelineCreateInfoKHR(PipelineType pipelineType);
	private :
		
		struct VulkanGraphicsStoredInfo
		{
			VkPipelineShaderStageCreateInfo shaderStages[3]{};


			std::vector<VkVertexInputBindingDescription>   vertexBindings;
			std::vector<VkVertexInputAttributeDescription> vertexAttributes;
			VkPipelineVertexInputStateCreateInfo vertexInputState{ VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };


			VkPipelineInputAssemblyStateCreateInfo inputAssemblyState{ VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
			VkPipelineViewportStateCreateInfo      viewportState{ VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
			VkPipelineRasterizationStateCreateInfo rasterizationState{ VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
			VkPipelineMultisampleStateCreateInfo   multisampleState{ VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
			VkPipelineDepthStencilStateCreateInfo  depthStencilState{ VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };


			std::vector<VkPipelineColorBlendAttachmentState> blendAttachments;
			std::vector<VkFormat>                            colorFormats;
			VkPipelineColorBlendStateCreateInfo colorBlendState{ VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };


			VkPipelineDynamicStateCreateInfo dynamicState{ VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };


			VkPipelineCreateFlags2CreateInfo flags2{ VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO };
			VkPipelineRenderingCreateInfo    renderingInfo{ VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
		};
		
		std::variant<VulkanGraphicsStoredInfo> pipelineStoredInfo;
		std::variant<VkGraphicsPipelineCreateInfo> vulkanPipelineCreateInfo;
		std::vector<uint8_t> pipelineKey;
	};
}