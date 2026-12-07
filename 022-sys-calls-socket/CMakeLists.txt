################################################################################
#
#   Don't directly run cmake, use make!
#   Example commands:
#       make
#       make help
#       make build
#       make run
#       make clean
#
################################################################################

cmake_minimum_required(VERSION 3.24)

set(CMAKE_BUILD_TYPE "Debug")

# --- OS specific configuration ---
# APPLE and BSD to clang, cause this is how it's done in the official raylib template
# !You can't use APPLE/BSD/LINUX before project() call, but if you set compiler after
# project call on some systems CMake may not find the compiler
# if (APPLE OR BSD)
#     set(CMAKE_C_COMPILER   clang)
#     set(CMAKE_CXX_COMPILER clang++)
# else()
    set(CMAKE_C_COMPILER   gcc)
    set(CMAKE_CXX_COMPILER g++)
# endif()

if ("${PROJECT_LANGUAGE}" STREQUAL "C")
    project("${PROJECT_NAME}" C)
elseif ("${PROJECT_LANGUAGE}" STREQUAL "C++")
    project("${PROJECT_NAME}" C CXX)
else()
    message(FATAL_ERROR "Unknown PROJECT_LANGUAGE \"${PROJECT_LANGUAGE}\", please set PROJECT_LANGUAGE to \"C\" or \"C++\"")
endif()


# --- Includes and settings ---
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Generate compile_commands.json



# === Our project ===
add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
  PRIVATE
      main.c
)


# --- Project properties ---
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${PROJECT_NAME})



# === OS and BUILD_TYPE specific configurations ===
target_compile_options(${PROJECT_NAME}
    PRIVATE
        -Wall            # Standard helpful warnings
        -Wextra          # Extra warnings
        # -Wpedantic       # Enforces strict ISO compliance
        # -Wconversion     # Warns about implicit conversions that may alter values
        # -Wshadow         # Warns if a local variable hides another variable
        # -Wuninitialized  # Warns if you use a variable before setting a value
        # -Wformat=2       # Warns about format string issues in functions like printf/TraceLog
        # -Werror          # Treat warning as errors
)
