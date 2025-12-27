#include <node.h>

Node::Node() : l(nullptr), r(nullptr), key(0) {}
Node::~Node() = default;
int Node::getType() { return -1; }
Node* Node::getL() { return this->l; }
Node* Node::getR() { return this->r; }
int Node::getKey() { return this->key; }
