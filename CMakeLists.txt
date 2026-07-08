cmake_minimum_required(VERSION 3.18)
project(my_ai_agent)

set(CMAKE_CXX_STANDARD 17)

# Build llama.cpp from source (latest)
set(LLAMA_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LLAMA_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS ON)

add_subdirectory(external/llama-latest)

# Header paths
include_directories(src)
include_directories(external/llama-latest/include)
include_directories(external/llama-latest/ggml/include)

# Executable
add_executable(my_agent src/main.cpp)

# Link libraries
target_link_libraries(my_agent PRIVATE llama ggml)

if (WIN32)
    target_link_libraries(my_agent PRIVATE ws2_32 advapi32 shlwapi winhttp)
endif()

# GUI executable: launches the console agent and proxies I/O
add_executable(my_agent_gui WIN32 src/gui_main.cpp src/app.rc)
set_target_properties(my_agent_gui PROPERTIES OUTPUT_NAME LdragoGUI)

if (WIN32)
    target_link_libraries(my_agent_gui PRIVATE ws2_32 advapi32 shlwapi comdlg32 urlmon shell32)
endif()

if (WIN32)
    set(SETUP_PAYLOAD_RC "${CMAKE_CURRENT_BINARY_DIR}/setup_payload.rc")
    add_custom_command(
        OUTPUT "${SETUP_PAYLOAD_RC}"
        COMMAND "${CMAKE_COMMAND}"
            "-DOUT=${SETUP_PAYLOAD_RC}"
            "-DRESOURCE_HEADER=${CMAKE_CURRENT_SOURCE_DIR}/src/setup_resource.h"
            "-DGUI_EXE=$<TARGET_FILE:my_agent_gui>"
            "-DAGENT_EXE=$<TARGET_FILE:my_agent>"
            "-DGGML_DLL=$<TARGET_FILE:ggml>"
            "-DGGML_BASE_DLL=$<TARGET_FILE:ggml-base>"
            "-DGGML_CPU_DLL=$<TARGET_FILE:ggml-cpu>"
            "-DLLAMA_DLL=$<TARGET_FILE:llama>"
            "-P${CMAKE_CURRENT_SOURCE_DIR}/cmake/write_setup_payload.cmake"
        DEPENDS my_agent_gui my_agent ggml ggml-base ggml-cpu llama
        VERBATIM
    )
    add_executable(LdragoSetup WIN32 src/setup_main.cpp src/app.rc "${SETUP_PAYLOAD_RC}")
    target_link_libraries(LdragoSetup PRIVATE shell32 advapi32 comctl32 ole32)
    add_dependencies(LdragoSetup my_agent_gui my_agent)
    set_target_properties(LdragoSetup PROPERTIES OUTPUT_NAME LdragoSetup)
endif()
