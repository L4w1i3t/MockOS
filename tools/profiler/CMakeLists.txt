# MockOS Profiler
# Performance profiler for MockOS applications

add_executable(mprof
    main.cpp
    profiler.cpp
    analyzer.cpp
    reporter.cpp
)

target_include_directories(mprof PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(mprof PRIVATE
    Threads::Threads
)

target_compile_features(mprof PRIVATE cxx_std_20)

# Set output directory
set_target_properties(mprof PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install target
install(TARGETS mprof
    RUNTIME DESTINATION bin
)
