message(STATUS "Load ... package.cmake")

if(DEFINED VCPKG_CONFIG)
	include(${VCPKG_CONFIG})
endif()
list(APPEND CMAKE_TOOLCHAIN_FILE "C:/Development/cpp/vcpkg/scripts/buildsystems/vcpkg.cmake")

find_package(tomlplusplus CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

message("Toml: ${tomlplusplus}")
message("VCPKG: ${VCPKG_CONFIG}")

# include directories
SET(PACKAGE_DIRECTORIES
	"${CMAKE_SOURCE_DIR}/ThirdParty/imgui"
	"${CMAKE_SOURCE_DIR}/ThirdParty/imgui/backends"
	"${CMAKE_SOURCE_DIR}/ThirdParty"
)

# link libraries
SET(PACKAGE_LIBRARIES
	tomlplusplus::tomlplusplus
	nlohmann_json::nlohmann_json
)