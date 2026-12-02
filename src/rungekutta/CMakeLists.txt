# ---------------------------------------------------------------------------
# rungekutta: static library
# ---------------------------------------------------------------------------

# The templates are defined in rungekutta.cpp (not in the header) and are
# explicitly instantiated at the end of that file for float, double and
# long double, so the file is compiled directly as part of the library.
add_library(rungekutta STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/rungekutta.cpp"
)
add_library(rungekutta::rungekutta ALIAS rungekutta)

# The parent directory is exposed so that
#   #include <rungekutta/rungekutta.h>
# works for every target linking this library.
target_include_directories(rungekutta PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)

# The test sources use RungeKutta / RungeKuttaSystem without the rk:: prefix.
# Since the sources must stay untouched, a header containing
# "using namespace rk;" is force-included into every target linking the library
# (INTERFACE: it does not affect the library itself).
file(GENERATE
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/rk_using.h"
    CONTENT
"#pragma once
#include <rungekutta/rungekutta.h>
using namespace rk;
"
)

if(MSVC)
    target_compile_options(rungekutta INTERFACE
        "/FI${CMAKE_CURRENT_BINARY_DIR}/rk_using.h")
else()
    target_compile_options(rungekutta INTERFACE
        "SHELL:-include ${CMAKE_CURRENT_BINARY_DIR}/rk_using.h")
endif()