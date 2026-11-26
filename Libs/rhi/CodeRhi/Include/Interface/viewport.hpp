#pragma once
#include <cstdint>
#include "enums/rasterizer_state.hpp"
#include "nino_core.hpp"
namespace rhi {
    struct Viewport {
        float X = 0.f, Y = 0.f;
        float Width = 0.0f, Height = 0.f;
        float MinDepth = 0.0f, MaxDepth = 1.0f;

        bool operator==(const Viewport& other) const
        {
            return AreFloatAlmostEquals(X, other.X) && AreFloatAlmostEquals(Y, other.Y) &&
                AreFloatAlmostEquals(Width, other.Width) && AreFloatAlmostEquals(Height, other.Height) &&
                AreFloatAlmostEquals(MinDepth, other.MinDepth) && AreFloatAlmostEquals(MaxDepth, other.MaxDepth);
        }
    };

    struct Scissor {
        int32_t  X = 0, Y = 0;
        uint32_t Width = 0, Height = 0;

        bool operator==(const Scissor& other) const
        {
            return AreFloatAlmostEquals(X, other.X) && AreFloatAlmostEquals(Y, other.Y) &&
                Width == other.Width && Height == other.Height;
        }
    };
    struct BlendConstant
    {
        float R = 0.0f;
        float G = 0.0f;
        float B = 0.0f;
        float A = 0.0f;

        constexpr BlendConstant() = default;
        constexpr BlendConstant(float inR, float inG, float inB, float inA);
        constexpr explicit BlendConstant(float v);

        static constexpr BlendConstant Zero();
        static constexpr BlendConstant One();
        static constexpr BlendConstant Black();
        static constexpr BlendConstant White();

        bool operator==(const BlendConstant& other) const
        {
            return AreFloatAlmostEquals(R, other.R) && AreFloatAlmostEquals(G, other.G) &&
                AreFloatAlmostEquals(B, other.B) && AreFloatAlmostEquals(A, other.A);
        }
    };

    struct DepthBias
    {
        float ConstantFactor = 0.0f;
        float ClampFactor = 0.0f;
        float SlopeFactor = 0.0f;

        constexpr DepthBias() = default;
        constexpr DepthBias(float constant, float clamp, float slope)
            : ConstantFactor(constant), ClampFactor(clamp), SlopeFactor(slope) {
        }

        
        static constexpr DepthBias None() { return {}; }
        static DepthBias Shadow();
        static DepthBias ShadowSlopeScaled(float constant, float slope) { return { constant, 0.0f, slope }; }

        
        constexpr bool IsZero() const
        {
            return ConstantFactor == 0.0f && ClampFactor == 0.0f && SlopeFactor == 0.0f;
        }
        constexpr bool UsesClamp() const { return ClampFactor != 0.0f; }

        
        constexpr DepthBias WithoutClamp() const { return { ConstantFactor, 0.0f, SlopeFactor }; }
        constexpr DepthBias Scaled(float s) const { return { ConstantFactor * s, ClampFactor * s, SlopeFactor * s }; }

        
        bool operator==(const DepthBias& o) const
        {
            return AreFloatAlmostEquals(ConstantFactor, o.ConstantFactor) &&
                AreFloatAlmostEquals(ClampFactor, o.ClampFactor) &&
                AreFloatAlmostEquals(SlopeFactor, o.SlopeFactor);
        }
        bool operator!=(const DepthBias& o) const { return !(*this == o); }
    };

    
    struct StencilStateOperator
    {
        StencilOperator  FailOp = StencilOperator::Keep;
        StencilOperator  PassOp = StencilOperator::Keep;
        StencilOperator  DepthFailOp = StencilOperator::Keep;
        DepthOperator    CompareOp = DepthOperator::Always;

        constexpr StencilStateOperator() = default;
        constexpr StencilStateOperator(StencilOperator fail, StencilOperator pass,
            StencilOperator depthFail, DepthOperator compare)
            : FailOp(fail), PassOp(pass), DepthFailOp(depthFail), CompareOp(compare) {
        }

        
        static StencilStateOperator Keep();
        static StencilStateOperator Replace();
        static StencilStateOperator IncrementOnPass();
        static StencilStateOperator DecrementOnPass();
        static StencilStateOperator Invert();
        static StencilStateOperator TestEqual();
        static StencilStateOperator TestNotEqual();

        static StencilStateOperator ShadowVolumeFront();
        static StencilStateOperator ShadowVolumeBack();

        
        constexpr bool IsNoOp() const
        {
            return FailOp == StencilOperator::Keep && PassOp == StencilOperator::Keep &&
                DepthFailOp == StencilOperator::Keep;
        }

