#ifndef PATIENT_BST_H
#define PATIENT_BST_H

// E. Patient Search - Binary Search Tree
// binaryTreeType has what every binary tree needs (traversals, height, counts, copy).
// bSearchTreeType inherits all of it and adds the BST rules: left < root < right.
//   Fatma tamer sobhy        : binaryTreeType (height, counts, copy, destroy), search, insert
//   Ahmed Abo Amer El-sagher : inorder / preorder / postorder traversals, deleteNode (4 cases)

#include "Models.h"

template <class elemType>
struct binaryTreeNode {
    elemType info;
    binaryTreeNode<elemType>* llink;
    binaryTreeNode<elemType>* rlink;
};

template <class elemType>
class binaryTreeType {
public:
    binaryTreeType() : root(nullptr) {}
    binaryTreeType(const binaryTreeType& other) : root(nullptr) { copyTree(root, other.root); }
    const binaryTreeType& operator=(const binaryTreeType& other) {
        if (this != &other) {
            destroyTree(root);
            copyTree(root, other.root);
        }
        return *this;
    }
    virtual ~binaryTreeType() { destroyTree(root); }

    // ---------- Fatma tamer sobhy ----------
    bool isEmpty() const { return root == nullptr; }
    int treeHeight() const { return height(root); }
    int treeNodeCount() const { return nodeCount(root); }
    int treeLeavesCount() const { return leavesCount(root); }
    void destroyTree() { destroyTree(root); }

    // Each derived tree decides how these work (pure virtual -> abstract class).
    virtual elemType* search(const elemType& searchItem) const = 0;
    virtual bool insert(const elemType& insertItem) = 0;
    virtual bool deleteNode(const elemType& deleteItem) = 0;

    // ---------- Ahmed Abo Amer El-sagher ----------
    void inorderTraversal(std::ostream& out, const char* sep = " ") const { inorder(root, out, sep); }
    void preorderTraversal(std::ostream& out, const char* sep = " ") const { preorder(root, out, sep); }
    void postorderTraversal(std::ostream& out, const char* sep = " ") const { postorder(root, out, sep); }

protected:
    binaryTreeNode<elemType>* root;     // protected so the BST can use it directly

private:
    // ---------- Fatma tamer sobhy ----------
    // Height = number of nodes on the longest path from the root to a leaf (Lec 10).
    int height(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        int left = height(p->llink), right = height(p->rlink);
        return 1 + (left > right ? left : right);
    }
    int nodeCount(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        return 1 + nodeCount(p->llink) + nodeCount(p->rlink);
    }
    int leavesCount(binaryTreeNode<elemType>* p) const {
        if (p == nullptr) return 0;
        if (p->llink == nullptr && p->rlink == nullptr) return 1;
        return leavesCount(p->llink) + leavesCount(p->rlink);
    }
    void destroyTree(binaryTreeNode<elemType>*& p) {      // postorder: children first
        if (p == nullptr) return;
        destroyTree(p->llink);
        destroyTree(p->rlink);
        delete p;
        p = nullptr;
    }
    void copyTree(binaryTreeNode<elemType>*& copied, binaryTreeNode<elemType>* other) {
        if (other == nullptr) {
            copied = nullptr;
            return;
        }
        copied = new binaryTreeNode<elemType>;
        copied->info = other->info;
        copyTree(copied->llink, other->llink);
        copyTree(copied->rlink, other->rlink);
    }

    // ---------- Ahmed Abo Amer El-sagher ----------
    void inorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        inorder(p->llink, out, sep);        // left, node, right
        out << p->info << sep;
        inorder(p->rlink, out, sep);
    }
    void preorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        out << p->info << sep;              // node, left, right
        preorder(p->llink, out, sep);
        preorder(p->rlink, out, sep);
    }
    void postorder(binaryTreeNode<elemType>* p, std::ostream& out, const char* sep) const {
        if (p == nullptr) return;
        postorder(p->llink, out, sep);      // left, right, node
        postorder(p->rlink, out, sep);
        out << p->info << sep;
    }
};

template <class elemType>
class bSearchTreeType : public binaryTreeType<elemType> {
public:
    using binaryTreeType<elemType>::root;

    // ---------- Fatma tamer sobhy ----------
    // Each comparison discards one subtree: O(log n) on a balanced tree, O(n) worst case.
    elemType* search(const elemType& searchItem) const override {
        binaryTreeNode<elemType>* current = root;
        while (current != nullptr) {
            if (current->info == searchItem) return &current->info;
            current = searchItem < current->info ? current->llink : current->rlink;
        }
        return nullptr;
    }

    bool insert(const elemType& insertItem) override {
        binaryTreeNode<elemType>* current = root;
        binaryTreeNode<elemType>* trailCurrent = nullptr;
        while (current != nullptr) {
            if (current->info == insertItem) return false;    // IDs are unique
            trailCurrent = current;
            current = insertItem < current->info ? current->llink : current->rlink;
        }
        binaryTreeNode<elemType>* newNode = new binaryTreeNode<elemType>;
        newNode->info = insertItem;
        newNode->llink = newNode->rlink = nullptr;

        if (trailCurrent == nullptr) root = newNode;
        else if (insertItem < trailCurrent->info) trailCurrent->llink = newNode;
        else trailCurrent->rlink = newNode;
        return true;
    }

    // ---------- Ahmed Abo Amer El-sagher ----------
    bool deleteNode(const elemType& deleteItem) override {
        binaryTreeNode<elemType>* current = root;
        binaryTreeNode<elemType>* trailCurrent = nullptr;
        while (current != nullptr && current->info != deleteItem) {
            trailCurrent = current;
            current = deleteItem < current->info ? current->llink : current->rlink;
        }
        if (current == nullptr) return false;   // not in the tree

        if (current == root) deleteFromTree(root);
        else if (deleteItem < trailCurrent->info) deleteFromTree(trailCurrent->llink);
        else deleteFromTree(trailCurrent->rlink);
        return true;
    }

private:
    // p is the parent's link to the node, so changing p fixes the parent too.
    void deleteFromTree(binaryTreeNode<elemType>*& p) {
        binaryTreeNode<elemType>* temp = p;
        if (p->llink == nullptr && p->rlink == nullptr) {   // case 1: leaf
            p = nullptr;
        } else if (p->llink == nullptr) {                   // case 2: only right subtree
            p = p->rlink;
        } else if (p->rlink == nullptr) {                   // case 3: only left subtree
            p = p->llink;
        } else {                                            // case 4: two subtrees
            // Replace with the largest item of the left subtree (inorder predecessor).
            binaryTreeNode<elemType>* current = p->llink;
            binaryTreeNode<elemType>* trailCurrent = nullptr;
            while (current->rlink != nullptr) {
                trailCurrent = current;
                current = current->rlink;
            }
            p->info = current->info;
            if (trailCurrent == nullptr) p->llink = current->llink;
            else trailCurrent->rlink = current->llink;
            temp = current;
        }
        delete temp;
    }
};

#endif
