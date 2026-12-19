# libsciparser: the SciCal expression parser, number formatter and libm wrappers.
# Plain C, carried over from the reverse-engineered vendor library (no Qt dependency).
add_library(SciParser STATIC sciparser.c sciparser.h)
add_library(Noah::SciParser ALIAS SciParser)
target_include_directories(SciParser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(SciParser PROPERTIES C_STANDARD 99 C_EXTENSIONS ON POSITION_INDEPENDENT_CODE ON)
# The vendor code mixes char / unsigned char buffers; keep the build quiet like the original.
target_compile_options(SciParser PRIVATE $<$<C_COMPILER_ID:GNU,Clang>:-Wno-pointer-sign -Wno-maybe-uninitialized>)
find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(SciParser PUBLIC ${MATH_LIBRARY})
endif()
