#include "IVulkan/vulkan_shader.hpp"
#include "IVulkan/vulkan_device.hpp"
#include "IVulkan/enums/vulkan_input_format.hpp"
#include "Volk/volk.h"
#include <fstream>
#include <vector>
#include <stdexcept>
#include "assertion_macros.hpp"
namespace RHI
{
	VulkanShader::VulkanShader(Device* inDevice, const ShaderStagesFlags inShaderStagesFlags, const std::vector<uint8_t>& sprivBytes) :
		Shader(inDevice, inShaderStagesFlags,sprivBytes),
		vulkanDevice(inDevice->API_VULKAN())
	{
		check(!sprivBytes.empty());
		VkShaderModuleCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
		createInfo.pCode = reinterpret_cast<const uint32_t*>(sprivBytes.data());
		createInfo.codeSize = sprivBytes.size();

		if (vkCreateShaderModule(vulkanDevice.GetVkDevice(), &createInfo, nullptr, &shaderModule) != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to create Vulkan shader module");
		}
	}

	VulkanShader::~VulkanShader()
	{
		if (shaderModule != VK_NULL_HANDLE)
		{
			vkDestroyShaderModule(vulkanDevice.GetVkDevice(), shaderModule, nullptr);
			shaderModule = VK_NULL_HANDLE;
		}
	}

	inline VkShaderModule VulkanShader::GetShaderModule() const
	{
		return shaderModule;
	}

	VulkanShader& VulkanShader::API_VULKAN()
	{
		return *this;
	}
}
