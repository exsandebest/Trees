#include <QtTest>
#include <algorithm>

#include "../AVLTree.h"
#include "../RedBlackTree.h"
#include "../SplayTree.h"

namespace {
void inorderTraversal(const AVLNode* node, QVector<int>& values) {
    if (node == nullptr)
        return;
    inorderTraversal(node->l, values);
    values.append(node->key);
    inorderTraversal(node->r, values);
}

int nodeHeight(const AVLNode* node) { return node == nullptr ? 0 : node->h; }

bool isAvlBalanced(const AVLNode* node) {
    if (node == nullptr)
        return true;
    int lh = nodeHeight(node->l);
    int rh = nodeHeight(node->r);
    if (std::abs(lh - rh) > 1)
        return false;
    return isAvlBalanced(node->l) && isAvlBalanced(node->r);
}

bool isSentinel(const RBNode* node) { return node != nullptr && node->getL() == node && node->getR() == node; }

void inorderTraversal(const RBNode* node, QVector<int>& values) {
    if (node == nullptr || isSentinel(node))
        return;
    inorderTraversal(node->l, values);
    values.append(node->key);
    inorderTraversal(node->r, values);
}

int blackHeight(const RBNode* node, bool parentIsRed, bool& valid) {
    if (node == nullptr) {
        valid = false;
        return 0;
    }
    if (isSentinel(node))
        return 1;
    if (parentIsRed && node->b == 0)
        valid = false;
    int leftHeight = blackHeight(node->l, node->b == 0, valid);
    int rightHeight = blackHeight(node->r, node->b == 0, valid);
    if (leftHeight != rightHeight)
        valid = false;
    return leftHeight + (node->b ? 1 : 0);
}

void inorderTraversal(const SNode* node, QVector<int>& values) {
    if (node == nullptr)
        return;
    inorderTraversal(node->l, values);
    values.append(node->key);
    inorderTraversal(node->r, values);
}

QVector<int> uniqueSorted(const QVector<int>& values) {
    QVector<int> unique = values;
    std::sort(unique.begin(), unique.end());
    auto end = std::unique(unique.begin(), unique.end());
    unique.erase(end, unique.end());
    return unique;
}

bool isEmpty(const RedBlackTree& tree) {
    auto root = tree.getRoot();
    return root && root->getL() == root && root->getR() == root;
}

bool isEmpty(const AVLTree& tree) { return tree.getRoot() == nullptr; }

bool isEmpty(const SplayTree& tree) { return tree.getRoot() == nullptr; }
}  // namespace

class AVLTreeTests : public QObject {
    Q_OBJECT

   private slots:
    void insertsProduceSortedTraversal() {
        AVLTree tree;
        const QVector<int> values = {10, 5, 15, 2, 8, 12, 20};
        for (int value : values) {
            tree.add(value);
        }
        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        QCOMPARE(traversal, uniqueSorted(values));
    }

    void dropRebalancesTree() {
        AVLTree tree;
        const QVector<int> values = {30, 20, 40, 10, 25, 35, 50};
        for (int value : values) {
            tree.add(value);
        }
        tree.drop(20);
        tree.drop(35);
        QVERIFY(tree.getRoot() != nullptr);
        QVERIFY(isAvlBalanced(tree.getRoot()));

        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        QVector<int> expected = {10, 25, 30, 40, 50};
        QCOMPARE(traversal, expected);
    }

    void clearResetsRoot() {
        AVLTree tree;
        tree.add(5);
        tree.add(3);
        tree.clear();
        QVERIFY(isEmpty(tree));
    }
};

class RedBlackTreeTests : public QObject {
    Q_OBJECT

   private slots:
    void preservesRedBlackPropertiesOnInsert() {
        RedBlackTree tree;
        const QVector<int> values = {7, 3, 18, 10, 22, 8, 11, 26};
        for (int value : values) {
            tree.add(value);
        }

        auto root = tree.getRoot();
        QVERIFY(root != nullptr);
        QVERIFY(root->b);

        bool valid = true;
        const int blackHeightValue = blackHeight(root, true, valid);
        QVERIFY(valid);
        QVERIFY(blackHeightValue > 0);

        QVector<int> traversal;
        inorderTraversal(root, traversal);
        QCOMPARE(traversal, uniqueSorted(values));
    }

