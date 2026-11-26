#pragma once

#include "nino_core.hpp"

namespace RHI
{

	enum class PrimitiveTopology
	{
		PointList,
		LineList,
		LineStrip,
		TriangleList,
		TriangleStrip,
		TriangleFan
	};
	enum class PolygonMode
	{
		Fill,
		Line,
		Point
	};

	enum class FrontFace
	{
		Clockwise,
		CounterClockwise
	};

	enum class CullModeFlags
	{
		None = 0,
		BackFace = 1 << 1,
		FrontFace = 1 << 2,
		All = 0x7FFFFFFF
	};
	ENUM_CLASS_FLAGS(CullModeFlags);

	enum class StencilOperator
	{
		Keep,
		Zero,
		Replace,
		IncrementAndClamp,
		DecrementAndClamp,
		Invert,
		IncrementAndWarp,
		DecrementAndWarp
	};
	enum class DepthOperator
	{
		Never = 0,
		Less = 1,
		Equal = 2,
		LessOrEqual = 3,
		Greater = 4,
		NotEqual = 5,
		GreaterOrEqual = 6,
		Always = 7
	};
	enum class BlendFactor : uint8_t
	{
		Zero, One,
		SrcColor, OneMinusSrcColor,
		DstColor, OneMinusDstColor,
		SrcAlpha, OneMinusSrcAlpha,
		DstAlpha, OneMinusDstAlpha,
		ConstantColor, OneMinusConstantColor,
		ConstantAlpha, OneMinusConstantAlpha,
		SrcAlphaSaturate
		
	};

	enum class BlendOp : uint8_t { Add, Subtract, ReverseSubtract, Min, Max };

	enum class ColorWriteMask : uint8_t
	{
		None = 0, R = 1, G = 2, B = 4, A = 8,
		RGB = R | G | B,
		RGBA = R | G | B | A
	};
	ENUM_CLASS_FLAGS(ColorWriteMask);

	enum class SamplesCount : uint8_t
	{
		X1 = 1 << 1,
		X2 = 1 << 2,
		X4 = 1 << 3,
		X8 = 1 << 4,
		X16 = 1 << 5,
		X32 = 1 << 6,
		X64 = 1 << 7,
	};
	ENUM_CLASS_FLAGS(SamplesCount);
}
