#pragma once
#include "service.hpp"
#include "Core.hpp"
#include "class_definition.hpp"


namespace Core
{

	
	class NINO_CORE_API EngineService : public Service
	{
	public :

		EngineService() = default;
		~EngineService() override;
		NINO_MOVE_ONLY_DECL(EngineService);

	};
}