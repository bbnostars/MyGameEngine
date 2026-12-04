#pragma once
#include "glm/vec2.hpp"
namespace MyEngine
{
	namespace Geometry
	{
		struct AABB
		{
			glm::ivec2 min;
			glm::ivec2 max;
		};

		bool CheckAABBIntersection(const AABB& a, const AABB& b);
		AABB GetAABBIntersection(const AABB& a, const AABB& b);
	}
}
