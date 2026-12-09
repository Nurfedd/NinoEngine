#pragma once
#include "RHI.hpp"
#include "class_definition.hpp"
namespace RHI
{
	class Device;
	
	class NINO_RHI_API RHIDeviceObject
	{
	public :
		virtual ~RHIDeviceObject() = default;

		NINO_NONCOPYABLE(RHIDeviceObject)

		Device* GetDevice() const
		{
			return device;
		}

	protected :
		explicit RHIDeviceObject(Device* inDevice) : device(inDevice) {}

	protected :
		Device* device;
	};
}

