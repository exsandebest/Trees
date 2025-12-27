#include <tree.h>

Tree::Tree() : root(nullptr) {}
Tree::~Tree() = default;
void Tree::add(int) {}
void Tree::drop(int) {}
void Tree::clear() {}
Node* Tree::getRoot() { return this->root; }
