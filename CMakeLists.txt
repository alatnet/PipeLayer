cmake_minimum_required(VERSION 3.16)

project(PipeLayer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools DBus)

set(TS_FILES
    src/Translations/PipeLayer_en_US.ts)

set(PROJECT_SOURCES




        ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(PipeLayer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}


        src/main.cpp
        src/Forms/mainwindow.ui
        src/Forms/keyboard.h src/Forms/keyboard.cpp src/Forms/keyboard.ui
        src/Forms/mainwindow.h src/Forms/mainwindow.cpp
        src/Forms/mappingui_v1.h src/Forms/mappingui_v1.cpp src/Forms/mappingui_v1.ui
        src/Forms/profile_v1.h src/Forms/profile_v1.cpp src/Forms/profile_v1.ui

        src/Forms/mouse.h src/Forms/mouse.cpp src/Forms/mouse.ui
        src/Enums.h
        src/Forms/gamepad.cpp src/Forms/gamepad.h src/Forms/gamepad.ui
        src/Forms/touchpad.h src/Forms/touchpad.cpp src/Forms/touchpad.ui
        src/Forms/touchscreen.h src/Forms/touchscreen.cpp src/Forms/touchscreen.ui
        src/DeviceProfileV1.h
        src/YAMLSerializable.h

        src/Events/KeyboardEvent.h
        src/Events/KeyboardEvent.cpp
        src/Events/DBusEvent.h src/Events/DBusEvent.cpp
        src/Events/GamepadEvent.h src/Events/GamepadEvent.cpp
        src/EnumUtils.h
        src/Events/MouseEvent.h src/Events/MouseEvent.cpp
        src/Events/TouchscreenEvent.h src/Events/TouchscreenEvent.cpp
        src/Events/TouchpadEvent.h src/Events/TouchpadEvent.cpp



        src/Events/EventFactory.h src/Events/EventFactory.cpp
        src/Mappings/MappingV1.cpp src/Mappings/MappingV1.h
        src/Mappings/MappingFactory.h src/Mappings/MappingFactory.cpp
        src/Profiles/ProfileV1.h src/Profiles/ProfileV1.cpp

        src/Profiles/ProfileFactory.h src/Profiles/ProfileFactory.cpp
        src/Events/Events.h
        src/Events/EventBase.cpp src/Events/EventBase.h src/Mappings/MappingBase.h src/Profiles/ProfileBase.h
        src/Events/EventUtils.h
        src/Forms/profilemain.h src/Forms/profilemain.cpp src/Forms/profilemain.ui
        src/Forms/deviceprofilemain.h src/Forms/deviceprofilemain.cpp src/Forms/deviceprofilemain.ui
        src/Forms/profileadddialog.h src/Forms/profileadddialog.cpp src/Forms/profileadddialog.ui








    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET PipeLayer APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else()
    if(ANDROID)
        add_library(PipeLayer SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(PipeLayer
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

add_subdirectory(./Third-Party/yaml-cpp)
add_subdirectory(./Third-Party/magic_enum)

target_link_libraries(
    PipeLayer
        PRIVATE
            Qt${QT_VERSION_MAJOR}::Widgets
            Qt${QT_VERSION_MAJOR}::DBus
            yaml-cpp::yaml-cpp
            magic_enum
        )

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.PipeLayer)
endif()
set_target_properties(PipeLayer PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS PipeLayer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(PipeLayer)
endif()
