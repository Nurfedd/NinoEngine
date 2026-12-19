#pragma once

#include "RHI.hpp"
#include "Interface/rhi_resource.hpp"
#include "enums/input_fomat.hpp"
#include <filesystem>
#include <vector>
#include <cstdint>

namespace RHI
{
	class VulkanShader;

	
	
	class Shader : public RHIResource
	{
	public :
		Shader(Device* inDevice, const ShaderStagesFlags inShaderStagesFlags,const std::vector<uint8_t>& sprivBytes);
		~Shader() override = default;

		ShaderStagesFlags GetStage() const;

		virtual VulkanShader& API_VULKAN();

	protected :
		const ShaderStagesFlags shaderStagesFlags;
	};
}
