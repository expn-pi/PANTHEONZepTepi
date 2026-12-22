#pragma once

#include <span>
#include <array>

// X, Y and Z

using Vertex = std::array<double, 3>;

struct Color
{
	float red;

	float green;

	float blue;
};

// The polygon only points to its vertices, which stay
// with whoever created it

struct PolygonData
{
	std::span<Vertex> vertices;

	Color color;

	bool isClosed;

	bool isOutlined;
};
