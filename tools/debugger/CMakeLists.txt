# MockOS Debugger
# Simple debugger for MockOS applications

add_executable(mdbg
    main.cpp
    debugger.cpp
    breakpoint.cpp
    memory_viewer.cpp
)

target_include_directories(mdbg PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(mdbg PRIVATE
    Threads::Threads
)

target_compile_features(mdbg PRIVATE cxx_std_20)

# Set output directory
set_target_properties(mdbg PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install target
install(TARGETS mdbg
    RUNTIME DESTINATION bin
)
