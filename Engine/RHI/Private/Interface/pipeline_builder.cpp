#include "Interface/pipeline_builder.hpp"

namespace RHI
{
	ShaderStageInfo::ShaderStageInfo(Shader* InModule, const char* InEntryPoint)
	{
		Module = InModule;
		EntryPoint = InEntryPoint;
	}
}
