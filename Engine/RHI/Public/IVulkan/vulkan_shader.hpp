#pragma once

#include "Interface/shader.hpp"
#include "vulkan/vulkan.h"
#include <string>

namespace RHI
{
	class VulkanDevice;

	class VulkanShader : public Shader
	{
	public :
		VulkanShader(Device* inDevice, const ShaderStagesFlags inShaderStagesFlags, const std::vector<uint8_t>& sprivBytes);
		~VulkanShader() override;

		VkShaderModule GetShaderModule() const;
		VulkanShader& API_VULKAN() override;

	private :
		VulkanDevice& vulkanDevice;
		VkShaderModule shaderModule = VK_NULL_HANDLE;
	};
}