        constexpr StencilStateOperator WithFace() const
        {
            return { FailOp, PassOp, DepthFailOp, CompareOp };
        }

        bool operator==(const StencilStateOperator& o) const
        {
            return FailOp == o.FailOp && PassOp == o.PassOp &&
                DepthFailOp == o.DepthFailOp && CompareOp == o.CompareOp;
        }
        bool operator!=(const StencilStateOperator& o) const { return !(*this == o); }
    };

    struct StencilFaceState
    {
        StencilStateOperator Op;
        uint32_t             Reference = 0;
        uint32_t             WriteMask = 0xFF;
        uint32_t             CompareMask = 0xFF;

        bool operator==(const StencilFaceState& o) const
        {
            return Op == o.Op && Reference == o.Reference && WriteMask == o.WriteMask && CompareMask == o.CompareMask;
        }
        bool operator!=(const StencilFaceState& o) const { return !(*this == o); }
    };

    struct ColorBlendAttachment
    {
        bool           BlendEnable = false;
        BlendFactor    SrcColor = BlendFactor::One;
        BlendFactor    DstColor = BlendFactor::Zero;
        BlendOp        ColorOp = BlendOp::Add;
        BlendFactor    SrcAlpha = BlendFactor::One;
        BlendFactor    DstAlpha = BlendFactor::Zero;
        BlendOp        AlphaOp = BlendOp::Add;
        ColorWriteMask WriteMask = ColorWriteMask::RGBA;

       
        static constexpr ColorBlendAttachment Opaque()
        {
            return {};
        }

        
        static constexpr ColorBlendAttachment AlphaBlend()
        {
            return { true,
                     BlendFactor::SrcAlpha, BlendFactor::OneMinusSrcAlpha, BlendOp::Add,
                     BlendFactor::One,      BlendFactor::OneMinusSrcAlpha, BlendOp::Add,
                     ColorWriteMask::RGBA };
        }

        
        static constexpr ColorBlendAttachment Premultiplied()
        {
            return { true,
                     BlendFactor::One, BlendFactor::OneMinusSrcAlpha, BlendOp::Add,
                     BlendFactor::One, BlendFactor::OneMinusSrcAlpha, BlendOp::Add,
                     ColorWriteMask::RGBA };
        }

        
        static constexpr ColorBlendAttachment Additive()
        {
            return { true,
                     BlendFactor::SrcAlpha, BlendFactor::One, BlendOp::Add,
                     BlendFactor::One,      BlendFactor::One, BlendOp::Add,
                     ColorWriteMask::RGBA };
        }

        
        static constexpr ColorBlendAttachment AdditiveOpaque()
        {
            return { true,
                     BlendFactor::One, BlendFactor::One, BlendOp::Add,
                     BlendFactor::One, BlendFactor::One, BlendOp::Add,
                     ColorWriteMask::RGBA };
        }

        
        static constexpr ColorBlendAttachment Multiply()
        {
            return { true,
                     BlendFactor::DstColor, BlendFactor::Zero, BlendOp::Add,
                     BlendFactor::DstAlpha, BlendFactor::Zero, BlendOp::Add,
                     ColorWriteMask::RGBA };
        }

        
        static constexpr ColorBlendAttachment NoWrite()
        {
            ColorBlendAttachment a{};
            a.WriteMask = ColorWriteMask::None;
            return a;
        }

        
        constexpr ColorBlendAttachment WithWriteMask(ColorWriteMask m) const
        {
            ColorBlendAttachment a = *this; a.WriteMask = m; return a;
        }

        
        constexpr bool UsesConstantColor() const
        {
            if (!BlendEnable) return false;
            auto isConst = [](BlendFactor f) {
                return f == BlendFactor::ConstantColor || f == BlendFactor::OneMinusConstantColor ||
                    f == BlendFactor::ConstantAlpha || f == BlendFactor::OneMinusConstantAlpha;
                };
            return isConst(SrcColor) || isConst(DstColor) || isConst(SrcAlpha) || isConst(DstAlpha);
        }

        bool operator==(const ColorBlendAttachment& other) const
        {
            return BlendEnable == other.BlendEnable && SrcColor == other.SrcColor &&
                DstColor == other.DstColor && ColorOp == other.ColorOp &&
                SrcAlpha == other.SrcAlpha && DstAlpha == other.DstAlpha &&
                AlphaOp == other.AlphaOp && WriteMask == other.WriteMask;
        }
    };
}