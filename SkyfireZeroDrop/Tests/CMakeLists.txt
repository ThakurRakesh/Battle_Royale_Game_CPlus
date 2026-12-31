# Core unit tests: plain C++, compiles in console (no UnityEngine).
add_executable(skyfire_tests
    test_core.cpp
    test_alloc.cpp
)

target_include_directories(skyfire_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/Core
)

target_link_libraries(skyfire_tests PRIVATE skyfire_core)

if(MSVC)
    target_compile_options(skyfire_tests PRIVATE /W4 /O2 /std:c++20 /EHsc)
    target_link_options(skyfire_tests PRIVATE /SUBSYSTEM:CONSOLE)
else()
    target_compile_options(skyfire_tests PRIVATE -Wall -Wextra -O2 -std=c++20)
endif()

add_custom_target(run_tests COMMAND skyfire_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS skyfire_tests)
