#include <QApplication>
#include <QtTest>
#include <algorithm>
#include <cmath>
#include <optional>

#include "../AVLTree.h"
#include "../RedBlackTree.h"
#include "../SplayTree.h"
#include "../mainwindow.h"

namespace {
bool isNil(RBNode* node) { return node && node == node->l && node == node->r; }

RBNode* findNil(RBNode* node) {
    if (!node) {
        return nullptr;
    }
    if (isNil(node)) {
        return node;
    }
    RBNode* candidate = findNil(node->l);
    if (candidate) {
        return candidate;
    }
    return findNil(node->r);
}

void collectKeys(Node* node, QVector<int>& keys) {
    if (!node) {
        return;
    }
    if (node->getType() == TTRB) {
        RBNode* rbNode = dynamic_cast<RBNode*>(node);
        if (isNil(rbNode)) {
            return;
        }
        collectKeys(rbNode->l, keys);
        keys.append(rbNode->key);
        collectKeys(rbNode->r, keys);
        return;
    }
    collectKeys(node->getL(), keys);
    keys.append(node->getKey());
    collectKeys(node->getR(), keys);
}

int verifyAvlHeights(AVLNode* node) {
    if (!node) {
        return 0;
    }
    int leftHeight = verifyAvlHeights(node->l);
    int rightHeight = verifyAvlHeights(node->r);
    int expectedHeight = std::max(leftHeight, rightHeight) + 1;
    QCOMPARE(node->h, expectedHeight);
    QVERIFY(std::abs(leftHeight - rightHeight) <= 1);
    return expectedHeight;
}

void verifyRbProperties(RBNode* node, RBNode* nil, std::optional<int> min, std::optional<int> max,
                        int currentBlack, int expectedBlack) {
    if (!node || node == nil) {
        QCOMPARE(currentBlack + 1, expectedBlack);
        return;
    }

    if (min.has_value()) {
        QVERIFY(node->key > min.value());
    }
    if (max.has_value()) {
        QVERIFY(node->key < max.value());
    }

    if (node->b == 0) {
        QVERIFY(node->l == nil || node->l->b == 1);
        QVERIFY(node->r == nil || node->r->b == 1);
    }

    int nextBlack = currentBlack + (node->b ? 1 : 0);
    verifyRbProperties(node->l, nil, min, node->key, nextBlack, expectedBlack);
    verifyRbProperties(node->r, nil, node->key, max, nextBlack, expectedBlack);
}

int expectedBlackHeight(RBNode* root, RBNode* nil) {
    int blackHeight = 1;  // account for NIL leaf
    RBNode* current = root;
    while (current && current != nil) {
        if (current->b) {
            ++blackHeight;
        }
        current = current->l;
    }
    return blackHeight;
}
}  // namespace

class TreesTest : public QObject {
    Q_OBJECT

   private slots:
    void testAvlInsertionBalance();
    void testAvlDeletionBalance();
    void testRedBlackPropertiesAfterOperations();
    void testSplayRootAfterAccess();
    void testApplicationCopyAndConvert();
};

void TreesTest::testAvlInsertionBalance() {
    AVLTree tree;
    const QList<int> values{10, 20, 30, 40, 50, 25};
    for (int value : values) {
        tree.add(value);
    }

    QVector<int> keys;
    collectKeys(tree.getRoot(), keys);
    QVERIFY(std::is_sorted(keys.begin(), keys.end()));
    verifyAvlHeights(tree.getRoot());
}

void TreesTest::testAvlDeletionBalance() {
    AVLTree tree;
    const QList<int> values{1, 2, 3, 4, 5, 6, 7};
    for (int value : values) {
        tree.add(value);
    }

    tree.drop(4);
    tree.drop(1);

    QVector<int> keys;
    collectKeys(tree.getRoot(), keys);
    QVERIFY(std::is_sorted(keys.begin(), keys.end()));
    QVERIFY(!keys.contains(4));
    QVERIFY(!keys.contains(1));
    verifyAvlHeights(tree.getRoot());
}

void TreesTest::testRedBlackPropertiesAfterOperations() {
    RedBlackTree tree;
    const QList<int> values{7, 3, 18, 10, 22, 8, 11, 26};
    for (int value : values) {
        tree.add(value);
    }

    tree.drop(18);
    QVector<int> keys;
    collectKeys(tree.getRoot(), keys);
    QVERIFY(std::is_sorted(keys.begin(), keys.end()));
    QVERIFY(!keys.contains(18));

    RBNode* nil = findNil(tree.getRoot());
    QVERIFY(nil != nullptr);
    QVERIFY(tree.getRoot()->b == 1);
    int blackHeight = expectedBlackHeight(tree.getRoot(), nil);
    verifyRbProperties(tree.getRoot(), nil, std::nullopt, std::nullopt, 0, blackHeight);
}

void TreesTest::testSplayRootAfterAccess() {
    SplayTree tree;
    const QList<int> values{5, 9, 1, 7, 3};
    for (int value : values) {
        tree.add(value);
        QCOMPARE(tree.getRoot()->key, value);
    }

    tree.drop(7);
    QVector<int> keys;
    collectKeys(tree.getRoot(), keys);
    QVERIFY(std::is_sorted(keys.begin(), keys.end()));
    QVERIFY(!keys.contains(7));
}

void TreesTest::testApplicationCopyAndConvert() {
    MainWindow window(nullptr, false);
    Tree* initialTree = window.currentTree();
    const QList<int> values{15, 2, 9, 30, 25};
    for (int value : values) {
        initialTree->add(value);
    }

    RedBlackTree rbTree;
    window.copyTree(initialTree->getRoot(), &rbTree);

    QVector<int> originalKeys;
    collectKeys(initialTree->getRoot(), originalKeys);
    QVector<int> copiedKeys;
    collectKeys(rbTree.getRoot(), copiedKeys);
    QCOMPARE(copiedKeys, originalKeys);

    auto* splayTree = new SplayTree();
    window.toAnother(splayTree);
    QVector<int> convertedKeys;
    collectKeys(window.currentTree()->getRoot(), convertedKeys);
    QCOMPARE(convertedKeys, originalKeys);
    QCOMPARE(window.currentTree()->getRoot()->getType(), TTSPLAY);
}

int main(int argc, char** argv) {
    qputenv("QT_QPA_PLATFORM", QByteArray("offscreen"));
    QApplication app(argc, argv);
    TreesTest tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "test_trees.moc"
