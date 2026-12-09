#pragma once
#include <exception>
#include "enums/input_fomat.hpp"
#include "Interface/pipeline_state.hpp"

namespace RHI {
	class VulkanCommandBuffer;
	class MemoryBarrier;
	class BufferBarrier;
	class ImageBarrier;
	class Buffer;
	class PipelineBuilder;


	struct BarriersDependency {
		MemoryBarrier* memoryBarriers;
		BufferBarrier* bufferBarriers;
		ImageBarrier* imageBarriers;

		uint32_t memoryBarrierCount = 0;
		uint32_t bufferBarrierCount = 0;
		uint32_t imageBarrierCount = 0;
	};
	class CommandBuffer {
	private :
		template <typename T>
		struct CachedState
		{
			T value{};
			bool NeedsUpdate(const T& newValue) { return !hasInitialized || !(newValue == value); }
			void Commit(const T& newValue) { value = newValue; hasInitialized = true; }
			bool CommitIfNeedUpdate(const T& newValue)
			{
				if (NeedsUpdate(newValue))
				{
					Commit(newValue);
					return true;
				}
				return false;
			}
		private :
			bool hasInitialized = false;
		};

		struct CommandBufferDynamicState
		{
			CachedState<std::vector<Viewport>> Viewports;
			CachedState< std::vector<Scissor>> Scissors;

			CachedState<BlendConstant> BlendingConstants;
			CachedState<CullModeFlags> CullingFlags;
			CachedState<FrontFace> Face;
			CachedState<PrimitiveTopology> Topology;
			CachedState<DepthOperator> DepthCompareOperator;

			CachedState<StencilFaceState> StencilFrontFaceState;
			CachedState<StencilFaceState> StencilBackFaceState;

			CachedState<DepthBias> DepthStateBias;

			CachedState<bool> DepthTestEnabled;
			CachedState<bool> DepthWriteEnabled;
			CachedState<bool> DepthBiasEnabled;
			CachedState<bool> StencilTestEnabled;

			void Reset() { *this = CommandBufferDynamicState(); }
		};

		CommandBufferDynamicState currentDynamicState;
	public :
		virtual ~CommandBuffer() = default;
		virtual bool IsPrimary() = 0;
		virtual void ExecuteCommandsBuffers(CommandBuffer** commandsBuffers,uint32_t commandBuffersCount);
		virtual void Reset() = 0;
		virtual void Begin();

		void SetViewports(const std::vector<Viewport>& viewports);
		void SetScissors(const std::vector<Scissor>& scissors);
		void SetBlendConstant(const BlendConstant& blendConstant);
		void SetCullMode(const CullModeFlags cullModeFlags);
		void SetFrontFace(const FrontFace frontFace);
		void SetPrimitiveTopology(const PrimitiveTopology primitiveTopology);
		void SetDepthOperator(const DepthOperator depthOperator);
		void SetBackStencilFaceState(const StencilFaceState& stencilFaceState);
		void SetFrontStencilFaceState(const StencilFaceState& stencilFaceState);
		void SetDepthBias(const DepthBias& depthBias);
		void SetDepthTestEnabled(const bool depthTestEnabled);
		void SetDepthWriteEnabled(const bool depthWriteEnabled);
		void SetDepthBiasEnabled(const bool depthBiasEnabled);
		void SetStencilTestEnabled(const bool stencilTestEnabled);

		

		virtual void Draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) = 0;
		virtual void DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, uint32_t firstInstance) = 0;
		virtual void DrawIndexedIndirect(Buffer* indirectBuffer, uint32_t drawCount, size_t offset, size_t stride) = 0;
		virtual void BindVertexBuffers(Buffer** buffers,uint32_t firstBinding,uint32_t count) = 0;
		virtual void BindIndexBuffer(Buffer* indexBuffer, IndexType indexType) = 0;
		virtual void Dispatch(uint32_t groupX, uint32_t groupY, uint32_t groupZ) = 0;
		virtual void End() = 0;
		virtual void PipelineBarrier(BarriersDependency dependecy) = 0;
		virtual VulkanCommandBuffer& API_VULKAN() { throw std::exception("Bad API Call: object is not a VulkanCommandBuffer"); }
	protected :
		virtual void InternalSetViewports(const std::vector<Viewport>& viewports) = 0;
		virtual void InternalSetScissors(const std::vector<Scissor>& scissors) = 0;
		virtual void InternalSetBlendConstant(const BlendConstant& blendConstant) = 0;
		virtual void InternalSetCullMode(const CullModeFlags cullModeFlags) = 0;
		virtual void InternalSetFrontFace(const FrontFace frontFace) = 0;
		virtual void InternalSetPrimitiveTopology(const PrimitiveTopology primitiveTopology) = 0;
		virtual void InternalSetDepthOperator(const DepthOperator depthOperator) = 0;
		virtual void InternalSetBackStencilFaceState(const StencilFaceState& stencilFaceState) = 0;
		virtual void InternalSetFrontStencilFaceState(const StencilFaceState& stencilFaceState) = 0;
		virtual void InternalSetDepthBias(const DepthBias& depthBias) = 0;
		virtual void InternalSetDepthTestEnabled(const bool depthTestEnabled) = 0;
		virtual void InternalSetDepthWriteEnabled(const bool depthWriteEnabled) = 0;
		virtual void InternalSetDepthBiasEnabled(const bool depthBiasEnabled) = 0;
		virtual void InternalSetStencilTestEnabled(const bool stencilTestEnabled) = 0;

	};
	
}