#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

// Duplicate values are ignored.
Node* insert(Node* root, int value) {
    if (!root) return new Node(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

Node* findMin(Node* root) {
    if (!root || !root->left) return root;
    return findMin(root->left);
}

Node* removeNode(Node* root, int value) {
    if (!root) return nullptr;
    if (value < root->data) {
        root->left = removeNode(root->left, value);
    } else if (value > root->data) {
        root->right = removeNode(root->right, value);
    } else {
        // No left child (also handles a leaf).
        if (!root->left) {
            Node* child = root->right;
            delete root;
            return child;
        }
        // Only a left child.
        if (!root->right) {
            Node* child = root->left;
            delete root;
            return child;
        }
        // Two children: replace with the in-order successor.
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = removeNode(root->right, successor->data);
    }
    return root;
}

int main() {
    Node* root = nullptr;
    int n, value;
    cout << "Enter number of nodes: ";
    if (!(cin >> n) || n < 0) return 1;
    cout << "Enter values: ";
    for (int i = 0; i < n; ++i) {
        if (!(cin >> value)) { destroy(root); return 1; }
        root = insert(root, value);
    }
    cout << "In-order: ";
    inorder(root);
    cout << '\n';
    cout << "Enter value to delete: ";
    if (!(cin >> value)) { destroy(root); return 1; }
    root = removeNode(root, value);
    cout << "After deletion: ";
    inorder(root);
    cout << '\n';
    destroy(root);
    return 0;
}
