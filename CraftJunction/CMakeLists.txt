cmake_minimum_required(VERSION 3.24) # FetchContent with integrated find_package() is available in 3.24+
project(CraftJunction)


# Generate compile_commands.json
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# Dependencies
include(FetchContent)

find_package(Vulkan REQUIRED)

FetchContent_Declare(
	glfw
	GIT_REPOSITORY https://github.com/glfw/glfw.git
	)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(glfw)



FetchContent_Declare(
	glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG 1.0.1
	GIT_SHALLOW TRUE

	)

FetchContent_MakeAvailable(glm)
FetchContent_Declare(
	VulkanMemoryAllocator
	GIT_REPOSITORY https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator 
	GIT_TAG       v3.3.0 
	GIT_SHALLOW TRUE


	)
FetchContent_MakeAvailable(VulkanMemoryAllocator)

#

file(GLOB_RECURSE SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_executable(res ${SOURCES})
#add_executable(res main.cpp)

target_link_libraries(res PRIVATE glfw Vulkan::Vulkan  glm::glm GPUOpen::VulkanMemoryAllocator)


#------ shader (compling with glslc)
find_program(GLSLC glslc HINTS $ENV{VULKAN_SDK}/Bin REQUIRED)

file(GLOB SHADER_SOURCES CONFIGURE_DEPENDS
	${CMAKE_SOURCE_DIR}/shaders/*.vert
	${CMAKE_SOURCE_DIR}/shaders/*.frag
	)

set(SPV_FILES "")
foreach(SHADER ${SHADER_SOURCES})
	get_filename_component(SHADER_NAME ${SHADER} NAME)
	set(SPV ${CMAKE_SOURCE_DIR}/shaders/${SHADER_NAME}.spv)
	add_custom_command(
		OUTPUT ${SPV}
		COMMAND ${GLSLC} ${SHADER} -o ${SPV}
		DEPENDS ${SHADER}
		COMMENT "Compiling ${SHADER_NAME}"

		)
	list(APPEND SPV_FILES ${SPV})
endforeach()

add_custom_target(shaders DEPENDS ${SPV_FILES})
add_dependencies(res shaders)
