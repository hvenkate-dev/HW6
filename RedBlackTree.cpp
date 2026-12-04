#include "RedBlackTree.h"

#include <stdexcept>
#include <cassert>



RedBlackTree::RedBlackTree()
    : numItems(0), root(nullptr) {
    // nullptr is the representation of an empty tree, as specified in HW6.
}

RedBlackTree::RedBlackTree(int value)
    : numItems(1), root(new RBTNode(value)) {
    // A one-node red-black tree must have a black root. The node constructor
    // starts nodes red for ordinary insertion, so the root is recolored here.
    root->color = COLOR_BLACK;
}

RedBlackTree::RedBlackTree(const RedBlackTree& other)
    : numItems(other.numItems), root(CloneSubtree(other.root, nullptr)) {
    // CloneSubtree recreates every node and preserves its color and shape.
    // This is a deep copy: the two trees never share node pointers.
}

RedBlackTree::~RedBlackTree() {
 
    DeleteSubtree(root);
    root = nullptr;
    numItems = 0;
}

// Performance observation (SpeedTest):
// In a test with 3.7 million nodes, five Insert() operations
// took 1.8, 0.9, 0.8, 0.8, and 0.9 microseconds.
// The average insertion time was approximately 1.04 microseconds.
// This demonstrates that insertion is very fast, with O(log n)
// time complexity in a red-black tree.

