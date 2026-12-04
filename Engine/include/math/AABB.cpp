#include "AABB.h"
#include "glm/vec2.hpp"
#include <algorithm>


namespace MyEngine
{
	namespace Geometry
	{
		bool CheckAABBIntersection(const AABB& a, const AABB& b)
		{
			return (a.min.x <= b.max.x &&
					a.max.x >= b.min.x &&
					a.min.y <= b.max.y &&
					a.max.y >= b.min.y);
		}

		AABB GetAABBIntersection(const AABB& a, const AABB& b)
		{
			glm::ivec2 min = { std::max(a.min.x, b.min.x), std::max(a.min.y, b.min.y) };
			glm::ivec2 max = { std::min(a.max.x, b.max.x), std::min(a.max.y, b.max.y) };
			return AABB{ min, max };
		}
	}
}