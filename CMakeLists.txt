cmake_minimum_required(VERSION 3.16)
project(OjasEditor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


find_package(wxWidgets REQUIRED COMPONENTS net core base aui stc)
if(wxWidgets_USE_FILE) # not defined in CONFIG mode
    include(${wxWidgets_USE_FILE})
endif()

add_executable(editor
    editor/src/main.cpp
    editor/src/Design.cpp
    editor/src/App.cpp
    editor/src/MainFrame.cpp
    editor/src/EditorFile.cpp
    editor/src/EditorPage.cpp
)

target_link_libraries(editor ${wxWidgets_LIBRARIES})
