cmake_minimum_required (VERSION 3.25)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project ("PerfectAnnotation" DESCRIPTION "Annotation cxx lang" LANGUAGES CXX)

include(package.cmake)
#include(config.cmake)

file(GLOB_RECURSE PERFECT_ANNOTATION_SOURCE "source/*.cpp" "source/*.hpp")
file(GLOB_RECURSE IMGUI "${CMAKE_SOURCE_DIR}/ThirdParty/imgui/*.cpp")

set(TARGET_NAME ${PROJECT_NAME})

add_executable(${TARGET_NAME} ${IMGUI} "${CMAKE_SOURCE_DIR}/source/main.cpp" ${PERFECT_ANNOTATION_SOURCE} ${tomlplusplus})

#add_subdirectory("tests")

message("SOURCE: ${PACKAGE_DIRECTORIES}")
message("HEADERS: ${IMGUI_HEADERS}")

target_include_directories(${TARGET_NAME} PUBLIC
	"${CMAKE_SOURCE_DIR}/source"
    "${CMAKE_SOURCE_DIR}/source/cl"
    "${CMAKE_SOURCE_DIR}/source/exception"
    "${CMAKE_SOURCE_DIR}/ThirdParty/imgui"
	"${CMAKE_SOURCE_DIR}/ThirdParty/imgui/backends"
	"${CMAKE_SOURCE_DIR}/ThirdParty"
)

target_link_libraries(${TARGET_NAME} 
    PRIVATE
	${PACKAGE_LIBRARIES}
)

install(TARGETS ${TARGET_NAME}
        CONFIGURATIONS Debug
        ARCHIVE DESTINATION "debug/${TARGET_NAME}/lib"
        RUNTIME DESTINATION "debug/${TARGET_NAME}/bin"
        PUBLIC_HEADER DESTINATION "debug/${TARGET_NAME}")
install(TARGETS ${TARGET_NAME}
        CONFIGURATIONS Release
        ARCHIVE DESTINATION "release/${TARGET_NAME}/lib"
        RUNTIME DESTINATION "release/${TARGET_NAME}/bin"
        PUBLIC_HEADER DESTINATION "release/${TARGET_NAME}")