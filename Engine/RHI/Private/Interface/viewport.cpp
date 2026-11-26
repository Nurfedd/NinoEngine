#include "Interface/viewport.hpp"
#include <algorithm>

namespace RHI
{
	constexpr BlendConstant::BlendConstant(float inR, float inG, float inB, float inA)
		: R(std::clamp(inR, 0.f, 1.f)),
		G(std::clamp(inG, 0.f, 1.f)),
		B(std::clamp(inB, 0.f, 1.f)),
		A(std::clamp(inA, 0.f, 1.f))
	{
	}

	constexpr BlendConstant::BlendConstant(float v) : BlendConstant(v,v,v,v)
	{
	}
	constexpr BlendConstant BlendConstant::Zero()
	{
		return BlendConstant(0.f,0.f,0.f,0.f);
	}
	constexpr BlendConstant BlendConstant::One()
	{
		return BlendConstant(1.f, 1.f, 1.f, 1.f);
	}
	constexpr BlendConstant BlendConstant::Black()
	{
		return BlendConstant(0.f,0.f,0.f,1.f);
	}
	constexpr BlendConstant BlendConstant::White()
	{
		return BlendConstant(1.f, 1.f, 1.f, 1.f);
	}

   
    DepthBias DepthBias::Shadow()
    {
        return { 1.25f, 0.0f, 1.75f };
    }

    

    // ---------------------------------------------------------------------------
    // StencilStateOperator
    // ---------------------------------------------------------------------------
    StencilStateOperator StencilStateOperator::Keep()
    {
        return { StencilOperator::Keep, StencilOperator::Keep, StencilOperator::Keep, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::Replace()
    {
        return { StencilOperator::Keep, StencilOperator::Replace, StencilOperator::Keep, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::IncrementOnPass()
    {
        return { StencilOperator::Keep, StencilOperator::IncrementAndClamp, StencilOperator::Keep, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::DecrementOnPass()
    {
        return { StencilOperator::Keep, StencilOperator::DecrementAndClamp, StencilOperator::Keep, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::Invert()
    {
        return { StencilOperator::Keep, StencilOperator::Invert, StencilOperator::Keep, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::TestEqual()
    {
        return { StencilOperator::Keep, StencilOperator::Keep, StencilOperator::Keep, DepthOperator::Equal };
    }

    StencilStateOperator StencilStateOperator::TestNotEqual()
    {
        return { StencilOperator::Keep, StencilOperator::Keep, StencilOperator::Keep, DepthOperator::NotEqual };
    }

    StencilStateOperator StencilStateOperator::ShadowVolumeFront()
    {
        return { StencilOperator::Keep, StencilOperator::Keep,
                 StencilOperator::IncrementAndWarp, DepthOperator::Always };
    }

    StencilStateOperator StencilStateOperator::ShadowVolumeBack()
    {
        return { StencilOperator::Keep, StencilOperator::Keep,
                 StencilOperator::DecrementAndWarp, DepthOperator::Always };
    }
}
