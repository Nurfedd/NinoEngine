#pragma once
#include "RHI.hpp"
#include "rhi_device_object.hpp"
#include "delegate.hpp"
#include <vector>
#include <unordered_map>
#include <memory>
#include <cstdint>
#include <xhash>
#include <functional>
#include <optional>

namespace RHI
{
	using Bytes = std::vector<uint8_t>;
	struct PipelineKey
	{
		PipelineKey() = default;
		PipelineKey(Bytes inKey);
		Bytes Data;
		bool operator==(const PipelineKey&) const = default;
	};
}

template<>
struct std::hash<RHI::PipelineKey>
{
	size_t operator()(const RHI::PipelineKey& key) const noexcept;
};

namespace RHI {

	class Pipeline;
	
	class NINO_RHI_API PipelineManager : public RHIDeviceObject
	{
	protected:
		class PreparedPipeline
		{
		public:
			virtual ~PreparedPipeline() = default;
		public:
			PipelineKey pipelineKey;
		};

		struct PipelineRequest
		{
			PreparedPipeline* PreparedPipeline;
			std::optional<Bytes> PipelineCache;
		};

		struct PipelineResult
		{
			Pipeline* Pipeline;
			std::optional<Bytes> CapturedCache;
		};
	public :
		virtual ~PipelineManager();
		void AddPipelineCache(Bytes pipelineKey, Bytes pipelineCache);
	protected :

		virtual std::vector<PipelineResult> RequestGraphicsPipelines(const std::vector<PipelineRequest>& pipelineRequests) = 0;
		virtual std::unique_ptr<PreparedPipeline> GetPreparedPipeline(const struct GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo) = 0;
	private :
		
		std::unordered_map<PipelineKey, Bytes> pipelineCaches;
		std::unordered_map<PipelineKey, std::unique_ptr<Pipeline>> cachedPipelines;
	};
}