#include "Interface/shader.hpp"
#include <stdexcept>

namespace RHI
{
	Shader::Shader(Device* inDevice, const ShaderStagesFlags inShaderStagesFlags, const std::vector<uint8_t>& sprivBytes) :
		RHIResource(inDevice),
		shaderStagesFlags(inShaderStagesFlags)
	{
	}

	ShaderStagesFlags Shader::GetStage() const
	{
		return shaderStagesFlags;
	}

	VulkanShader& Shader::API_VULKAN()
	{
		throw std::runtime_error("Bad API Call: object is not a VulkanShader");
	}
}
