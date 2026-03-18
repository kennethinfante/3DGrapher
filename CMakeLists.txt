cmake_minimum_required(VERSION 3.15)
project(3DGrapherKen C CXX)

include(GenerateG1A)
include(Fxconv)

find_package(Gint 2.11 REQUIRED)

set(SOURCES
    src/Main.cpp
    src/Game.cpp
    src/GameStatus.cpp
    src/Renderer.cpp
    src/Grapher.cpp
    src/Menu.cpp
    src/EditTextState.cpp
    src/VWindow.cpp
    src/View.cpp
    src/ButtonUI.cpp
    src/GrapherOverlay.cpp
    src/Function.cpp
    src/Mesh.cpp
    src/Object.cpp
    src/math3d.cpp
    src/Point.cpp
    src/Triangle.cpp
    src/uString.cpp
    src/Evaluate.cpp
    src/EVALD.c
    src/CommonUtil.cpp
    src/cxxsupport.cpp
)

set(ASSETS)

fxconv_declare_assets(${ASSETS})

add_executable(3DGrapherKen ${SOURCES} ${ASSETS})
target_compile_options(3DGrapherKen PRIVATE -Wall -Os)
target_compile_options(3DGrapherKen PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-nostdinc++ -fno-rtti -fno-exceptions>)
target_link_libraries(3DGrapherKen Gint::Gint)

generate_g1a(TARGET 3DGrapherKen OUTPUT "3DGraph.g1a"
    NAME "3DGraph" ICON assets-fx/icon.png)
