#include "PatientBST.h"

// Owner: Ahmed Abo Amer El-sagher  (deletion and inorder traversal)
// Works on the same tree as PatientBST.cpp (Fatma tamer sobhy).

PatientBST::Node* PatientBST::findMin(Node* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

PatientBST::Node* PatientBST::erase(Node* node, int patientID, bool& removed) {
    if (node == nullptr) {
        return nullptr;
    }

    if (patientID < node->patient.id) {
        node->left = erase(node->left, patientID, removed);
    } else if (patientID > node->patient.id) {
        node->right = erase(node->right, patientID, removed);
    } else {
        removed = true;

        if (node->left == nullptr) {
            Node* child = node->right;
            delete node;
            return child;
        }
        if (node->right == nullptr) {
            Node* child = node->left;
            delete node;
            return child;
        }

        Node* successor = findMin(node->right);
        node->patient = successor->patient;
        bool removedSuccessor = false;
        node->right = erase(node->right, successor->patient.id, removedSuccessor);
    }
    return node;
}

bool PatientBST::deletePatient(int patientID) {
    bool removed = false;
    root_ = erase(root_, patientID, removed);
    return removed;
}

void PatientBST::inorderNodes(const Node* node, std::vector<Patient>& result) const {
    if (node == nullptr) {
        return;
    }
    inorderNodes(node->left, result);
    result.push_back(node->patient);
    inorderNodes(node->right, result);
}

std::vector<Patient> PatientBST::inorder() const {
    std::vector<Patient> result;
    inorderNodes(root_, result);
    return result;
}
