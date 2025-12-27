QT += core gui testlib widgets
CONFIG += qt warn_on console c++11
TEMPLATE = app
TARGET = trees_tests

INCLUDEPATH += ..

SOURCES += \
    test_trees.cpp \
    ../mainwindow.cpp \
    ../node.cpp \
    ../tree.cpp \
    ../Vertex.cpp

HEADERS += \
    ../AVLTree.h \
    ../RedBlackTree.h \
    ../SplayTree.h \
    ../mainwindow.h \
    ../node.h \
    ../tree.h \
    ../Vertex.h

FORMS += \
    ../mainwindow.ui

RESOURCES += \
    ../src.qrc
