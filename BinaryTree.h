#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <iostream>
#include <queue>
#include <string>

using namespace std;

template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

// Custom dynamic array class to replace vector
template <typename T>
class DynamicArray {
private:
    T* arr;
    int capacity;
    int size;

    void resize() {
        capacity *= 2;
        T* newArr = new T[capacity];
        for (int i = 0; i < size; i++) {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
    }

public:
    DynamicArray() : capacity(4), size(0) {
        arr = new T[capacity];
    }

    ~DynamicArray() {
        delete[] arr;
    }

    // Copy constructor
    DynamicArray(const DynamicArray& other) : capacity(other.capacity), size(other.size) {
        arr = new T[capacity];
        for (int i = 0; i < size; i++) {
            arr[i] = other.arr[i];
        }
    }

    // Assignment operator
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] arr;
            capacity = other.capacity;
            size = other.size;
            arr = new T[capacity];
            for (int i = 0; i < size; i++) {
                arr[i] = other.arr[i];
            }
        }
        return *this;
    }

    void push_back(const T& value) {
        if (size >= capacity) {
            resize();
        }
        arr[size++] = value;
    }

    T& operator[](int index) {
        return arr[index];
    }

    const T& operator[](int index) const {
        return arr[index];
    }

    int getSize() const { return size; }
    bool empty() const { return size == 0; }

    void clear() {
        size = 0;
    }

    // Iterator-like access
    T* begin() { return arr; }
    T* end() { return arr + size; }
    const T* begin() const { return arr; }
    const T* end() const { return arr + size; }
};

template <typename T>
class BinarySearchTree {
private:
    TreeNode<T>* root;

