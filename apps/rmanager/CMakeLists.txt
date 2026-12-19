# rmanager -- the NP1501 resource manager (file manager), Qt 6 port.
#
# rmanagerui: the widget classes (the file browser window, the file list, the dialogs and
# the search result window).
add_library(rmanagerui STATIC
    nmfilebrowser.cpp nmfilebrowser.h
    rmcommon.cpp rmcommon.h
    nmfileheader.cpp nmfileheader.h
    nmfileview.cpp nmfileview.h
    nmfileitem.cpp nmfileitem.h
    nmshiftlabel.cpp nmshiftlabel.h
    nmfiletypeiconset.cpp nmfiletypeiconset.h
    nmfilerename.cpp nmfilerename.h
    nmdirectorycreate.cpp nmdirectorycreate.h
    nmfilesearch.cpp nmfilesearch.h
    nmsearchresult.cpp nmsearchresult.h
    nmresultview.cpp nmresultview.h
    nmresultitem.cpp nmresultitem.h
)
target_include_directories(rmanagerui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(rmanagerui PUBLIC Noah::Qpe)

add_executable(rmanager main.cpp)
target_link_libraries(rmanager PRIVATE rmanagerui)
install(TARGETS rmanager RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
