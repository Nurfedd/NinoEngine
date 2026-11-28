#pragma once
#include "Core.hpp"
namespace Core {
	class NINO_CORE_API Service {
	public :
		virtual ~Service() = default;
		virtual void OnDestroy() {};
		virtual void OnLateDestroy() {};
	};
}