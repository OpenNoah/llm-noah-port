cmake_minimum_required(VERSION 3.21)

project(NoahPort
    VERSION 0.1.0
    DESCRIPTION "Qt6 ports of the Noah NP1501 (Opie/Qtopia, Qt 2.3) applications"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 99)
set(CMAKE_AUTOMOC ON)

# Run-time asset trees, copied from the vendor rootfs into assets/ by scripts/import-assets.py
# (not part of the repository; same layout as the device:
# assets/QtPalmtop = /mnt/ProgFS/QtPalmtop, assets/Data = /mnt/Data). The defaults point at the
# source tree; installed binaries look in <prefix>/share/noah first. QPEDIR / OPIEDIR /
# NOAH_DATA_DIR in the environment override both (e.g. a complete extracted firmware copy).
set(NOAH_QPE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets/QtPalmtop" CACHE PATH
    "Default QtPalmtop directory (firmware pictures, help, themes) used at run time")
set(NOAH_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets/Data" CACHE PATH
    "Default data directory (the device's /mnt/Data; sounds)")
set(NOAH_FONT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts" CACHE PATH
    "Default directory of the device bitmap fonts (scripts/convert-fonts.py output)")

foreach(_dir NOAH_QPE_DIR NOAH_DATA_DIR NOAH_FONT_DIR)
    if(NOT IS_DIRECTORY "${${_dir}}")
        message(WARNING "${_dir} (${${_dir}}) does not exist. The vendor files are not part of the "
                        "repository: run scripts/import-assets.py <firmware rootfs>.")
    endif()
endforeach()

include(GNUInstallDirs)
install(FILES noah.env.example DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY assets/QtPalmtop assets/Data assets/fonts DESTINATION ${CMAKE_INSTALL_DATADIR}/noah
        OPTIONAL)

option(NOAH_BUILD_TESTS "Build the unit tests" ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Gui Widgets)
find_package(Qt6 QUIET COMPONENTS Multimedia)

add_subdirectory(libs)
add_subdirectory(apps)

if(NOAH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
