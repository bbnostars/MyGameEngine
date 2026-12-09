add_library(Engine SHARED)

target_compile_definitions(Engine PRIVATE ENGINE_EXPORT)
target_compile_definitions(Engine PUBLIC GLM_ENABLE_EXPERIMENTAL)
# 为了使用rapidjson
target_compile_definitions(Engine PUBLIC _SILENCE_CXX17_ITERATOR_BASE_CLASS_DEPRECATION_WARNING)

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
    src/error_code/FileError.cpp
    src/ResourceMgr.cpp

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
      include/enum/GameStatus.h 
      include/utils/JsonUtils.h 
      include/utils/EngineUtils.h 
      include/platform/Platform.h
      include/error_code/FileError.h
      include/enum/FileMode.h 
      include/ResourceMgr.h)

if(WIN32)
  target_sources(Engine
    PRIVATE
      src/platform/windows/Platform.cpp  
  )
elseif(APPLE)
  target_sources(Engine
    PRIVATE
      src/platform/macOS/Platform.cpp  
  )
elseif(UNIX)
  target_sources(Engine
    PRIVATE
      src/platform/linux/Platform.cpp  
  )
endif()

target_link_libraries(Engine
  PUBLIC
    glm::glm
    RapidJSON
)