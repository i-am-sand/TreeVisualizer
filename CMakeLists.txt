cmake_minimum_required(VERSION 3.16)

project(TreeVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(TreeVisualizer
    main_qt.cpp

    MainWindow.h
    MainWindow.cpp

    TreeCanvas.h
    TreeCanvas.cpp

    TreeManager.h
    TreeManager.cpp

    AVL.h
    AVL.cpp

    RB.h
    RB.cpp

    Treap.h
    Treap.cpp

    Splay.h
    Splay.cpp

    BTree.h
    BTree.cpp
)

target_link_libraries(TreeVisualizer PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)