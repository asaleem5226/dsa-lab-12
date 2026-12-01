#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

bool readInteger(const string& prompt, int& value) {
    while (true) {
        cout << prompt << flush;

        if (cin >> value) {
            return true;
        }

        if (cin.eof()) {
            return false;
        }

        cout << "Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class AVLTree {
private:
    struct Node {
        int key;
        int count;
        int height;
        Node* left;
        Node* right;

        explicit Node(int value)
            : key(value), count(1), height(1),
              left(nullptr), right(nullptr) {}
    };

    Node* root;
    int totalElements;

    static int nodeHeight(const Node* node) {
        return node == nullptr ? 0 : node->height;
    }

    static int balanceFactor(const Node* node) {
        if (node == nullptr) {
            return 0;
        }

        return nodeHeight(node->left) - nodeHeight(node->right);
    }

    static void updateHeight(Node* node) {
        if (node != nullptr) {
            node->height =
                1 + max(nodeHeight(node->left), nodeHeight(node->right));
        }
    }

    static Node* rotateRight(Node* oldRoot) {
        Node* newRoot = oldRoot->left;
        Node* middleSubtree = newRoot->right;

        newRoot->right = oldRoot;
        oldRoot->left = middleSubtree;

        updateHeight(oldRoot);
        updateHeight(newRoot);

        return newRoot;
    }

    static Node* rotateLeft(Node* oldRoot) {
        Node* newRoot = oldRoot->right;
        Node* middleSubtree = newRoot->left;

        newRoot->left = oldRoot;
        oldRoot->right = middleSubtree;

        updateHeight(oldRoot);
        updateHeight(newRoot);

        return newRoot;
    }

    static Node* rebalance(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }

        updateHeight(node);
        int balance = balanceFactor(node);

        // Left-heavy tree
        if (balance > 1) {
            if (balanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }

        // Right-heavy tree
        if (balance < -1) {
            if (balanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }

        return node;
    }

    static Node* insertNode(Node* node, int key) {
        if (node == nullptr) {
            return new Node(key);
        }

        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        } else {
            // Store duplicate values in the same node.
            node->count++;
        }

        return rebalance(node);
    }

    static Node* extractMin(Node* node, Node*& minimumNode) {
        if (node->left == nullptr) {
            minimumNode = node;
            return node->right;
        }

        node->left = extractMin(node->left, minimumNode);
        return rebalance(node);
    }

    static Node* eraseNode(Node* node, int key) {
        if (node == nullptr) {
            return nullptr;
        }

        if (key < node->key) {
            node->left = eraseNode(node->left, key);
        } else if (key > node->key) {
            node->right = eraseNode(node->right, key);
        } else {
            // Remove one copy when the key is duplicated.
            if (node->count > 1) {
                node->count--;
                return rebalance(node);
            }

            // The node has at most one child.
            if (node->left == nullptr || node->right == nullptr) {
                Node* child =
                    (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }

            // The node has two children: replace it with its successor.
            Node* successor = nullptr;
            node->right = extractMin(node->right, successor);

            node->key = successor->key;
            node->count = successor->count;

            delete successor;
        }

        return rebalance(node);
    }

    static bool containsNode(const Node* node, int key) {
        if (node == nullptr) {
            return false;
        }

        if (key == node->key) {
            return true;
        }

        if (key < node->key) {
            return containsNode(node->left, key);
        }

        return containsNode(node->right, key);
    }

    static void collectLargest(
        const Node* node, int k, vector<int>& result
    ) {
        if (node == nullptr ||
            result.size() >= static_cast<size_t>(k)) {
            return;
        }

        collectLargest(node->right, k, result);

        for (int i = 0;
             i < node->count &&
             result.size() < static_cast<size_t>(k);
             i++) {
            result.push_back(node->key);
        }

        collectLargest(node->left, k, result);
    }

    static void collectSmallest(
        const Node* node, int k, vector<int>& result
    ) {
        if (node == nullptr ||
            result.size() >= static_cast<size_t>(k)) {
            return;
        }

        collectSmallest(node->left, k, result);

        for (int i = 0;
             i < node->count &&
             result.size() < static_cast<size_t>(k);
             i++) {
            result.push_back(node->key);
        }

        collectSmallest(node->right, k, result);
    }

    static void printSideways(
        const Node* node, int depth, const string& label
    ) {
        if (node == nullptr) {
            return;
        }

        printSideways(node->right, depth + 1, "R");

        cout << string(static_cast<size_t>(depth * 4), ' ')
             << label << ": " << node->key
             << " [count=" << node->count
             << ", height=" << node->height
             << ", balance factor=" << balanceFactor(node) << "]\n";

        printSideways(node->left, depth + 1, "L");
    }

    static void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr), totalElements(0) {}

    ~AVLTree() {
        destroy(root);
    }

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(int key) {
        root = insertNode(root, key);
        totalElements++;
    }

    bool contains(int key) const {
        return containsNode(root, key);
    }

    bool eraseOne(int key) {
        if (!containsNode(root, key)) {
            return false;
        }

        root = eraseNode(root, key);
        totalElements--;
        return true;
    }

    int size() const {
        return totalElements;
    }

    vector<int> largestK(int k) const {
        vector<int> result;
        result.reserve(static_cast<size_t>(k));
        collectLargest(root, k, result);
        return result;
    }

    vector<int> smallestK(int k) const {
        vector<int> result;
        result.reserve(static_cast<size_t>(k));
        collectSmallest(root, k, result);
        return result;
    }

    void printTree() const {
        if (root == nullptr) {
            cout << "(empty tree)\n";
            return;
        }

        printSideways(root, 0, "ROOT");
    }
};

bool readK(const AVLTree& tree, int& k) {
    if (tree.size() == 0) {
        cout << "The tree is empty. Insert values first.\n";
        return false;
    }

    if (!readInteger(
            "Enter k (from 1 to " + to_string(tree.size()) + "): ", k)) {
        return false;
    }

    if (k < 1 || k > tree.size()) {
        cout << "k must be between 1 and "
             << tree.size() << ".\n";
        return false;
    }

    return true;
}

void printValues(const vector<int>& values) {
    for (int value : values) {
        cout << value << " ";
    }
    cout << "\n";
}

void insertMultiple(AVLTree& tree) {
    int amount;

    if (!readInteger("How many values do you want to insert? ", amount)) {
        return;
    }

    if (amount <= 0) {
        cout << "Enter a number greater than zero.\n";
        return;
    }

    for (int i = 0; i < amount; i++) {
        int value;

        if (!readInteger(
                "Enter value " + to_string(i + 1) + ": ", value)) {
            return;
        }

        tree.insert(value);

        cout << "\nTree after inserting " << value
             << " (automatically balanced):\n";
        tree.printTree();
    }
}

void queryTopK(const AVLTree& tree) {
    if (tree.size() == 0) {
        cout << "The tree is empty. Insert values first.\n";
        return;
    }

    cout << "\nChoose a query criterion:\n";
    cout << "1. Maximum: find the k largest values\n";
    cout << "2. Minimum: find the k smallest values\n";
    cout << "3. Sum: find k values with the maximum possible total sum\n";

    int criterion;
    if (!readInteger("Enter criterion (1, 2, or 3): ", criterion)) {
        return;
    }

    if (criterion < 1 || criterion > 3) {
        cout << "Please choose 1, 2, or 3.\n";
        return;
    }

    int k;
    if (!readK(tree, k)) {
        return;
    }

    // With a fixed k, the values with the maximum possible sum
    // are the k largest values.
    vector<int> selected;
    if (criterion == 2) {
        selected = tree.smallestK(k);
    } else {
        selected = tree.largestK(k);
    }

    if (criterion == 1) {
        cout << "The " << k << " largest values are: ";
    } else if (criterion == 2) {
        cout << "The " << k << " smallest values are: ";
    } else {
        cout << "The " << k
             << " values with the maximum sum are: ";
    }

    printValues(selected);

    long long sum = 0;
    for (int value : selected) {
        sum += value;
    }

    cout << "Sum of the selected values: " << sum << "\n";
    cout << "The tree has not been changed by this query.\n";
}

void deleteTopK(AVLTree& tree) {
    if (tree.size() == 0) {
        cout << "The tree is empty. Insert values first.\n";
        return;
    }

    cout << "\nChoose which values to delete:\n";
    cout << "1. Delete the k largest values\n";
    cout << "2. Delete the k smallest values\n";

    int criterion;
    if (!readInteger("Enter choice (1 or 2): ", criterion)) {
        return;
    }

    if (criterion != 1 && criterion != 2) {
        cout << "Please choose 1 or 2.\n";
        return;
    }

    int k;
    if (!readK(tree, k)) {
        return;
    }

    vector<int> selected =
        (criterion == 1) ? tree.largestK(k) : tree.smallestK(k);

    cout << "Values selected for deletion: ";
    printValues(selected);

    cout << "Do you want to delete these values? (y/n): " << flush;
    char confirmation;
    if (!(cin >> confirmation)) {
        return;
    }

    if (confirmation != 'y' && confirmation != 'Y') {
        cout << "Deletion cancelled. The tree is unchanged.\n";
        return;
    }

    for (int value : selected) {
        tree.eraseOne(value);

        cout << "\nTree after deleting one occurrence of "
             << value << " (automatically balanced):\n";
        tree.printTree();
    }
}

void updateOneValue(AVLTree& tree) {
    if (tree.size() == 0) {
        cout << "The tree is empty. Insert values first.\n";
        return;
    }

    int oldValue;
    int newValue;

    if (!readInteger("Enter the value to replace: ", oldValue) ||
        !readInteger("Enter its replacement value: ", newValue)) {
        return;
    }

    if (!tree.contains(oldValue)) {
        cout << oldValue << " was not found. The tree is unchanged.\n";
        return;
    }

    tree.eraseOne(oldValue);
    cout << "\nTree after removing one occurrence of "
         << oldValue << " for the update:\n";
    tree.printTree();

    tree.insert(newValue);
    cout << "\nTree after inserting replacement value "
         << newValue << ":\n";
    tree.printTree();
}

int main() {
    ios::sync_with_stdio(false);

    // Keep cin tied to cout so prompts appear before input is requested.
    cin.tie(&cout);

    AVLTree tree;

    while (true) {
        cout << "\n========== AVL TREE MENU ==========\n";
        cout << "1. Insert multiple values\n";
        cout << "2. Query top k values\n";
        cout << "3. Delete top k values\n";
        cout << "4. Update one occurrence of a value\n";
        cout << "5. Display the current tree\n";
        cout << "0. Exit\n";

        int choice;
        if (!readInteger("Choose an option: ", choice)) {
            cout << "\nInput ended. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                insertMultiple(tree);
                break;

            case 2:
                queryTopK(tree);
                break;

            case 3:
                deleteTopK(tree);
                break;

            case 4:
                updateOneValue(tree);
                break;

            case 5:
                cout << "\nCurrent AVL tree:\n";
                tree.printTree();
                break;

            case 0:
                cout << "Program closed.\n";
                return 0;

            default:
                cout << "Invalid option. Choose 0, 1, 2, 3, 4, or 5.\n";
        }
    }

    return 0;
}