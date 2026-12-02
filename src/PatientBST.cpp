#include "PatientBST.h"

// Owner: Fatma tamer sobhy  (node creation, destructor, insert, search)
// Deletion and traversal (findMin, erase, deletePatient, inorder) are in
// BSTOperations.cpp — owner: Ahmed Abo Amer El-sagher.

// Allocate one node, copy the patient into it, and initialize both child pointers.
PatientBST::Node* PatientBST::createNode(const Patient& patient) {
    return new Node{patient, nullptr, nullptr};
}

// Release every node using postorder traversal: left subtree, right subtree, then node.
PatientBST::~PatientBST() {
    auto destroy = [](auto&& self, Node* node) -> void {
        if (node == nullptr) {
            return;
        }
        self(self, node->left);
        self(self, node->right);
        delete node;
    };

    destroy(destroy, root_);
    root_ = nullptr;
}

// Insert by patient ID. IDs must be unique; a duplicate ID is rejected.
bool PatientBST::insert(const Patient& patient) {
    Node* parent = nullptr;
    Node* current = root_;

    while (current != nullptr) {
        parent = current;

        if (patient.id == current->patient.id) {
            return false;
        }
        if (patient.id < current->patient.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    Node* newNode = createNode(patient);

    if (parent == nullptr) {
        root_ = newNode;
    } else if (patient.id < parent->patient.id) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    return true;
}

// Search iteratively. Return a copy of the patient, or std::nullopt if not found.
std::optional<Patient> PatientBST::search(int patientID) const {
    const Node* current = root_;

    while (current != nullptr) {
        if (patientID == current->patient.id) {
            return current->patient;
        }
        if (patientID < current->patient.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return std::nullopt;
}
