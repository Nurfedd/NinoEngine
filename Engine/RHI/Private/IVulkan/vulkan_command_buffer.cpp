#include "IVulkan/vulkan_command_buffer.hpp"
#include "IVulkan/vulkan_buffer.hpp"
#include "IVulkan/enums/vulkan_input_format.hpp"
#include "IVulkan/enums/vulkan_rasterizer_state.hpp"
#include "IVulkan/vulkan_viewport.hpp"
#include "Volk/volk.h"
#include "IVulkan/vulkan_pipeline_builder.hpp"
namespace RHI {

	void VulkanCommandBuffer::ResetVk(VkCommandBufferResetFlags flags) {
		vkResetCommandBuffer(commandBuffer, flags);
	}

	void VulkanCommandBuffer::BeginVk(VkCommandBufferUsageFlags usage) {
		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = usage;
		vkBeginCommandBuffer(commandBuffer, &beginInfo);
	}

	// could be better still searching for a better architecture ;(

	void VulkanCommandBuffer::SetAllocationType(bool primary) {
		isPrimaryAllocation = primary;
	}
	bool VulkanCommandBuffer::IsPrimary() {
		return isPrimaryAllocation;
	}
	void VulkanCommandBuffer::ExecuteCommandsBuffersVk(VulkanCommandBuffer* vulkanCommandsBuffers, uint32_t commandBuffersCount) {
		if (IsPrimary()) {
			std::vector<VkCommandBuffer> vkCmdsBuffers;

			for (uint32_t i = 0; i < commandBuffersCount; i++) {
				vkCmdsBuffers.emplace_back(vulkanCommandsBuffers[i].commandBuffer);
			}
			vkCmdExecuteCommands(commandBuffer, commandBuffersCount, vkCmdsBuffers.data());
		}
	}
	void VulkanCommandBuffer::ExecuteCommandsBuffers(CommandBuffer** commandsBuffers, uint32_t commandBuffersCount) {
		CommandBuffer::ExecuteCommandsBuffers(commandsBuffers, commandBuffersCount);
		if (IsPrimary()) {
			std::vector<VulkanCommandBuffer> vulkanCommandsBuffers;
			vulkanCommandsBuffers.reserve(commandBuffersCount);

			for (uint32_t i = 0; i < commandBuffersCount; i++) {
				VulkanCommandBuffer& vulkanCommandBuffer = commandsBuffers[i]->API_VULKAN();
				vulkanCommandsBuffers.emplace_back(vulkanCommandBuffer);
			}
			ExecuteCommandsBuffersVk(vulkanCommandsBuffers.data(), commandBuffersCount);
		}
	}

	void VulkanCommandBuffer::PipelineBarrierVk(BarriersDependencyVk vkBarriers) {
		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;

		std::vector<VkMemoryBarrier2> memoryBarriers(vkBarriers.memoryBarrierCount);
		std::vector<VkBufferMemoryBarrier2> bufferBarriers(vkBarriers.bufferBarrierCount);
		std::vector<VkImageMemoryBarrier2> imageBarriers(vkBarriers.imageBarrierCount);

		for (uint32_t i = 0; i < memoryBarriers.size(); i++)
			memoryBarriers[i] = vkBarriers.memoryBarriers[i].GetBarrier();

		for (uint32_t i = 0; i < bufferBarriers.size(); i++)
			bufferBarriers[i] = vkBarriers.bufferBarriers[i].GetBarrier();

		for (uint32_t i = 0; i < imageBarriers.size(); i++)
			imageBarriers[i] = vkBarriers.imageBarriers[i].GetBarrier();

		dependencyInfo.pMemoryBarriers = memoryBarriers.data();
		dependencyInfo.pBufferMemoryBarriers = bufferBarriers.data();
		dependencyInfo.pImageMemoryBarriers = imageBarriers.data();

		dependencyInfo.memoryBarrierCount = memoryBarriers.size();
		dependencyInfo.bufferMemoryBarrierCount = bufferBarriers.size();
		dependencyInfo.imageMemoryBarrierCount = imageBarriers.size();

		vkCmdPipelineBarrier2(commandBuffer, &dependencyInfo);
	}

