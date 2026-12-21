# VLE -- the NP1501 electricity laboratory (virtual lab), Qt 6 port.
#
# vlecore: the simulator and its canvas (the circuit data, the solver, the program
# interpreter, the drawing, the canvas widget). Carried over from the reverse-engineered
# vendor source with the Qt 2 calls changed to Qt 6 (qt2compat.h holds the few shims).
add_library(vlecore STATIC
    vlmath.cpp vlmath.h
    vlallbl.cpp vlallbl.h
    vlcal.cpp
    vlcrypt.cpp vlcrypt.h
    vlfactdata.cpp
    vldlk.cpp vlcanvasdata.h vlfungraph.h str32.h
    vlpainter.cpp vlpainter.h
    vledraw.cpp vledraw.h
    vlecanvasview.cpp vlecanvasview.h
    nk2mp3.cpp nk2mp3.h
    nk2messagebox.cpp nk2messagebox.h
    vlfile.cpp vlfree.cpp vlstorage.cpp vlstorage.h
    nk2skinbutton.cpp nk2skinbutton.h mytoolbar.cpp mytoolbar.h
    nk2dialog.cpp nk2dialog.h vletoolbox.cpp vletoolbox.h
    vlemainwindow.cpp vlemainwindow.h
    nk2table.cpp nk2table.h nk2lineedit.cpp nk2lineedit.h vllineedit.cpp vllineedit.h
    vlkeyboardpanel.cpp vlkeyboardpanel.h vletablabel.cpp vletablabel.h
    vlexianglabel.cpp vlexianglabel.h vledianzu.cpp vledianzu.h qt2widgets.h
    vlecellset.cpp vleoutwin.cpp vleyibiao.cpp vleyibiaopan.cpp vlebulbchoice.cpp vlebaoxiansi.cpp
    vlejidianqi.cpp vlexianquancitie.cpp vleqiegecilixian.cpp vlefadianji.cpp vleheihezi.cpp
    vleinputpassword.cpp vlcolorlabel.cpp vlcolordialog.cpp colorpanelbutton.cpp
    vleprogramwnd.cpp vlevariantwnd.cpp vlevarianteditwnd.cpp
    vlecurvewnd.cpp vlecurvesetup.cpp vlebaseattr.cpp vlerelatedvarb.cpp vlevarbcurve.cpp vlenoteedit.cpp
    dialogs_pending.h qt2compat.h
)
target_include_directories(vlecore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/compat")
target_link_libraries(vlecore PUBLIC Noah::Qpe Noah::MadPlayer rmanagerui)
target_compile_options(vlecore PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-w>)

# vle_probe: development tool (opens a .vle experiment, solves, writes a PNG).
add_executable(vle_probe tools/vle_probe.cpp)
target_link_libraries(vle_probe PRIVATE vlecore)

add_executable(vle_dialogs tools/vle_dialogs.cpp)
target_link_libraries(vle_dialogs PRIVATE vlecore)

add_executable(VLE main.cpp)
target_link_libraries(VLE PRIVATE vlecore)
install(TARGETS VLE RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
