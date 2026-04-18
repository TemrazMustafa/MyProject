cmake_minimum_required(VERSION 3.16)

project(Praktikum_PG2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        startScreen.cpp
        startscreen.h
        startscreen.ui
        abstractController.h
        abstractView.h
        active.h
        character.h
        door.h
        dungeonCrawler.h
        floor.h
        graphicalUI.h
        level.h
        passive.h
        pit.h
        portal.h
        ramp.h
        switch.h
        lootchest.h
        tile.h
        wall.h

        abstractController.cpp
        abstractView.cpp
        active.cpp
        character.cpp
        door.cpp
        dungeonCrawler.cpp
        floor.cpp
        graphicalUI.cpp
        level.cpp
        passive.cpp
        pit.cpp
        portal.cpp
        ramp.cpp
        switch.cpp
        lootchest.cpp
        tile.cpp
        wall.cpp

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Praktikum_PG2
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}


        startscreen.h
        startscreen.h
        startscreen.ui
        resources.qrc
        terminalUI.h
        terminalUI.cpp
        LevelCharger.h
        LevelCharger.cpp
        myList.h
        myList.cpp
        StationaryController.h
        StationaryController.cpp
        GuardController.h
        GuardController.cpp
        gameover.h gameover.cpp gameover.ui
        lootchest.h
        lootchest.cpp
        attackController.h
        attackController.cpp






    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Praktikum_PG2 APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Praktikum_PG2 SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Praktikum_PG2
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Praktikum_PG2 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Praktikum_PG2)
endif()
set_target_properties(Praktikum_PG2 PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Praktikum_PG2
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Praktikum_PG2)
endif()
