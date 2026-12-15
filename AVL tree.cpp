#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int key;
    int height;
    Node *left;
    Node *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(Node *n) { return n ? n->height : 0; }

int balanceFactor(Node *n) { return n ? height(n->left) - height(n->right) : 0; }

void updateHeight(Node *n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

Node *rotateRight(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);   
    updateHeight(x);
    return x;          
}


Node *rotateLeft(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node *insert(Node *root, int key) {
    
    if (!root) return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else {
        cout << "  " << key << " already exists, not inserted.\n";
        return root;
    }


    updateHeight(root);

    
    int bf = balanceFactor(root);

    if (bf > 1) {  // left heavy
        cout << "  Imbalance at " << root->key << " (BF = " << bf << "): ";
        if (key < root->left->key) {
            cout << "LL case -> right rotation\n";
        } else {
            cout << "LR case -> left rotation, then right rotation\n";
            root->left = rotateLeft(root->left);
        }
        return rotateRight(root);
    }

    if (bf < -1) { // right heavy
        cout << "  Imbalance at " << root->key << " (BF = " << bf << "): ";
        if (key > root->right->key) {
            cout << "RR case -> left rotation\n";
        } else {
            cout << "RL case -> right rotation, then left rotation\n";
            root->right = rotateRight(root->right);
        }
        return rotateLeft(root);
    }

    return root;   
}

void printTree(Node *root, int depth = 0) {
    if (!root) return;
    printTree(root->right, depth + 1);
    cout << string(depth * 6, ' ') << root->key
         << " (" << balanceFactor(root) << ")\n";
    printTree(root->left, depth + 1);
}

void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node *root = nullptr;
    int key;

    cout << "Enter integers to insert (any letter to stop):\n";
    while (cin >> key) {
        cout << "\nInserting " << key << "\n";
        root = insert(root, key);
        printTree(root);
    }

    freeTree(root);
    return 0;
} 
