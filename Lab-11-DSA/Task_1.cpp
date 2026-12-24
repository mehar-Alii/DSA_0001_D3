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

void preorder(Node* root) {
    if (!root) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main() {
    // Manually constructed binary tree, deliberately not a BST.
    Node* root = new Node(10);
    root->left = new Node(20);
    root->right = new Node(5);
    root->left->left = new Node(30);
    root->left->right = new Node(15);
    cout << "In-order: ";
    inorder(root);
    cout << '\n';
    cout << "Pre-order: ";
    preorder(root);
    cout << '\n';
    cout << "Post-order: ";
    postorder(root);
    cout << '\n';
    destroy(root);
    return 0;
}
