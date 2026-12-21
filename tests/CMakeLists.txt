# Unit tests (ctest). The core tests need no display; the UI test runs offscreen.
find_package(Qt6 6.2 REQUIRED COMPONENTS Test)

add_executable(tst_scical_core tst_scical_core.cpp)
target_link_libraries(tst_scical_core PRIVATE Qt6::Test scicalcore)
add_test(NAME scical_core COMMAND tst_scical_core)

add_executable(tst_scical_ui tst_scical_ui.cpp)
target_link_libraries(tst_scical_ui PRIVATE Qt6::Test scicalui)
target_include_directories(tst_scical_ui PRIVATE "${CMAKE_SOURCE_DIR}/apps/scical")
# The simple page reads its speaker setting (key-click sounds) at start-up; an empty
# directory with the file set to 0 keeps the test silent.
set(_tst_dir "${CMAKE_CURRENT_BINARY_DIR}/ui")
file(MAKE_DIRECTORY "${_tst_dir}/settings")
file(WRITE "${_tst_dir}/settings/calcSpeakerBin.conf" "0")
add_test(NAME scical_ui COMMAND tst_scical_ui)
set_tests_properties(scical_ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;NOAH_SETTINGS_DIR=${_tst_dir}/settings;QPEDIR=${NOAH_QPE_DIR}")

add_executable(tst_rmanager tst_rmanager.cpp)
target_link_libraries(tst_rmanager PRIVATE Qt6::Test rmanagerui)
add_test(NAME rmanager COMMAND tst_rmanager)
set_tests_properties(rmanager PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QPEDIR=${NOAH_QPE_DIR}")

add_executable(tst_vle tst_vle.cpp)
target_link_libraries(tst_vle PRIVATE Qt6::Test vlecore)
add_test(NAME vle COMMAND tst_vle)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/vle")
set_tests_properties(vle PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QPEDIR=${NOAH_QPE_DIR};NOAH_SETTINGS_DIR=${CMAKE_CURRENT_BINARY_DIR}/vle;HOME=${CMAKE_CURRENT_BINARY_DIR}/vle")
