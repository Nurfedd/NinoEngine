#pragma once
#include "class_definition.hpp"
namespace RHI
{
	class Device;
	enum class RHIResourceType
	{
		RT_Buffer,
		RT_Texture,
	};
	class RHIResource
	{
	public :
		virtual ~RHIResource() = default;


		NINO_NO_MOVE_NO_COPY(RHIResource)

		Device* GetDevice() const
		{
			return device;
		}

	protected :
		explicit RHIResource(Device* inDevice) : device(inDevice) {}

	protected :
		Device* device;
	};
}

