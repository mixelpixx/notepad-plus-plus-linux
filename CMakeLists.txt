cmake_minimum_required(VERSION 3.16)
project(NotepadPlusPlusLinux 
    VERSION 1.2.0
    DESCRIPTION "Native Linux port of Notepad++ text editor"
    HOMEPAGE_URL "https://github.com/yourusername/notepad-plus-plus-linux"
    LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Build type default
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Find Qt6 (or Qt5 as fallback)
find_package(Qt6 COMPONENTS Core Widgets Xml PrintSupport Network QUIET)
if(Qt6_FOUND)
    find_package(Qt6Svg QUIET)
    set(Qt6_FOUND TRUE)
endif()
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Core Widgets Xml Network REQUIRED)
    set(QSCINTILLA_LIB qscintilla2_qt5)
    message(STATUS "Using Qt5")
else()
    set(QSCINTILLA_LIB qscintilla2_qt6)
    message(STATUS "Using Qt6")
endif()

# Find QScintilla
find_library(QSCINTILLA_LIBRARY ${QSCINTILLA_LIB})
if(NOT QSCINTILLA_LIBRARY)
    message(FATAL_ERROR "QScintilla library not found. Install libqscintilla2-qt6-dev (or qt5 version)")
else()
    message(STATUS "Found QScintilla: ${QSCINTILLA_LIBRARY}")
endif()

# QScintilla headers (global, also needed by AUTOMOC)
execute_process(COMMAND dpkg-architecture -qDEB_HOST_MULTIARCH
    OUTPUT_VARIABLE MULTIARCH OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(NOT MULTIARCH)
    set(MULTIARCH "x86_64-linux-gnu")
endif()
if(Qt6_FOUND)
    include_directories(/usr/include/${MULTIARCH}/qt6)
else()
    include_directories(/usr/include/${MULTIARCH}/qt5)
endif()

# Source files
set(SOURCES
    main.cpp
    core/Application.cpp
    core/MainWindow.cpp
    core/MainWindow_impl.cpp
    core/EditorWidget.cpp
    core/Macro.cpp
    core/MacroStorage.cpp
    core/MacroManager.cpp
    core/BackupManager.cpp
    platform/LinuxPlatform.cpp
    utils/ConfigManager.cpp
    ui/FindReplaceDialog.cpp
    ui/FindInFilesDialog.cpp
    ui/DocumentMapWidget.cpp
    ui/DocumentMapPanel.cpp
    ui/PreferencesDialog.cpp
    ui/IncrementalSearchBar.cpp
    ui/ClickableLabel.cpp
    ui/FunctionListPanel.cpp
    ui/WorkspacePanel.cpp
    ui/DocumentSwitcher.cpp
)

# Header files (for MOC)
set(HEADERS
    core/Application.h
    core/MainWindow.h
    core/EditorWidget.h
    core/Macro.h
    core/MacroStorage.h
    core/MacroManager.h
    core/BackupManager.h
    platform/PlatformInterface.h
    utils/ConfigManager.h
    ui/FindReplaceDialog.h
    ui/FindInFilesDialog.h
    ui/DocumentMapWidget.h
    ui/DocumentMapPanel.h
    ui/PreferencesDialog.h
    ui/IncrementalSearchBar.h
    ui/ClickableLabel.h
    ui/FunctionListPanel.h
    ui/WorkspacePanel.h
    ui/DocumentSwitcher.h
)

# Qt resource files (AUTORCC handles compilation)
set(RESOURCES
    resources/resources.qrc
)

# Create executable
add_executable(notepadplusplus ${SOURCES} ${HEADERS} ${RESOURCES})

# Link Qt libraries
if(Qt6_FOUND)
    if(Qt6Svg_FOUND)
        target_link_libraries(notepadplusplus Qt6::Core Qt6::Network Qt6::Widgets Qt6::Xml Qt6::Svg Qt6::PrintSupport ${QSCINTILLA_LIBRARY})
        message(STATUS "Qt6::Svg linked - SVG icons enabled")
    else()
        target_link_libraries(notepadplusplus Qt6::Core Qt6::Network Qt6::Widgets Qt6::Xml Qt6::PrintSupport ${QSCINTILLA_LIBRARY})
        message(STATUS "Qt6::Svg not found - SVG icons may not render")
    endif()
    target_include_directories(notepadplusplus PRIVATE
        /usr/include/${MULTIARCH}/qt6
    )
else()
    target_link_libraries(notepadplusplus Qt5::Core Qt5::Network Qt5::Widgets Qt5::Xml Qt5::PrintSupport ${QSCINTILLA_LIBRARY})
endif()

# Compiler flags
target_compile_options(notepadplusplus PRIVATE
    -Wall -Wextra -Wpedantic
    $<$<CONFIG:Debug>:-g -O0>
    $<$<CONFIG:Release>:-O3 -DNDEBUG>
    $<$<CONFIG:RelWithDebInfo>:-O2 -g>
)

# Set target properties
set_target_properties(notepadplusplus PROPERTIES
    OUTPUT_NAME "notepadplusplus"
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

# Installation
install(TARGETS notepadplusplus
    RUNTIME DESTINATION bin
    COMPONENT Runtime
)

# Install documentation
install(FILES 
    README.md
    LICENSE
    CHANGELOG.md
    CONTRIBUTING.md
    DESTINATION share/doc/notepadplusplus
    COMPONENT Documentation
)

install(DIRECTORY docs/
    DESTINATION share/doc/notepadplusplus
    COMPONENT Documentation
)

# Install translations
install(FILES 
    translations/notepadplusplus_de.qm
    DESTINATION share/notepadplusplus/translations
    COMPONENT Translations
    OPTIONAL
)

# Install desktop file
install(FILES
    data/notepadplusplus.desktop
    DESTINATION share/applications
    COMPONENT Runtime
)

# Install hicolor icons (scalable SVG + all pre-generated PNG sizes)
install(FILES
    data/icons/hicolor/scalable/apps/notepadplusplus.svg
    DESTINATION share/icons/hicolor/scalable/apps
    COMPONENT Runtime
)
foreach(size 16 22 24 32 48 64 96 128 256)
    install(FILES
        data/icons/hicolor/${size}x${size}/apps/notepadplusplus.png
        DESTINATION share/icons/hicolor/${size}x${size}/apps
        COMPONENT Runtime
    )
endforeach()

# CPack configuration (must be set BEFORE include(CPack))
set(CPACK_PACKAGE_NAME "notepadplusplus")
set(CPACK_PACKAGE_VENDOR "Notepad++ Linux Project")
set(CPACK_PACKAGE_VERSION_MAJOR 1)
set(CPACK_PACKAGE_VERSION_MINOR 2)
set(CPACK_PACKAGE_VERSION_PATCH 0)
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Native Linux port of Notepad++ text editor")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_CONTACT "chris_stockslager@comcast.net")

# DEB package configuration
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6core6t64, libqt6widgets6t64, libqscintilla2-qt6-15")
set(CPACK_DEBIAN_PACKAGE_SECTION "editors")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "https://github.com/mixelpixx/notepad-plus-plus-linux")

# RPM package configuration
set(CPACK_RPM_PACKAGE_REQUIRES "qt6-qtbase, qscintilla-qt6")
set(CPACK_RPM_PACKAGE_GROUP "Applications/Editors")

include(CPack)

# Display build information
message(STATUS "")
message(STATUS "Build Configuration:")
message(STATUS "  Project: ${PROJECT_NAME} ${PROJECT_VERSION}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "")