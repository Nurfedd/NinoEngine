#include "IVulkan/vulkan_pipeline_builder.hpp"
#include "Volk/volk.h"
#include "IVulkan/vulkan_device.hpp"
#include "IVulkan/vulkan_shader.hpp"
#include "IVulkan/enums/vulkan_format.hpp"
#include "IVulkan/enums/vulkan_rasterizer_state.hpp"
#include "IVulkan/vulkan_vertex_layout.hpp"
#include "IVulkan/vulkan_viewport.hpp"
#include "volk.h"

namespace RHI {
	constexpr VkDynamicState vkDynamicStates[] = {
			VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT,
			VK_DYNAMIC_STATE_BLEND_CONSTANTS,     VK_DYNAMIC_STATE_CULL_MODE,
			VK_DYNAMIC_STATE_FRONT_FACE,          VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
			VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,    VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
			VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE,  VK_DYNAMIC_STATE_DEPTH_BIAS,
			VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,   VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,
			VK_DYNAMIC_STATE_STENCIL_OP,          VK_DYNAMIC_STATE_STENCIL_REFERENCE,
			VK_DYNAMIC_STATE_STENCIL_WRITE_MASK,  VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
	};

	
	
	VulkanPipelineBuilder::VulkanPipelineBuilder(VulkanDevice& vulkanDevice, const GraphicsPipelineCreateInfo& info)
		
	{
		VulkanGraphicsStoredInfo& vulkanGraphicsStoredInfo = pipelineStoredInfo.emplace<VulkanGraphicsStoredInfo>();
		const uint32_t colorCount = static_cast<uint32_t>(info.ColorAttachments.size());
		const uint32_t stageCount = FillGraphicsShaderStages(info, vulkanGraphicsStoredInfo.shaderStages);

		// ---- Vertex input ----
		GetVulkanVertexLayoutObjects(info.VertexLayouts, vulkanGraphicsStoredInfo.vertexAttributes, vulkanGraphicsStoredInfo.vertexBindings);

		vulkanGraphicsStoredInfo.vertexInputState.vertexBindingDescriptionCount = static_cast<uint32_t>(vulkanGraphicsStoredInfo.vertexBindings.size());
		vulkanGraphicsStoredInfo.vertexInputState.pVertexBindingDescriptions = vulkanGraphicsStoredInfo.vertexBindings.data();
		vulkanGraphicsStoredInfo.vertexInputState.vertexAttributeDescriptionCount = static_cast<uint32_t>(vulkanGraphicsStoredInfo.vertexAttributes.size());
		vulkanGraphicsStoredInfo.vertexInputState.pVertexAttributeDescriptions = vulkanGraphicsStoredInfo.vertexAttributes.data();

		// ---- Input assembly ----
		vulkanGraphicsStoredInfo.inputAssemblyState.topology = ToVulkanPrimitiveTopology(info.TopologyClass);
		vulkanGraphicsStoredInfo.inputAssemblyState.primitiveRestartEnable = VK_FALSE;

		// ---- Viewport : counts à 0 (WITH_COUNT dynamic) ----

		// ---- Rasterization ----
		vulkanGraphicsStoredInfo.rasterizationState.polygonMode = ToVulkanPolygonMode(info.Polygon);
		vulkanGraphicsStoredInfo.rasterizationState.cullMode = VK_CULL_MODE_NONE;                // dynamic
		vulkanGraphicsStoredInfo.rasterizationState.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;  // dynamic
		vulkanGraphicsStoredInfo.rasterizationState.lineWidth = 1.0f;

		// ---- Multisample ----
		bool samplesSupported = false;
		const SamplesCount samples = vulkanDevice.GetSupportSamplesCount(info.Samples, samplesSupported);
		vulkanGraphicsStoredInfo.multisampleState.rasterizationSamples = ToVulkanSamplesCount(samples);
		vulkanGraphicsStoredInfo.multisampleState.alphaToCoverageEnable = info.AlphaToCoverage ? VK_TRUE : VK_FALSE;

		// ---- Color blend + formats ----
		vulkanGraphicsStoredInfo.blendAttachments.resize(colorCount);
		vulkanGraphicsStoredInfo.colorFormats.resize(colorCount);
		for (uint32_t i = 0; i < colorCount; ++i)
		{
			vulkanGraphicsStoredInfo.blendAttachments[i] = ToVulkanColorBlend(info.ColorAttachments[i].BlendAttachment);
			vulkanGraphicsStoredInfo.colorFormats[i] = ToVulkanFormat(info.ColorAttachments[i].AttachmentFormat);
		}
		vulkanGraphicsStoredInfo.colorBlendState.attachmentCount = colorCount;
		vulkanGraphicsStoredInfo.colorBlendState.pAttachments = vulkanGraphicsStoredInfo.blendAttachments.data();

		// ---- Dynamic state ----
		vulkanGraphicsStoredInfo.dynamicState.dynamicStateCount = static_cast<uint32_t>(std::size(vkDynamicStates));
		vulkanGraphicsStoredInfo.dynamicState.pDynamicStates = vkDynamicStates;

		// ---- pNext : renderingInfo -> flags2 (heap) ----
		vulkanGraphicsStoredInfo.flags2.flags = VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT;

		vulkanGraphicsStoredInfo.renderingInfo.pNext = &vulkanGraphicsStoredInfo.flags2;
		vulkanGraphicsStoredInfo.renderingInfo.colorAttachmentCount = colorCount;
		vulkanGraphicsStoredInfo.renderingInfo.pColorAttachmentFormats = vulkanGraphicsStoredInfo.colorFormats.data();
		vulkanGraphicsStoredInfo.renderingInfo.depthAttachmentFormat = ToVulkanFormat(info.DepthFormat);
		vulkanGraphicsStoredInfo.renderingInfo.stencilAttachmentFormat = ToVulkanFormat(info.StencilFormat);

		// ---- VkGraphicsPipelineCreateInfo ----
		VkGraphicsPipelineCreateInfo vulkanGraphicsPipelineCreateInfo{};
		vulkanGraphicsPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;

		

		// we stored info now we can use them
		vulkanGraphicsPipelineCreateInfo.pNext = &vulkanGraphicsStoredInfo.renderingInfo;
		vulkanGraphicsPipelineCreateInfo.stageCount = stageCount;
		vulkanGraphicsPipelineCreateInfo.pStages = vulkanGraphicsStoredInfo.shaderStages;
		vulkanGraphicsPipelineCreateInfo.pVertexInputState = &vulkanGraphicsStoredInfo.vertexInputState;
		vulkanGraphicsPipelineCreateInfo.pInputAssemblyState = &vulkanGraphicsStoredInfo.inputAssemblyState;
		vulkanGraphicsPipelineCreateInfo.pViewportState = &vulkanGraphicsStoredInfo.viewportState;
		vulkanGraphicsPipelineCreateInfo.pRasterizationState = &vulkanGraphicsStoredInfo.rasterizationState;
		vulkanGraphicsPipelineCreateInfo.pMultisampleState = &vulkanGraphicsStoredInfo.multisampleState;
		vulkanGraphicsPipelineCreateInfo.pDepthStencilState = &vulkanGraphicsStoredInfo.depthStencilState;
		vulkanGraphicsPipelineCreateInfo.pColorBlendState = &vulkanGraphicsStoredInfo.colorBlendState;
		vulkanGraphicsPipelineCreateInfo.pDynamicState = &vulkanGraphicsStoredInfo.dynamicState;
		vulkanGraphicsPipelineCreateInfo.layout = VK_NULL_HANDLE;   // descriptor heap
		vulkanGraphicsPipelineCreateInfo.renderPass = VK_NULL_HANDLE;
		vulkanGraphicsPipelineCreateInfo.basePipelineIndex = -1;

		vulkanPipelineCreateInfo = vulkanGraphicsPipelineCreateInfo;
		pipelineKey = CreatePipelineKey(vulkanDevice, PipelineType::PT_Graphics);
	}
	
