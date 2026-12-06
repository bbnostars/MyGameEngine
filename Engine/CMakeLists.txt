add_library(Engine SHARED)

target_compile_definitions(Engine PRIVATE ENGINE_EXPORT)
target_compile_definitions(Engine PUBLIC GLM_ENABLE_EXPERIMENTAL)

target_sources(Engine
  PRIVATE
    src/Engine.cpp
    src/Camera.cpp
    src/Player.cpp
    src/Scene.cpp
    src/InputMgr.cpp
    src/Physics.cpp
    src/Renderer.cpp
    include/math/AABB.cpp

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
      include/Engine.h
      include/MapHelper.h
      include/EngineExport.h
      include/Camera.h 
      include/types/Size.h 
      include/types/MapSizeType.h
      include/math/AABB.h
      include/Player.h
      include/Scene.h 
      include/InputMgr.h 
      include/Physics.h 
      include/Renderer.h 
      include/enum/GameStatus.h)

target_link_libraries(Engine
  PUBLIC
    glm::glm
    RapidJSON
)