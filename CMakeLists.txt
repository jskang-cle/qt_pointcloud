# Copyright (C) 2022 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

cmake_minimum_required(VERSION 3.16)
project(simple-qml LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

if(NOT DEFINED INSTALL_EXAMPLESDIR)
    set(INSTALL_EXAMPLESDIR "examples")
endif()

set(INSTALL_EXAMPLEDIR "${INSTALL_EXAMPLESDIR}")

find_package(Qt6 REQUIRED COMPONENTS 
    3DCore
    3DInput 
    3DLogic 
    3DQuick 
    3DQuickExtras 
    3DRender 
    Core 
    Gui 
    Qml 
    Quick 
    Widgets
    # ShaderTools
)

find_package(copick3d_api REQUIRED PATHS "D:/repos/copick3d_api/build/install")

qt_add_executable(simple-qml
    src/graphics/pointcloudgeometry.cpp
    src/graphics/pointcloudmaterial.cpp
    src/graphics/pointcloudrenderer.cpp
    src/graphics/pointcloudentity.cpp
    src/graphics/pointcloudloader.cpp
    src/main.cpp
)

# qt6_add_shaders(simple-qml "shaders"
#     PREFIX
#         "/"
#     FILES
#         "shader/point.vert"
#         "shader/point.frag"
# )

target_include_directories(simple-qml PRIVATE
    src
)

set_target_properties(simple-qml PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

target_link_libraries(simple-qml PUBLIC
    Qt::3DCore
    Qt::3DInput
    Qt::3DLogic
    Qt::3DQuick
    Qt::3DQuickExtras
    Qt::3DRender
    Qt::Core
    Qt::Gui
    Qt::Qml
    Qt::Quick
    Qt::Widgets
    copick3d_api::copick3d_api
)

# Resources:
set(simple-qml_resource_files
    "src/main.qml"
    "shader/point.vert"
    "shader/point.frag"
)

qt6_add_resources(simple-qml "simple-qml"
    PREFIX
        "/"
    FILES
        ${simple-qml_resource_files}
)

target_sources(simple-qml PRIVATE ${simple-qml_resource_files})

install(TARGETS simple-qml
    RUNTIME DESTINATION "${INSTALL_EXAMPLEDIR}"
    BUNDLE DESTINATION "${INSTALL_EXAMPLEDIR}"
    LIBRARY DESTINATION "${INSTALL_EXAMPLEDIR}"
)
