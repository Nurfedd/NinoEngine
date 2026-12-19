#pragma once
#include "engine_service.hpp"
#include "RHI.hpp"
#include <memory>
#include <filesystem>

namespace RHI
{
	class Shader;
	
	class ShaderRef
	{
	
	private :
		std::unique_ptr<Shader> shader;
		
	};
	class NINO_RHI_API ShaderService : public Core::EngineService
	{
	public :

	};
}