    void handlesDropAndMaintainsStructure() {
        RedBlackTree tree;
        const QVector<int> values = {15, 6, 18, 3, 7, 17, 20, 2, 4};
        for (int value : values) {
            tree.add(value);
        }

        tree.drop(6);
        tree.drop(17);

        bool valid = true;
        blackHeight(tree.getRoot(), true, valid);
        QVERIFY(valid);

        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        QVector<int> expected = {2, 3, 4, 7, 15, 18, 20};
        QCOMPARE(traversal, expected);
    }

    void clearSetsSentinelRoot() {
        RedBlackTree tree;
        tree.add(42);
        tree.clear();
        QVERIFY(isEmpty(tree));
    }
};

class SplayTreeTests : public QObject {
    Q_OBJECT

   private slots:
    void splayMovesRecentInsertToRoot() {
        SplayTree tree;
        const QVector<int> values = {5, 1, 9, 3};
        for (int value : values) {
            tree.add(value);
        }
        QVERIFY(tree.getRoot() != nullptr);
        QCOMPARE(tree.getRoot()->key, 3);

        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        QCOMPARE(traversal, uniqueSorted(values));
    }

    void dropRemovesValue() {
        SplayTree tree;
        const QVector<int> values = {10, 4, 15, 2, 8, 12};
        for (int value : values) {
            tree.add(value);
        }

        tree.drop(4);
        tree.drop(99);

        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        QVector<int> expected = {2, 8, 10, 12, 15};
        QCOMPARE(traversal, expected);
    }

    void clearRemovesAllNodes() {
        SplayTree tree;
        tree.add(1);
        tree.add(2);
        tree.clear();
        QVERIFY(isEmpty(tree));
    }
};

class ApplicationFlowTests : public QObject {
    Q_OBJECT

   private:
    template <typename TreeType>
    QVector<int> buildAndTrim(TreeType& tree) {
        const QVector<int> values = {25, 10, 40, 10, -5, 17, 32};
        for (int value : values) {
            tree.add(value);
        }
        tree.drop(25);
        tree.drop(-999);  // non-existent
        QVector<int> traversal;
        inorderTraversal(tree.getRoot(), traversal);
        return traversal;
    }

    QVector<int> expectedSorted() {
        const QVector<int> values = {25, 10, 40, 10, -5, 17, 32};
        QVector<int> filtered = values;
        filtered.removeAll(25);
        return uniqueSorted(filtered);
    }

   private slots:
    void consistentOrderAcrossTrees() {
        AVLTree avl;
        RedBlackTree rb;
        SplayTree splay;

        QVector<int> avlOrder = buildAndTrim(avl);
        QVector<int> rbOrder = buildAndTrim(rb);
        QVector<int> splayOrder = buildAndTrim(splay);

        const QVector<int> expected = expectedSorted();
        QCOMPARE(avlOrder, expected);
        QCOMPARE(rbOrder, expected);
        QCOMPARE(splayOrder, expected);
        QCOMPARE(avlOrder, rbOrder);
        QCOMPARE(avlOrder, splayOrder);
    }

    void clearIsSafeAcrossImplementations() {
        AVLTree avl;
        RedBlackTree rb;
        SplayTree splay;

        avl.add(1);
        rb.add(1);
        splay.add(1);

        avl.clear();
        rb.clear();
        splay.clear();

        QVERIFY(isEmpty(avl));
        QVERIFY(isEmpty(rb));
        QVERIFY(isEmpty(splay));
    }
};

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);

    int status = 0;
    {
        AVLTreeTests tc;
        status |= QTest::qExec(&tc, argc, argv);
    }
    {
        RedBlackTreeTests tc;
        status |= QTest::qExec(&tc, argc, argv);
    }
    {
        SplayTreeTests tc;
        status |= QTest::qExec(&tc, argc, argv);
    }
    {
        ApplicationFlowTests tc;
        status |= QTest::qExec(&tc, argc, argv);
    }

    return status;
}

#include "test_trees.moc"