    // Helper functions
    TreeNode<T>* insertHelper(TreeNode<T>* node, T value);
    TreeNode<T>* deleteHelper(TreeNode<T>* node, T value);
    TreeNode<T>* findMin(TreeNode<T>* node);
    bool searchHelper(TreeNode<T>* node, T value);
    void inorderHelper(TreeNode<T>* node, DynamicArray<T>& result);
    void preorderHelper(TreeNode<T>* node, DynamicArray<T>& result);
    void postorderHelper(TreeNode<T>* node, DynamicArray<T>& result);
    void destroyTree(TreeNode<T>* node);
    int heightHelper(TreeNode<T>* node);
    int countNodesHelper(TreeNode<T>* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

    void insert(T value);
    bool remove(T value);
    bool search(T value);

    DynamicArray<T> inorderTraversal();
    DynamicArray<T> preorderTraversal();
    DynamicArray<T> postorderTraversal();
    DynamicArray<T> levelorderTraversal();

    int height();
    int countNodes();
    bool isEmpty();
    void clear();

    void printTree();
    TreeNode<T>* getRoot() { return root; }
};

// Implementation
template <typename T>
BinarySearchTree<T>::BinarySearchTree() : root(nullptr) {}

template <typename T>
BinarySearchTree<T>::~BinarySearchTree() {
    destroyTree(root);
}

template <typename T>
void BinarySearchTree<T>::destroyTree(TreeNode<T>* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

template <typename T>
void BinarySearchTree<T>::insert(T value) {
    root = insertHelper(root, value);
}

template <typename T>
TreeNode<T>* BinarySearchTree<T>::insertHelper(TreeNode<T>* node, T value) {
    if (node == nullptr) {
        return new TreeNode<T>(value);
    }

    if (value < node->data) {
        node->left = insertHelper(node->left, value);
    } else if (value > node->data) {
        node->right = insertHelper(node->right, value);
    }

    return node;
}

template <typename T>
bool BinarySearchTree<T>::search(T value) {
    return searchHelper(root, value);
}

template <typename T>
bool BinarySearchTree<T>::searchHelper(TreeNode<T>* node, T value) {
    if (node == nullptr) {
        return false;
    }

    if (value == node->data) {
        return true;
    } else if (value < node->data) {
        return searchHelper(node->left, value);
    } else {
        return searchHelper(node->right, value);
    }
}

template <typename T>
bool BinarySearchTree<T>::remove(T value) {
    if (!search(value)) {
        return false;
    }
    root = deleteHelper(root, value);
    return true;
}

template <typename T>
TreeNode<T>* BinarySearchTree<T>::deleteHelper(TreeNode<T>* node, T value) {
    if (node == nullptr) {
        return node;
    }

    if (value < node->data) {
        node->left = deleteHelper(node->left, value);
    } else if (value > node->data) {
        node->right = deleteHelper(node->right, value);
    } else {
        if (node->left == nullptr) {
            TreeNode<T>* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            TreeNode<T>* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode<T>* temp = findMin(node->right);
        node->data = temp->data;
        node->right = deleteHelper(node->right, temp->data);
    }
    return node;
}

template <typename T>
TreeNode<T>* BinarySearchTree<T>::findMin(TreeNode<T>* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

template <typename T>
DynamicArray<T> BinarySearchTree<T>::inorderTraversal() {
    DynamicArray<T> result;
    inorderHelper(root, result);
    return result;
}

template <typename T>
void BinarySearchTree<T>::inorderHelper(TreeNode<T>* node, DynamicArray<T>& result) {
    if (node != nullptr) {
        inorderHelper(node->left, result);
        result.push_back(node->data);
        inorderHelper(node->right, result);
    }
}

template <typename T>
DynamicArray<T> BinarySearchTree<T>::preorderTraversal() {
    DynamicArray<T> result;
    preorderHelper(root, result);
    return result;
}

template <typename T>
void BinarySearchTree<T>::preorderHelper(TreeNode<T>* node, DynamicArray<T>& result) {
    if (node != nullptr) {
        result.push_back(node->data);
        preorderHelper(node->left, result);
        preorderHelper(node->right, result);
    }
}

template <typename T>
DynamicArray<T> BinarySearchTree<T>::postorderTraversal() {
    DynamicArray<T> result;
    postorderHelper(root, result);
    return result;
}

template <typename T>
void BinarySearchTree<T>::postorderHelper(TreeNode<T>* node, DynamicArray<T>& result) {
    if (node != nullptr) {
        postorderHelper(node->left, result);
        postorderHelper(node->right, result);
        result.push_back(node->data);
    }
}

template <typename T>
DynamicArray<T> BinarySearchTree<T>::levelorderTraversal() {
    DynamicArray<T> result;
    if (root == nullptr) return result;

    std::queue<TreeNode<T>*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode<T>* current = q.front();
        q.pop();
        result.push_back(current->data);

        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }

    return result;
}

template <typename T>
int BinarySearchTree<T>::height() {
    return heightHelper(root);
}

template <typename T>
int BinarySearchTree<T>::heightHelper(TreeNode<T>* node) {
    if (node == nullptr) {
        return -1;
    }

    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);

    return 1 + std::max(leftHeight, rightHeight);
}

template <typename T>
int BinarySearchTree<T>::countNodes() {
    return countNodesHelper(root);
}

template <typename T>
int BinarySearchTree<T>::countNodesHelper(TreeNode<T>* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
}

template <typename T>
bool BinarySearchTree<T>::isEmpty() {
    return root == nullptr;
}

template <typename T>
void BinarySearchTree<T>::clear() {
    destroyTree(root);
    root = nullptr;
}

template <typename T>
void BinarySearchTree<T>::printTree() {
    if (root == nullptr) {
        cout << "Tree is empty!" << endl;
        return;
    }

    cout << "\n=== Tree Structure ===" << endl;
    cout << "Inorder:   ";
    auto inorder = inorderTraversal();
    for (int i = 0; i < inorder.getSize(); i++) {
        cout << inorder[i] << " ";
    }

    cout << "\nPreorder:  ";
    auto preorder = preorderTraversal();
    for (int i = 0; i < preorder.getSize(); i++) {
        cout << preorder[i] << " ";
    }

    cout << "\nPostorder: ";
    auto postorder = postorderTraversal();
    for (int i = 0; i < postorder.getSize(); i++) {
        cout << postorder[i] << " ";
    }

    cout << "\nLevel-order: ";
    auto levelorder = levelorderTraversal();
    for (int i = 0; i < levelorder.getSize(); i++) {
        cout << levelorder[i] << " ";
    }

    cout << "\n\nTree Height: " << height() << endl;
    cout << "Number of Nodes: " << countNodes() << endl;
    cout << "=====================\n" << endl;
}

#endif // BINARYTREE_H