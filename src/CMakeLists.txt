add_subdirectory(Solver)
add_subdirectory(Renderer)
# add_subdirectory(Utils)

add_executable(${PROJECT_NAME}    
  main.cpp
  FluidGrid.cpp
  Common.cpp
  SimSettings.cpp
  cuda_test.cu
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE
    Solver
    Renderer
    # Utils
)

include_directories(Utils)

target_include_directories(${PROJECT_NAME}
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(${PROJECT_NAME}
  PUBLIC
    ${OPENGL_INCLUDE_DIR}
    ${CUDAToolkit_INCLUDE_DIRS}
)
