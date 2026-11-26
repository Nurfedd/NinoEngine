#pragma once

namespace Core {
	class Service {
	public :
		virtual ~Service() = default;
		virtual void OnDestroy() {};
		virtual void OnLateDestroy() {};
	};
}