void RedBlackTree::Insert(int value) {
    // Reject duplicates before allocating a node. The assignment explicitly
    // requires invalid_argument for duplicate values.
    if (Contains(value)) {
        throw std::invalid_argument("Cannot insert a duplicate value");
    }

    RBTNode* inserted = new RBTNode(value);

    // An empty tree has no parent/child links to repair. Its first node is the
    // root and must be black, which immediately satisfies all RB properties.
    if (root == nullptr) {
        root = inserted;
        root->color = COLOR_BLACK;
        ++numItems;
        return;
    }

    // First do ordinary BST insertion. Red-black balancing is a separate
    // phase because rotations/recoloring are only needed after placement.
    RBTNode* parent = nullptr;
    RBTNode* current = root;

    while (current != nullptr) {
        parent = current;
        if (value < current->value) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    inserted->parent = parent;
    if (value < parent->value) {
        parent->left = inserted;
    } else {
        parent->right = inserted;
    }

    ++numItems;
    InsertFixup(inserted);
}

// Performance observation (SpeedTest):
// In a test with 3.7 million nodes, five Remove() operations
// took 4.8, 2.4, 2.1, 2.6, and 1.8 microseconds.
// The average removal time was approximately 2.74 microseconds.
// This demonstrates that removal is very fast, with O(log n)
// time complexity in a red-black tree.




// Removes a value while preserving both BST ordering and red-black properties.
// The two-child case uses the in-order successor, as required by HW6 Part 2.
// Deletion fix-up follows the standard red-black deletion cases described in
// the assignment resources:
// https://www.cs.toronto.edu/~wgeorge/csc265/2013/09/26/tutorial-3-red-black-tree-deletion.html
// https://www.usna.edu/Users/cs/crabbe/SI321/current/red-black/red-black.html
void RedBlackTree::Remove(int data) {
    RBTNode* target = FindNode(data);
    if (target == nullptr) {
        return; // Removing a value that is not present leaves the tree unchanged.
    }

    RBTNode* movedNode = target;
    int originalColor = movedNode->color;
    RBTNode* replacement = nullptr;

    // A temporary black NIL node lets the fix-up algorithm distinguish a
    // missing child on the left from a missing child on the right. It is
    // detached before Remove returns and is never counted as a tree element.
    RBTNode nilNode(0);
    nilNode.color = COLOR_BLACK;
    bool usingNil = false;

    if (target->left == nullptr) {
        replacement = target->right;
        if (replacement == nullptr) {
            replacement = &nilNode;
            nilNode.parent = target->parent;
            usingNil = true;
        }
        Transplant(target, replacement);
    } else if (target->right == nullptr) {
        replacement = target->left;
        Transplant(target, replacement);
    } else {
        // The successor is the smallest node in the target's right subtree.
        movedNode = MinimumNode(target->right);
        originalColor = movedNode->color;
        replacement = movedNode->right;

        if (movedNode->parent == target) {
            // The successor is the target's immediate right child.
            if (replacement == nullptr) {
                replacement = &nilNode;
                nilNode.parent = movedNode;
                usingNil = true;
            }
            replacement->parent = movedNode;
        } else {
            if (replacement == nullptr) {
                replacement = &nilNode;
                nilNode.parent = movedNode->parent;
                usingNil = true;
            }
            Transplant(movedNode, replacement);
            movedNode->right = target->right;
            movedNode->right->parent = movedNode;
        }

        Transplant(target, movedNode);
        movedNode->left = target->left;
        movedNode->left->parent = movedNode;
        movedNode->color = target->color;
    }

    delete target;
    --numItems;

    if (originalColor == COLOR_BLACK) {
        DeleteFixup(replacement);
    }

    // Remove the temporary NIL node from whichever parent link remains after
    // fix-up rotations. If it became the root, the real tree is now empty.
    if (usingNil) {
        if (root == &nilNode) {
            root = nullptr;
        } else if (nilNode.parent != nullptr) {
            if (nilNode.parent->left == &nilNode) {
                nilNode.parent->left = nullptr;
            } else if (nilNode.parent->right == &nilNode) {
                nilNode.parent->right = nullptr;
            }
        }
    }

    if (root != nullptr) {
        root->parent = nullptr;
        root->color = COLOR_BLACK;
    }
}

RBTNode* RedBlackTree::MinimumNode(RBTNode* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

void RedBlackTree::Transplant(RBTNode* oldNode, RBTNode* newNode) {
    if (oldNode->parent == nullptr) {
        root = newNode;
    } else if (oldNode == oldNode->parent->left) {
        oldNode->parent->left = newNode;
    } else {
        oldNode->parent->right = newNode;
    }
    if (newNode != nullptr) {
        newNode->parent = oldNode->parent;
    }
}

void RedBlackTree::DeleteFixup(RBTNode* node) {
    // A black node's removal can create one extra black on this path (double
    // black). Each case moves that imbalance upward or removes it by rotation.
    while (node != root && NodeColor(node) == COLOR_BLACK) {
        RBTNode* parent = node->parent;
        if (node == parent->left) {
            RBTNode* sibling = parent->right;

            // Case 1: red sibling. Rotate to obtain a black sibling instead.
            if (NodeColor(sibling) == COLOR_RED) {
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateLeft(parent);
                sibling = parent->right;
            }

            // A null sibling is also black; propagate the extra black upward.
            if (sibling == nullptr) {
                node = parent;
                continue;
            }

            // Case 2: black sibling with two black children.
            if (NodeColor(sibling->left) == COLOR_BLACK &&
                NodeColor(sibling->right) == COLOR_BLACK) {
                sibling->color = COLOR_RED;
                node = parent;
            } else {
                // Case 3: near child red, far child black. Rotate sibling
                // first so the far-child-red case can be applied next.
                if (NodeColor(sibling->right) == COLOR_BLACK) {
                    if (sibling->left != nullptr) sibling->left->color = COLOR_BLACK;
                    sibling->color = COLOR_RED;
                    RotateRight(sibling);
                    sibling = parent->right;
                }

                // Case 4: far child red. One rotation resolves the imbalance.
                sibling->color = parent->color;
                parent->color = COLOR_BLACK;
                if (sibling->right != nullptr) sibling->right->color = COLOR_BLACK;
                RotateLeft(parent);
                node = root;
            }
        } else {
            // Mirror image: node is the right child, sibling is on the left.
            RBTNode* sibling = parent->left;

            if (NodeColor(sibling) == COLOR_RED) {
                sibling->color = COLOR_BLACK;
                parent->color = COLOR_RED;
                RotateRight(parent);
                sibling = parent->left;
            }

            if (sibling == nullptr) {
                node = parent;
                continue;
            }

            if (NodeColor(sibling->right) == COLOR_BLACK &&
                NodeColor(sibling->left) == COLOR_BLACK) {
                sibling->color = COLOR_RED;
                node = parent;
            } else {
                if (NodeColor(sibling->left) == COLOR_BLACK) {
                    if (sibling->right != nullptr) sibling->right->color = COLOR_BLACK;
                    sibling->color = COLOR_RED;
                    RotateLeft(sibling);
                    sibling = parent->left;
                }

                sibling->color = parent->color;
                parent->color = COLOR_BLACK;
                if (sibling->left != nullptr) sibling->left->color = COLOR_BLACK;
                RotateRight(parent);
                node = root;
            }
        }
    }

    if (node != nullptr) {
        node->color = COLOR_BLACK;
    }
}

void RedBlackTree::InsertFixup(RBTNode* node) {
    // A red node may not have a red parent. The loop repairs that one possible
    // violation. A black parent means insertion has not broken the RB rules.
    while (node != root && NodeColor(node->parent) == COLOR_RED) {
        RBTNode* parent = node->parent;
        RBTNode* grandparent = parent->parent;

        if (parent == grandparent->left) {
            // Parent is the left child: the uncle is the grandparent's right.
            RBTNode* uncle = grandparent->right;

            if (NodeColor(uncle) == COLOR_RED) {
                // Case 1: red uncle. Recolor parent and uncle black, and
                // grandparent red. The possible red-red violation moves up.
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                node = grandparent;
            } else {
                // With a black uncle, the shape determines which rotations
                // are needed. First convert the inner (left-right) shape into
                // the outer (left-left) shape.
                if (node == parent->right) {
                    node = parent;
                    RotateLeft(node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }

                // Case 3: outer shape. Recolor and rotate around grandparent.
                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                RotateRight(grandparent);
            }
        } else {
            // Mirror image of the cases above: parent is the right child and
            // the uncle is the grandparent's left child.
            RBTNode* uncle = grandparent->left;

            if (NodeColor(uncle) == COLOR_RED) {
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                node = grandparent;
            } else {
                // Convert the inner (right-left) shape to an outer shape.
                if (node == parent->left) {
                    node = parent;
                    RotateRight(node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }

                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;
                RotateLeft(grandparent);
            }
        }
    }

    // The root is always black. This also handles a recoloring operation that
    // propagated a violation all the way to the root.
    root->color = COLOR_BLACK;
}

void RedBlackTree::RotateLeft(RBTNode* node) {
    // A left rotation promotes the right child. It changes only local links;
    // the inorder ordering remains identical.
    RBTNode* promoted = node->right;
    assert(promoted != nullptr);

    node->right = promoted->left;
    if (promoted->left != nullptr) {
        promoted->left->parent = node;
    }

    promoted->parent = node->parent;
    if (node->parent == nullptr) {
        root = promoted;
    } else if (node == node->parent->left) {
        node->parent->left = promoted;
    } else {
        node->parent->right = promoted;
    }

    promoted->left = node;
    node->parent = promoted;
}

void RedBlackTree::RotateRight(RBTNode* node) {
    // Right rotation is the mirror image of RotateLeft.
    RBTNode* promoted = node->left;
    assert(promoted != nullptr);

    node->left = promoted->right;
    if (promoted->right != nullptr) {
        promoted->right->parent = node;
    }

    promoted->parent = node->parent;
    if (node->parent == nullptr) {
        root = promoted;
    } else if (node == node->parent->right) {
        node->parent->right = promoted;
    } else {
        node->parent->left = promoted;
    }

    promoted->right = node;
    node->parent = promoted;
}

RBTNode* RedBlackTree::FindNode(int value) const {
    // Ordinary BST search takes advantage of the left-smaller/right-larger
    // ordering; it never needs to inspect both subtrees.
    RBTNode* current = root;
    while (current != nullptr) {
        if (value == current->value) {
            return current;
        }
        current = (value < current->value) ? current->left : current->right;
    }
    return nullptr;
}

bool RedBlackTree::Contains(int value) const {
    return FindNode(value) != nullptr;
}

int RedBlackTree::GetMin() const {
    if (root == nullptr) {
        throw std::out_of_range("GetMin called on an empty tree");
    }

    RBTNode* current = root;
    while (current->left != nullptr) {
        current = current->left;
    }
    return current->value;
}

int RedBlackTree::GetMax() const {
    if (root == nullptr) {
        throw std::out_of_range("GetMax called on an empty tree");
    }

    RBTNode* current = root;
    while (current->right != nullptr) {
        current = current->right;
    }
    return current->value;
}

unsigned long long int RedBlackTree::Size() const {
    return numItems;
}

// Joins two traversal fragments that each use one leading and one trailing
// space. Removing the second fragment's first space prevents accidental
// double-spaces between adjacent node tokens.
static std::string JoinTraversalParts(const std::string& first,
                                      const std::string& second) {
    if (first.empty()) return second;
    if (second.empty()) return first;

    return first + second.substr(1);
}

std::string RedBlackTree::ToInfixString(RBTNode* node) const {
    if (node == nullptr) {
        return "";
    }

    // Inorder means left subtree, current node, then right subtree.
    const char* color = (node->color == COLOR_RED) ? "R" : "B";
    const std::string current = " " + std::string(color) +
                                std::to_string(node->value) + " ";
    return JoinTraversalParts(
        JoinTraversalParts(ToInfixString(node->left), current),
        ToInfixString(node->right));
}

std::string RedBlackTree::ToPrefixString(RBTNode* node) const {
    if (node == nullptr) {
        return "";
    }

    // Preorder means current node first, followed by left and right subtrees.
    const char* color = (node->color == COLOR_RED) ? "R" : "B";
    const std::string current = " " + std::string(color) +
                                std::to_string(node->value) + " ";
    return JoinTraversalParts(
        JoinTraversalParts(current, ToPrefixString(node->left)),
        ToPrefixString(node->right));
}

std::string RedBlackTree::ToPostfixString(RBTNode* node) const {
    if (node == nullptr) {
        return "";
    }

    // Postorder means both subtrees first, then the current node.
    const char* color = (node->color == COLOR_RED) ? "R" : "B";
    const std::string current = " " + std::string(color) +
                                std::to_string(node->value) + " ";
    return JoinTraversalParts(
        JoinTraversalParts(ToPostfixString(node->left),
                           ToPostfixString(node->right)),
        current);
}

RBTNode* RedBlackTree::CloneSubtree(const RBTNode* node, RBTNode* parent) {
    if (node == nullptr) {
        return nullptr;
    }

    RBTNode* copy = new RBTNode(node->value);
    copy->color = node->color;
    copy->parent = parent;

    try {
        copy->left = CloneSubtree(node->left, copy);
        copy->right = CloneSubtree(node->right, copy);
    } catch (...) {
        // If allocating a deeper descendant throws, clean up everything
        // already created under this partial copy before propagating failure.
        DeleteSubtree(copy);
        throw;
    }
    return copy;
}

void RedBlackTree::DeleteSubtree(RBTNode* node) {
    if (node == nullptr) {
        return;
    }
    DeleteSubtree(node->left);
    DeleteSubtree(node->right);
    delete node;
}

int RedBlackTree::NodeColor(const RBTNode* node) const {
    // In red-black trees, every missing child is treated as a black leaf.
    // Returning black for nullptr makes the balancing cases concise and safe.
    return (node == nullptr) ? COLOR_BLACK : node->color;
}

void RedBlackTree::PrivateTests() const {
    // Keep these assertions independent of the public test driver. They check
    // the null-is-black convention and basic traversal consistency.
    assert(NodeColor(nullptr) == COLOR_BLACK);
    assert(ToInfixString(root) == ToInfixString());
}