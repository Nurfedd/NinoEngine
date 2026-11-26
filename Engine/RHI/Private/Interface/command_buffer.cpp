#include "Interface/command_buffer.hpp"

namespace RHI 
{
	void CommandBuffer::Begin()
	{
		currentDynamicState.Reset();
	}

	void CommandBuffer::SetScissors(const std::vector<Scissor>& scissors)
	{
		if (currentDynamicState.Scissors.CommitIfNeedUpdate(scissors))
			InternalSetScissors(scissors);
	}

	void CommandBuffer::SetBlendConstant(const BlendConstant& blendConstant)
	{
		if (currentDynamicState.BlendingConstants.CommitIfNeedUpdate(blendConstant))
			InternalSetBlendConstant(blendConstant);
	}

	void CommandBuffer::SetCullMode(const CullModeFlags cullModeFlags)
	{
		if (currentDynamicState.CullingFlags.CommitIfNeedUpdate(cullModeFlags))
			InternalSetCullMode(cullModeFlags);
	}

	void CommandBuffer::SetFrontFace(const FrontFace frontFace)
	{
		if (currentDynamicState.Face.CommitIfNeedUpdate(frontFace))
			InternalSetFrontFace(frontFace);
	}

	void CommandBuffer::SetPrimitiveTopology(const PrimitiveTopology primitiveTopology)
	{
		if (currentDynamicState.Topology.CommitIfNeedUpdate(primitiveTopology))
			InternalSetPrimitiveTopology(primitiveTopology);
	}

	void CommandBuffer::SetDepthOperator(const DepthOperator depthOperator)
	{
		if (currentDynamicState.DepthCompareOperator.CommitIfNeedUpdate(depthOperator))
			InternalSetDepthOperator(depthOperator);
	}

	void CommandBuffer::SetBackStencilFaceState(const StencilFaceState& stencilFaceState)
	{
		
		if (currentDynamicState.StencilBackFaceState.CommitIfNeedUpdate(stencilFaceState))
			InternalSetBackStencilFaceState(stencilFaceState);
	}

	void CommandBuffer::SetFrontStencilFaceState(const StencilFaceState& stencilFaceState)
	{
		if (currentDynamicState.StencilFrontFaceState.CommitIfNeedUpdate(stencilFaceState))
			InternalSetFrontStencilFaceState(stencilFaceState);
	}

	void CommandBuffer::SetDepthBias(const DepthBias& depthBias)
	{
		if (currentDynamicState.DepthStateBias.CommitIfNeedUpdate(depthBias))
			InternalSetDepthBias(depthBias);
	}

	void CommandBuffer::SetDepthTestEnabled(const bool depthTestEnabled)
	{
		if (currentDynamicState.DepthTestEnabled.CommitIfNeedUpdate(depthTestEnabled))
			InternalSetDepthTestEnabled(depthTestEnabled);
	}

	void CommandBuffer::SetDepthWriteEnabled(const bool depthWriteEnabled)
	{
		if (currentDynamicState.DepthWriteEnabled.CommitIfNeedUpdate(depthWriteEnabled))
			InternalSetDepthWriteEnabled(depthWriteEnabled);
	}

	void CommandBuffer::SetDepthBiasEnabled(const bool depthBiasEnabled)
	{
		if (currentDynamicState.DepthBiasEnabled.CommitIfNeedUpdate(depthBiasEnabled))
			InternalSetDepthBiasEnabled(depthBiasEnabled);
	}

	void CommandBuffer::SetStencilTestEnabled(const bool stencilTestEnabled)
	{
		if (currentDynamicState.StencilTestEnabled.CommitIfNeedUpdate(stencilTestEnabled))
			InternalSetStencilTestEnabled(stencilTestEnabled);
	}

	void CommandBuffer::ExecuteCommandsBuffers(CommandBuffer** commandsBuffers, uint32_t commandBuffersCount)
	{
		currentDynamicState.Reset();
	}
}