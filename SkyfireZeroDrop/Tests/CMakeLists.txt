# Core unit tests: plain C++, compiles in console (no UnityEngine).
add_executable(skyfire_tests
    test_core.cpp
)

target_include_directories(skyfire_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/Core
)

target_link_libraries(skyfire_tests PRIVATE skyfire_core)

if(MSVC)
    target_compile_options(skyfire_tests PRIVATE /W4 /std:c++20 /EHsc $<$<CONFIG:Release>:/O2>)
    target_link_options(skyfire_tests PRIVATE /SUBSYSTEM:CONSOLE)
else()
    target_compile_options(skyfire_tests PRIVATE -Wall -Wextra -std=c++20 $<$<CONFIG:Release>:-O2>)
endif()

# Allocation / warmup test harness (separate executable because it defines main())
add_executable(skyfire_alloc_tests
    test_alloc.cpp
)

target_include_directories(skyfire_alloc_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/Core
)

target_link_libraries(skyfire_alloc_tests PRIVATE skyfire_core)

if(MSVC)
    target_compile_options(skyfire_alloc_tests PRIVATE /W4 /std:c++20 /EHsc $<$<CONFIG:Release>:/O2>)
    target_link_options(skyfire_alloc_tests PRIVATE /SUBSYSTEM:CONSOLE)
else()
    target_compile_options(skyfire_alloc_tests PRIVATE -Wall -Wextra -std=c++20 $<$<CONFIG:Release>:-O2>)
endif()

add_custom_target(run_tests COMMAND skyfire_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS skyfire_tests)

# Acceptance test harness (all 106 §15 items)
add_executable(skyfire_acceptance
    AcceptanceTests.h
    AcceptanceTests.cpp
    AcceptanceRunner.cpp
)

target_include_directories(skyfire_acceptance PRIVATE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/Core
    ${PROJECT_SOURCE_DIR}/Presentation
)

target_link_libraries(skyfire_acceptance PRIVATE skyfire_core skyfire_presentation)

if(MSVC)
    target_compile_options(skyfire_acceptance PRIVATE /W4 /std:c++20 /EHsc $<$<CONFIG:Release>:/O2>)
    target_link_options(skyfire_acceptance PRIVATE /SUBSYSTEM:CONSOLE)
else()
    target_compile_options(skyfire_acceptance PRIVATE -Wall -Wextra -std=c++20 $<$<CONFIG:Release>:-O2>)
endif()

add_custom_target(run_acceptance COMMAND skyfire_acceptance
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS skyfire_acceptance)
