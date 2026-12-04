#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

#include <string>

const int COLOR_RED = 0;
const int COLOR_BLACK = 1;

struct RBTNode {
    int value;
    int color;
    RBTNode* parent;
    RBTNode* left;
    RBTNode* right;

    explicit RBTNode(int data)
        : value(data), color(COLOR_RED), parent(nullptr), left(nullptr), right(nullptr) {}
};

class RedBlackTree {
public:
    RedBlackTree();
    explicit RedBlackTree(int value);
    RedBlackTree(const RedBlackTree& other);
    RedBlackTree& operator=(const RedBlackTree& other) = delete;
    ~RedBlackTree();

    void Insert(int value);
    void Remove(int data);
    bool Contains(int value) const;
    int GetMin() const;
    int GetMax() const;
    unsigned long long int Size() const;

    std::string ToInfixString() const { return ToInfixString(root); }
    std::string ToPrefixString() const { return ToPrefixString(root); }
    std::string ToPostfixString() const { return ToPostfixString(root); }

    void PrivateTests() const;

private:
    unsigned long long int numItems;
    RBTNode* root;

    void InsertFixup(RBTNode* node);
    void DeleteFixup(RBTNode* node);
    void RotateLeft(RBTNode* node);
    void RotateRight(RBTNode* node);
    RBTNode* FindNode(int value) const;
    RBTNode* MinimumNode(RBTNode* node) const;
    void Transplant(RBTNode* oldNode, RBTNode* newNode);
    std::string ToInfixString(RBTNode* node) const;
    std::string ToPrefixString(RBTNode* node) const;
    std::string ToPostfixString(RBTNode* node) const;
    RBTNode* CloneSubtree(const RBTNode* node, RBTNode* parent);
    void DeleteSubtree(RBTNode* node);
    int NodeColor(const RBTNode* node) const;
};

#endif
