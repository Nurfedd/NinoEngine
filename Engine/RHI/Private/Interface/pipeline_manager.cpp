#include "Interface/pipeline.hpp"
#include "Interface/pipeline_manager.hpp"
namespace RHI
{
	PipelineKey::PipelineKey(Bytes inKey) : Data(inKey) {}

	PipelineManager::~PipelineManager() = default;

	void PipelineManager::AddPipelineCache(Bytes pipelineKey, Bytes pipelineCache)
	{
		pipelineCaches.try_emplace(pipelineKey, pipelineCache);
	}
}

size_t std::hash<RHI::PipelineKey>::operator()(const RHI::PipelineKey& key) const noexcept
{
	size_t h = 1469598103934665603ull;
	for (uint8_t b : key.Data)
	{
		h ^= b;
		h *= 1099511628211ull;
	}
	return h;
}