	VkGraphicsPipelineCreateInfo VulkanPipelineBuilder::GetGraphicsPipelineInfo() const
	{
		return std::get<VkGraphicsPipelineCreateInfo>(vulkanPipelineCreateInfo);
	}
	std::vector<uint8_t> VulkanPipelineBuilder::GetPipelineKey() const
	{
		return pipelineKey;
	}

	std::vector<uint8_t> VulkanPipelineBuilder::CreatePipelineKey(VulkanDevice& vulkanDevice, PipelineType pipelineType)
	{
		VkPipelineCreateInfoKHR createInfo = GetPipelineCreateInfoKHR(pipelineType);

		VkPipelineBinaryKeyKHR binaryKey{};
		binaryKey.sType = VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR;

		vkGetPipelineKeyKHR(vulkanDevice, &createInfo, &binaryKey);
		
		std::vector<uint8_t> binaryKeyData(binaryKey.keySize);
		memcpy(binaryKeyData.data(), binaryKey.key, sizeof(uint8_t) * binaryKeyData.size());

		return binaryKeyData;
	}
	
	VkPipelineCreateInfoKHR VulkanPipelineBuilder::GetPipelineCreateInfoKHR(PipelineType pipelineType)
	{
		VkPipelineCreateInfoKHR createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_INFO_KHR;

		switch (pipelineType)
		{
		case PipelineType::PT_Graphics:
			createInfo.pNext = &std::get<VkGraphicsPipelineCreateInfo>(vulkanPipelineCreateInfo);
		}

		return createInfo;
	}

	void VulkanPipelineBuilder::FillShaderStage(const ShaderStageInfo& info, VkShaderStageFlagBits stage,
		VkPipelineShaderStageCreateInfo& outStage)
	{
		outStage = { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO };
		outStage.pNext = nullptr;
		outStage.stage = stage;
		outStage.module = info.Module->API_VULKAN().GetShaderModule();
		outStage.pName = info.EntryPoint;
	}

	uint32_t VulkanPipelineBuilder::FillGraphicsShaderStages(const GraphicsPipelineCreateInfo& info,VkPipelineShaderStageCreateInfo* outStages)
	{
		struct Entry { const ShaderStageInfo& Info; VkShaderStageFlagBits Stage; };
		const Entry entries[] = {
			{ info.VertexShader,   VK_SHADER_STAGE_VERTEX_BIT },
			{ info.GeometryShader, VK_SHADER_STAGE_GEOMETRY_BIT },
			{ info.FragmentShader, VK_SHADER_STAGE_FRAGMENT_BIT },
		};

		uint32_t count = 0;
		for (const Entry& e : entries)
		{
			if (!e.Info.Module) continue;
			FillShaderStage(e.Info, e.Stage, outStages[count]);
			++count;
		}
		return count;
	}
}