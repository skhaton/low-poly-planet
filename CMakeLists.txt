
cmake_minimum_required(VERSION 3.5)

set(ROOT "${CMAKE_CURRENT_LIST_DIR}")

project(shaderpipeline)

option(USE_SOLUTION "Use solution" OFF)

# Add project files
include_directories("include/")

# Check C++ compiler support
include(CheckCXXCompilerFlag)

CHECK_CXX_COMPILER_FLAG("-std=c++11" COMPILER_SUPPORTS_CXX11)
CHECK_CXX_COMPILER_FLAG("-std=c++0x" COMPILER_SUPPORTS_CXX0X)

if(COMPILER_SUPPORTS_CXX11)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
elseif(COMPILER_SUPPORTS_CXX0X)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++0x")
else()
  message(STATUS "The compiler ${CMAKE_CXX_COMPILER} has no C++11 support. Please use a different C++ compiler.")
endif()

# OpenGL library
if(NOT CMAKE_VERSION VERSION_LESS "3.11")
  cmake_policy(SET CMP0072 NEW)
endif()

find_package(OpenGL REQUIRED)

if(USE_SOLUTION)
  add_definitions("-DUSE_SOLUTION")
endif()

# GLFW
if(NOT TARGET glfw)
  set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL " " FORCE)
  set(GLFW_BUILD_TESTS OFF CACHE BOOL " " FORCE)
  set(GLFW_BUILD_DOCS OFF CACHE BOOL " " FORCE)
  set(GLFW_INSTALL OFF CACHE BOOL " " FORCE)

  add_subdirectory(${ROOT}/glfw glfw)
endif()

# GLAD
add_subdirectory(${ROOT}/glad glad)

# Final Project: Assignment 5 + Assignment 6
add_executable(${PROJECT_NAME}
  main.cpp
  meshes/src/sphere.cpp
  meshes/src/cube.cpp
  meshes/src/per_face_normals.cpp
  meshes/src/triangle_area_normal.cpp
)

# Assignment 6 headers
target_include_directories(${PROJECT_NAME} PRIVATE
  ${ROOT}/meshes/include
)

# Existing dependencies
target_include_directories(${PROJECT_NAME} SYSTEM PUBLIC ${OPENGL_INCLUDE_DIR})
target_include_directories(${PROJECT_NAME} SYSTEM PUBLIC ${ROOT}/eigen/)
target_include_directories(${PROJECT_NAME} SYSTEM PUBLIC ${ROOT}/glfw/include)
target_include_directories(${PROJECT_NAME} SYSTEM PUBLIC ${ROOT}/glad/include)

# Link libraries
target_link_libraries(${PROJECT_NAME}
  glfw
  ${OPENGL_gl_LIBRARY}
  glad
)

# Assignment 7: original forward kinematics
target_sources(${PROJECT_NAME} PRIVATE kinematics/src/forward_kinematics.cpp kinematics/src/euler_angles_to_transform.cpp)
target_include_directories(${PROJECT_NAME} PRIVATE ${ROOT}/kinematics/include)
