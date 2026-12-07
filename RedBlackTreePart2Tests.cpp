#include <cassert>
#include <iostream>

#include "RedBlackTree.h"

// Cases from Assignment 6 Part 2 and its rubric. Test-writing assistance: OpenAI Codex.

void TestMissingKeyAndRedLeaf() {
    RedBlackTree tree;
    tree.Remove(99);
    assert(tree.Size() == 0);

    tree.Insert(20);
    tree.Insert(10);
    tree.Insert(30);
    tree.Remove(99);
    assert(tree.Size() == 3);
    assert(tree.ToPrefixString() == " B20  R10  R30 ");

    tree.Remove(10);
    assert(!tree.Contains(10));
    assert(tree.Size() == 2);
    assert(tree.ToPrefixString() == " B20  R30 ");
}

void TestRemoveRoot() {
    RedBlackTree tree(20);
    tree.Insert(4);
    tree.Remove(20);
    assert(!tree.Contains(20));
    assert(tree.Size() == 1);
    assert(tree.ToPrefixString() == " B4 ");

    tree.Remove(4);
    assert(tree.Size() == 0);
    assert(tree.ToPrefixString().empty());

    tree.Insert(30);
    assert(tree.ToPrefixString() == " B30 ");
}

void TestRemoveWithTwoChildren() {
    RedBlackTree tree;
    const int values[] = {20, 10, 30, 5, 15, 25, 40, 22};
    for (int value : values) {
        tree.Insert(value);
    }

    tree.Remove(20);
    assert(tree.Size() == 7);
    assert(!tree.Contains(20));
    // The right subtree's minimum (22) replaces the old root.
    assert(tree.ToPrefixString() == " B22  B10  R5  R15  R30  B25  B40 ");
}

void TestDoubleBlack() {
    for (int direction : {1, -1}) {
        RedBlackTree tree;
        for (int value : {20, 10, 30, 5}) {
            tree.Insert(direction * value);
        }
        tree.Remove(direction * 5);
        assert(tree.ToPrefixString() == (direction == 1 ? " B20  B10  B30 " : " B-20  B-30  B-10 "));

        // Removing the black leaf makes its black sibling red.
        tree.Remove(direction * 10);
        assert(tree.Size() == 2);
        assert(tree.ToPrefixString() == (direction == 1 ? " B20  R30 " : " B-20  R-30 "));
    }
}

void TestDoubleBlackRotations() {
    RedBlackTree nearChild;
    for (int value : {20, 10, 30, 25}) {
        nearChild.Insert(value);
    }
    nearChild.Remove(10);
    assert(nearChild.ToPrefixString() == " B25  B20  B30 ");

    RedBlackTree farChild;
    for (int value : {20, 10, 30, 35}) {
        farChild.Insert(value);
    }
    farChild.Remove(10);
    assert(farChild.ToPrefixString() == " B30  B20  B35 ");

    RedBlackTree redSibling;
    for (int value : {20, 10, 30, 25, 40, 45}) {
        redSibling.Insert(value);
    }
    redSibling.Remove(10);
    assert(redSibling.ToPrefixString() == " B30  B20  R25  B40  R45 ");
}

int main() {
    TestMissingKeyAndRedLeaf();
    TestRemoveRoot();
    TestRemoveWithTwoChildren();
    TestDoubleBlack();
    TestDoubleBlackRotations();
    std::cout << "ALL PART 2 TESTS PASSED!\n";
}
