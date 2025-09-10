# MockOS Assembler
# Simple assembler for MockOS assembly language

add_executable(masm
    main.cpp
    assembler.cpp
    parser.cpp
    symbol_table.cpp
)

target_include_directories(masm PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(masm PRIVATE
    Threads::Threads
)

target_compile_features(masm PRIVATE cxx_std_20)

# Set output directory
set_target_properties(masm PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install target
install(TARGETS masm
    RUNTIME DESTINATION bin
)
