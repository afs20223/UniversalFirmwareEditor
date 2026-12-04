cmake_minimum_required(VERSION 3.20)
project(UniversalFirmwareEditor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

add_library(ufe_core
    src/core/BinaryDocument.cpp
)
target_include_directories(ufe_core PUBLIC include)
target_link_libraries(ufe_core PUBLIC Qt6::Core)

add_executable(ufe
    app/main.cpp
    app/MainWindow.cpp
)
target_include_directories(ufe PRIVATE app)
target_link_libraries(ufe PRIVATE ufe_core Qt6::Widgets)