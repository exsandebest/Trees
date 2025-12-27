QT += testlib core
CONFIG += console testcase c++17
TEMPLATE = app
TARGET = trees-tests
INCLUDEPATH += ..

SOURCES += \
    ../node.cpp \
    ../tree.cpp \
    test_trees.cpp

HEADERS += \
    ../node.h \
    ../tree.h \
    ../AVLTree.h \
    ../RedBlackTree.h \
    ../SplayTree.h
