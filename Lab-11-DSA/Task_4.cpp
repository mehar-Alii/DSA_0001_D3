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

Node* findMax(Node* root) {
    if (!root || !root->right) return root;
    return findMax(root->right);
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
    if (root) {
        cout << "Minimum: " << findMin(root)->data << '\n';
        cout << "Maximum: " << findMax(root)->data << '\n';
    } else {
        cout << "Tree is empty.\n";
    }
    destroy(root);
    return 0;
}
