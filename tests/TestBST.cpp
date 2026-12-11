#include "SystemTests.h"
#include "PatientBST.h"
#include <iostream>
#include <sstream>

// Fatma tamer sobhy (insert / search / tree info) + Ahmed Abo Amer El-sagher (traversals / delete)

static std::string inorderOf(const bSearchTreeType<int>& tree) {
    std::ostringstream out;
    tree.inorderTraversal(out);
    return out.str();
}

void testBST() {
    section("E. Patient Search - Binary Search Tree");
    bSearchTreeType<patientType> patients;
    int ids[] = {50, 30, 70, 20, 40, 60, 80};
    const char* names[] = {"Ahmed", "Mona", "Omar", "Sara", "Youssef", "Nour", "Laila"};
    for (int i = 0; i < 7; i++)
        patients.insert(patientType(ids[i], "2990101123450" + std::to_string(i), names[i], "Ali", 20 + i));
    std::cout << "  inorder (sorted by ID):\n";
    patients.inorderTraversal(std::cout, "\n");

    // ---- Fatma tamer sobhy ----
    patientType* found = patients.search(patientType(40));
    check(found != nullptr && found->getFirstName() == "Youssef", "search(40) returns the stored patient (Youssef)");
    check(patients.search(patientType(45)) == nullptr, "search(45) -> not found");
    check(!patients.insert(patientType(30)), "duplicate ID rejected");
    check(patients.treeNodeCount() == 7 && patients.treeLeavesCount() == 4 && patients.treeHeight() == 3,
          "7 nodes, 4 leaves, height 3");

    // ---- Ahmed Abo Amer El-sagher ----
    bSearchTreeType<int> tree;
    int keys[] = {60, 50, 70, 30, 53, 80, 35, 57, 75, 32, 40, 77, 48, 45};
    for (int k : keys) tree.insert(k);
    std::ostringstream pre, post;
    tree.preorderTraversal(pre);
    tree.postorderTraversal(post);
    std::cout << "  inorder  : " << inorderOf(tree) << "\n  preorder : " << pre.str()
              << "\n  postorder: " << post.str() << '\n';
    check(pre.str().compare(0, 9, "60 50 30 ") == 0, "preorder visits the root first");
    check(post.str().compare(post.str().size() - 3, 3, "60 ") == 0, "postorder visits the root last");

    bSearchTreeType<int> before(tree);          // copy, to compare after deleting
    tree.deleteNode(45);                        // case 1: leaf
    tree.deleteNode(40);                        // case 2: no left subtree
    tree.deleteNode(80);                        // case 3: no right subtree
    tree.deleteNode(50);                        // case 4: two subtrees
    std::cout << "  after deleting 45, 40, 80, 50: " << inorderOf(tree) << '\n';
    check(inorderOf(tree) == "30 32 35 48 53 57 60 70 75 77 ", "all 4 delete cases keep the BST order");
    check(!tree.deleteNode(99), "deleting a missing key fails");
    check(before.treeNodeCount() == 14, "copied tree was not changed");

    tree.destroyTree();
    check(tree.isEmpty() && tree.treeHeight() == 0, "destroyTree empties the tree");
}