	void VulkanCommandBuffer::Reset() {
		ResetVk(0);
		
	}

	void VulkanCommandBuffer::Begin() {
		CommandBuffer::Begin();
		BeginVk(0);
	}
	void VulkanCommandBuffer::InternalSetViewports(const std::vector<Viewport>& viewports)
	{
		std::vector<VkViewport> vulkanViewports;
		for (const Viewport& viewport : viewports)
		{
			vulkanViewports.push_back(ToVulkanViewPort(viewport));
		}
		vkCmdSetViewportWithCount(commandBuffer, vulkanViewports.size(), vulkanViewports.data());
	}

	void VulkanCommandBuffer::InternalSetScissors(const std::vector<Scissor>& scissors)
	{
		std::vector<VkRect2D> vulkanScissors;
		for (const Scissor& scissor : scissors)
		{
			vulkanScissors.push_back(ToVulkanScissor(scissor));
		}
		vkCmdSetScissorWithCount(commandBuffer, vulkanScissors.size(), vulkanScissors.data());
	}

	void VulkanCommandBuffer::InternalSetBlendConstant(const BlendConstant& blendConstant)
	{
		float blendingConstant[4] = { blendConstant.R,blendConstant.G,blendConstant.B,blendConstant.A };
		vkCmdSetBlendConstants(commandBuffer, blendingConstant);
	}

	void VulkanCommandBuffer::InternalSetCullMode(const CullModeFlags cullModeFlags)
	{
		vkCmdSetCullMode(commandBuffer, ToVulkanCullModeFlags(cullModeFlags));
	}

	void VulkanCommandBuffer::InternalSetFrontFace(const FrontFace frontFace)
	{
		vkCmdSetFrontFace(commandBuffer, ToVulkanFrontFace(frontFace));
	}

	void VulkanCommandBuffer::InternalSetPrimitiveTopology(const PrimitiveTopology primitiveTopology)
	{
		vkCmdSetPrimitiveTopology(commandBuffer, ToVulkanPrimitiveTopology(primitiveTopology));
	}

	void VulkanCommandBuffer::InternalSetDepthOperator(const DepthOperator depthOperator)
	{
		vkCmdSetDepthCompareOp(commandBuffer, ToVulkanCompareOp(depthOperator));
	}

	void VulkanCommandBuffer::SetStencilStateState(VkStencilFaceFlags stencilFaceFlags, const StencilFaceState& stencilFaceState)
	{
		VkStencilFaceFlags faceMask = VkStencilFaceFlagBits::VK_STENCIL_FACE_BACK_BIT;
		vkCmdSetStencilCompareMask(commandBuffer, faceMask, stencilFaceState.CompareMask);
		vkCmdSetStencilWriteMask(commandBuffer, faceMask, stencilFaceState.WriteMask);
		vkCmdSetStencilReference(commandBuffer, faceMask, stencilFaceState.Reference);
		vkCmdSetStencilOp(commandBuffer,
			stencilFaceFlags,
			ToVulkanStencilOp(stencilFaceState.Op.FailOp),
			ToVulkanStencilOp(stencilFaceState.Op.PassOp),
			ToVulkanStencilOp(stencilFaceState.Op.DepthFailOp),
			ToVulkanCompareOp(stencilFaceState.Op.CompareOp));
	}

	void VulkanCommandBuffer::InternalSetBackStencilFaceState(const StencilFaceState& stencilFaceState)
	{
		SetStencilStateState(VkStencilFaceFlagBits::VK_STENCIL_FACE_BACK_BIT, stencilFaceState);
	}

	void VulkanCommandBuffer::InternalSetFrontStencilFaceState(const StencilFaceState& stencilFaceState)
	{
		SetStencilStateState(VkStencilFaceFlagBits::VK_STENCIL_FACE_FRONT_BIT, stencilFaceState);
	}

	
	

	void VulkanCommandBuffer::InternalSetDepthBias(const DepthBias& depthBias)
	{
		vkCmdSetDepthBias(commandBuffer, depthBias.ConstantFactor, depthBias.ClampFactor, depthBias.SlopeFactor);
	}

