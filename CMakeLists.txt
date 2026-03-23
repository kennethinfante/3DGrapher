cmake_minimum_required(VERSION 3.15)
project(3DGrapherKen C CXX)

include(GenerateG1A)
include(GenerateG3A)
include(GenerateHH2Bin)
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
    src/cxxsupport.cpp
)

set(ASSETS)
set(ASSETS_fx)
set(ASSETS_cg)

fxconv_declare_assets(${ASSETS} ${ASSETS_fx} ${ASSETS_cg} WITH_METADATA)

option(DEBUG_KEYS "Show debug info on screen" OFF)

add_executable(3DGrapherKen ${SOURCES} ${ASSETS} ${ASSETS_${FXSDK_PLATFORM}})
target_compile_options(3DGrapherKen PRIVATE -Wall -Os)

if(DEBUG_KEYS)
  target_compile_definitions(3DGrapherKen PRIVATE DEBUG_KEYS)
endif()
target_compile_options(3DGrapherKen PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-nostdinc++ -fno-rtti -fno-exceptions>)
target_link_libraries(3DGrapherKen Gint::Gint)

if("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G)
  generate_g1a(TARGET 3DGrapherKen OUTPUT "3DGraph.g1a"
    NAME "3DGraph" ICON assets-fx/icon.png)
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fxCG50)
  generate_g3a(TARGET 3DGrapherKen OUTPUT "3DGraphKen.g3a"
    NAME "3DGraphKen" ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png)
endif()
