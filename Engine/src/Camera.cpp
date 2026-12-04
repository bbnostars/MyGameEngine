#include "Camera.h"

namespace MyEngine
{
    Camera::Camera(const glm::ivec2& initialPosition, Size initialSize)
        : _centerPos(initialPosition), _cameraSize(initialSize)
    {
    }
}
