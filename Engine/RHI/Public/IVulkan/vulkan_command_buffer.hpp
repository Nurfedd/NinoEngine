#pragma once
#include "Interface/command_buffer.hpp"
#include "IVulkan/vulkan_barriers.hpp"
#include "vulkan/vulkan.h"

namespace RHI {
	class VulkanPipelineBuilder;
	struct BarriersDependencyVk {
		VulkanMemoryBarrier* memoryBarriers;
		VulkanBufferBarrier* bufferBarriers;
		VulkanImageBarrier* imageBarriers;

		uint32_t memoryBarrierCount = 0;
		uint32_t bufferBarrierCount = 0;
		uint32_t imageBarrierCount = 0;
	};
	class VulkanCommandBuffer : public CommandBuffer {
	public :
		VkCommandBuffer commandBuffer = VK_NULL_HANDLE;

		void SetAllocationType(bool primary);
		bool IsPrimary() override;
		void ExecuteCommandsBuffersVk(VulkanCommandBuffer* vulkanCommandsBuffers, uint32_t commandBuffersCount);
		void ExecuteCommandsBuffers(CommandBuffer** commandsBuffers, uint32_t commandBuffersCount) override;
		void ResetVk(VkCommandBufferResetFlags flags);
		void Reset() override;
		void BeginVk(VkCommandBufferUsageFlags usage);
		void Begin() override;
		
		

		void Draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) override;
		void DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, uint32_t firstInstance) override;
		void DrawIndexedIndirect(Buffer* indirectBuffer, uint32_t drawCount, size_t offset, size_t stride) override;
		
		void BindVertexBuffers(Buffer** buffers, uint32_t firstBinding, uint32_t count) override;
		void BindIndexBuffer(Buffer* indexBuffer, IndexType indexType) override;
		void Dispatch(uint32_t groupX, uint32_t groupY, uint32_t groupZ) override;
		void PipelineBarrierVk(BarriersDependencyVk vkBarriers);
		void PipelineBarrier(BarriersDependency dependecy) override;
		void End() override;
		VulkanCommandBuffer& API_VULKAN() { return *(this); }
	private:
		
		bool isPrimaryAllocation;
	protected :
		virtual void InternalSetViewports(const std::vector<Viewport>& viewports) override;
		virtual void InternalSetScissors(const std::vector<Scissor>& scissors) override;
		virtual void InternalSetBlendConstant(const BlendConstant& blendConstant) override;
		virtual void InternalSetCullMode(const CullModeFlags cullModeFlags) override;
		virtual void InternalSetFrontFace(const FrontFace frontFace) override;
		virtual void InternalSetPrimitiveTopology(const PrimitiveTopology primitiveTopology) override;
		virtual void InternalSetDepthOperator(const DepthOperator depthOperator) override;

		void SetStencilStateState(VkStencilFaceFlags stencilFaceFlags, const StencilFaceState& stencilFaceState);

		virtual void InternalSetBackStencilFaceState(const StencilFaceState& stencilFaceState) override;
		virtual void InternalSetFrontStencilFaceState(const StencilFaceState& stencilFaceState) override;

		virtual void InternalSetDepthBias(const DepthBias& depthBias) override;
		virtual void InternalSetDepthTestEnabled(const bool depthTestEnabled) override;
		virtual void InternalSetDepthWriteEnabled(const bool depthWriteEnabled) override;
		virtual void InternalSetDepthBiasEnabled(const bool depthBiasEnabled) override;
		virtual void InternalSetStencilTestEnabled(const bool stencilTestEnabled) override;
	};
}