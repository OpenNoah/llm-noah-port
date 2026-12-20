# NoahQpe: the Qtopia/Opie (qpe) and Noah libNMGui pieces used by the NP1501 applications,
# reimplemented on Qt 6 Widgets: QPEApplication, device paths/fonts/theme, the device title
# bar (NMTitleBar, NMTitleButtonsInterface), NMQMainWindow, NMQWidget, NMQDialog,
# NMMessageBox (Qt 2 QMessageBox look), NMHelpBrowser and NMTagButton.
set(NOAHQPE_HEADERS
    include/noahfonts.h
    include/noahgbk.h
    include/noahpaths.h
    include/noahtheme.h
    include/noahstyle.h
    include/noahenv.h
    include/qpeapplication.h
    include/qt2lineedit.h
    include/qt2listview.h
    include/windowdecorationinterface.h
    include/nmtitlebuttonsinterface.h
    include/nmtitlebar.h
    include/nmqmainwindow.h
    include/nmqwidget.h
    include/edgeresizer.h
    include/nmqdialog.h
    include/nmmessagebox.h
    include/nmhelpbrowser.h
    include/nmtagbutton.h
)
set(NOAHQPE_SOURCES
    src/noahfonts.cpp
    src/noahgbk.cpp
    src/noahpaths.cpp
    src/noahtheme.cpp
    src/noahstyle.cpp
    src/noahenv.cpp
    src/qpeapplication.cpp
    src/qt2lineedit.cpp
    src/qt2listview.cpp
    src/nmtitlebuttonsinterface.cpp
    src/nmtitlebar.cpp
    src/nmqmainwindow.cpp
    src/nmqwidget.cpp
    src/edgeresizer.cpp
    src/nmqdialog.cpp
    src/nmmessagebox.cpp
    src/nmhelpbrowser.cpp
    src/nmtagbutton.cpp
)

add_library(NoahQpe STATIC ${NOAHQPE_SOURCES} ${NOAHQPE_HEADERS})
add_library(Noah::Qpe ALIAS NoahQpe)
target_include_directories(NoahQpe PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(NoahQpe PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets)
set_target_properties(NoahQpe PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(NOAH_QPE_DIR)
    target_compile_definitions(NoahQpe PRIVATE NOAH_DEFAULT_QPE_DIR="${NOAH_QPE_DIR}")
endif()
if(NOAH_DATA_DIR)
    target_compile_definitions(NoahQpe PRIVATE NOAH_DEFAULT_DATA_DIR="${NOAH_DATA_DIR}")
endif()
if(NOAH_FONT_DIR)
    target_compile_definitions(NoahQpe PRIVATE NOAH_DEFAULT_FONT_DIR="${NOAH_FONT_DIR}")
endif()