	void VulkanCommandBuffer::InternalSetDepthTestEnabled(const bool depthTestEnabled)
	{
		vkCmdSetDepthTestEnable(commandBuffer, depthTestEnabled);
	}

	void VulkanCommandBuffer::InternalSetDepthWriteEnabled(const bool depthWriteEnabled)
	{
		vkCmdSetDepthWriteEnable(commandBuffer, depthWriteEnabled);
	}

	void VulkanCommandBuffer::InternalSetDepthBiasEnabled(const bool depthBiasEnabled)
	{
		vkCmdSetDepthBiasEnable(commandBuffer, depthBiasEnabled);
	}

	void VulkanCommandBuffer::InternalSetStencilTestEnabled(const bool stencilTestEnabled)
	{
		vkCmdSetStencilTestEnable(commandBuffer, stencilTestEnabled);
	}
	
	void VulkanCommandBuffer::Draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) {
		vkCmdDraw(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
	}

	void VulkanCommandBuffer::DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, uint32_t firstInstance) {
		vkCmdDrawIndexed(commandBuffer, indexCount, instanceCount, firstIndex, 0, firstInstance);
	}

	void VulkanCommandBuffer::DrawIndexedIndirect(Buffer* indirectBuffer, uint32_t drawCount, size_t offset, size_t stride) {
		VkBuffer buffer = indirectBuffer->API_VULKAN().GetBuffer();
		vkCmdDrawIndexedIndirect(commandBuffer, buffer, offset, drawCount, stride);
	}
	
	void VulkanCommandBuffer::BindVertexBuffers(Buffer** buffers, uint32_t firstBinding, uint32_t count) {
		std::vector<VkDeviceSize> offsets(count);
		std::fill(offsets.begin(), offsets.end(), 0);

		std::vector<VkBuffer> vkBuffers(count);
		for (uint32_t i = 0; i < count;i++) {
			vkBuffers[i] = buffers[i]->API_VULKAN().GetBuffer();
		}
		vkCmdBindVertexBuffers(commandBuffer, firstBinding, count, vkBuffers.data(), offsets.data());
	}

	void VulkanCommandBuffer::BindIndexBuffer(Buffer* indexBuffer, IndexType indexType) {
		VkBuffer buffer = indexBuffer->API_VULKAN().GetBuffer();
		vkCmdBindIndexBuffer(commandBuffer, buffer, 0, ToVulkanIndexType(indexType));
	}

	void VulkanCommandBuffer::Dispatch(uint32_t groupX, uint32_t groupY, uint32_t groupZ) {
		vkCmdDispatch(commandBuffer, groupX, groupY, groupZ);
	}
 
	void VulkanCommandBuffer::PipelineBarrier(BarriersDependency dependency) {
		BarriersDependencyVk vkDependency;
		vkDependency.memoryBarrierCount = dependency.memoryBarrierCount;
		vkDependency.bufferBarrierCount = dependency.bufferBarrierCount;
		vkDependency.imageBarrierCount = dependency.imageBarrierCount;

		std::vector<VulkanMemoryBarrier> memoryBarriers (dependency.memoryBarrierCount);
		std::vector<VulkanBufferBarrier> bufferBarriers(dependency.bufferBarrierCount);
		std::vector<VulkanImageBarrier> imageBarriers(dependency.imageBarrierCount);

		for (uint32_t i = 0; i < memoryBarriers.size(); i++)
			memoryBarriers[i] = VulkanMemoryBarrier(dependency.memoryBarriers[i]);

		for (uint32_t i = 0; i < bufferBarriers.size(); i++)
			bufferBarriers[i] = VulkanBufferBarrier(dependency.bufferBarriers[i]);

		for (uint32_t i = 0; i < imageBarriers.size(); i++)
			imageBarriers[i] = VulkanImageBarrier(dependency.imageBarriers[i]);

		vkDependency.memoryBarriers = memoryBarriers.data();
		vkDependency.bufferBarriers = bufferBarriers.data();
		vkDependency.imageBarriers = imageBarriers.data();

		PipelineBarrierVk(vkDependency);
	}


	

	void VulkanCommandBuffer::End() {
		vkEndCommandBuffer(commandBuffer);
	}
}