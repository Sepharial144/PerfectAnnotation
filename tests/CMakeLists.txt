find_package(GTest CONFIG REQUIRED)
enable_testing()
message(STATUS "Test framework: ${GTest}")

file(GLOB_RECURSE UNIT_SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/unit/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/unit/*.cpp")

set(EXECUTION_TEST_FILE ${PROJECT_NAME}-unit-test)

add_executable(${EXECUTION_TEST_FILE} ${UNIT_SRC_FILES} ${PERFECT_ANNOTATION_SOURCE})

target_link_libraries(${EXECUTION_TEST_FILE} PRIVATE GTest::gmock GTest::gtest GTest::gmock_main GTest::gtest_main)

message("source ${CMAKE_SOURCE_DIR}/source")

target_include_directories(${EXECUTION_TEST_FILE} PRIVATE 
	"${CMAKE_SOURCE_DIR}/source"
	${PACKAGE_INCLUDE_DIR}
)

add_test(unit ${EXECUTION_TEST_FILE})

## ! --- Unit testing