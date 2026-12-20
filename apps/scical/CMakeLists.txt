# SciCal: the NP1501 calculator (simple and scientific pages).
#
# scicalcore: the C-level calculator of the vendor libscical.so (formula entry, operator
# stack, number bases, key translation), carried over unchanged from the reverse-engineered
# source. It has no Qt dependency and is also used by the tests.
add_library(scicalcore STATIC
    core/scical_calc.c
    core/scical_conv.cpp
    core/scical_keys.cpp
    core/scical_c.h
    core/scical_formula.inc
)
target_include_directories(scicalcore PUBLIC core)
target_link_libraries(scicalcore PUBLIC Noah::SciParser)
set_source_files_properties(core/scical_calc.c PROPERTIES COMPILE_OPTIONS
    "$<$<C_COMPILER_ID:GNU,Clang>:-Wno-pointer-sign;-Wno-implicit-function-declaration>")
set_target_properties(scicalcore PROPERTIES C_STANDARD 99 C_EXTENSIONS ON)

# scicalui: the Qt widgets (the two calculator pages and their line edits).
add_library(scicalui STATIC
    scical_debug.cpp
    scical_debug.h
    calcstretch.cpp calcstretch.h
    scical_pictures.inc
    nk2calculator.cpp nk2calculator.h
    nk2lineedit.cpp nk2lineedit.h
    nk2multilineedit.cpp nk2multilineedit.h
    nk2scical.cpp nk2scical.h
    nk2scicalimpl.cpp nk2scicalimpl.h
    nk2simplecal.cpp nk2simplecal.h
    nk2simplecalimpl.cpp nk2simplecalimpl.h
)
target_link_libraries(scicalui PUBLIC scicalcore Noah::Qpe PRIVATE Noah::MadPlayer)

add_executable(SciCal main.cpp)
target_link_libraries(SciCal PRIVATE scicalui Noah::MadPlayer)
install(TARGETS SciCal RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
