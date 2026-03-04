#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Структура вузла
struct Node {
    int data;
    Node* left, * right;
};

// --- Базові операції ---

Node* createNode(int value) {
    return new Node{ value, nullptr, nullptr };
}

// Рекурсивне додавання в BST (завдання 4)
void insertBST(Node*& root, int value) {
    if (root == nullptr) {
        root = createNode(value);
    }
    else if (value < root->data) {
        insertBST(root->left, value);
    }
    else {
        insertBST(root->right, value);
    }
}

// Вивід дерева (завдання 2) - імітація ієрархії
void printTree(Node* root, int level, Node* highlight = nullptr) {
    if (root == nullptr) return;
    printTree(root->right, level + 1, highlight);
    for (int i = 0; i < level; i++) cout << "    ";
    if (root == highlight) cout << ">" << root->data << "<" << endl;
    else cout << root->data << endl;
    printTree(root->left, level + 1, highlight);
}

// --- Видалення (завдання 6, 7, 8, 9) ---

// Видалення цілої гілки
void deleteBranch(Node*& root) {
    if (root == nullptr) return;
    deleteBranch(root->left);
    deleteBranch(root->right);
    delete root;
    root = nullptr;
}

// Допоміжна функція для пошуку мінімального вузла (потрібна для видалення вузла з 2 дітьми)
Node* findMin(Node* root) {
    while (root && root->left != nullptr)
        root = root->left;
    return root;
}

// Універсальна функція видалення, що охоплює завдання 6, 7 та 8
void removeNode(Node*& root, int key) {
    if (root == nullptr) return; // Вузол не знайдено

    // 1. Пошук вузла
    if (key < root->data) {
        removeNode(root->left, key);
    }
    else if (key > root->data) {
        removeNode(root->right, key);
    }
    else {
        // ВУЗОЛ ЗНАЙДЕНО

        // Завдання 6: Вузол не має дочірніх вузлів (листок)
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            root = nullptr; // Важливо: зануляємо вказівник у батька
        }

        // Завдання 7: Вузол має ОДИН дочірній вузол
        else if (root->left == nullptr) { // Є тільки правий
            Node* temp = root;
            root = root->right; // Батько тепер вказує на "онука"
            delete temp;
        }
        else if (root->right == nullptr) { // Є тільки лівий
            Node* temp = root;
            root = root->left;
            delete temp;
        }

        // Завдання 8: Вузол має ДВА дочірніх вузли
        else {
            Node* temp = findMin(root->right); // Шукаємо заміну
            root->data = temp->data; // Копіюємо значення
            removeNode(root->right, temp->data); // Видаляємо дублікат
        }
    }
}

// --- Збалансування (завдання 5) ---

void storeInorder(Node* root, vector<Node*>& nodes) {
    if (root == nullptr) return;
    storeInorder(root->left, nodes);
    nodes.push_back(root);
    storeInorder(root->right, nodes);
}

Node* buildBalancedTree(vector<Node*>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    Node* root = nodes[mid];
    root->left = buildBalancedTree(nodes, start, mid - 1);
    root->right = buildBalancedTree(nodes, mid + 1, end);
    return root;
}

void balanceTree(Node*& root) {
    vector<Node*> nodes;
    storeInorder(root, nodes);
    int n = nodes.size();
    root = buildBalancedTree(nodes, 0, n - 1);
}

// --- Варіант 18: Пошук ОСТАННЬОГО мінімуму при інфіксному обході ---

void findLastMinInorder(Node* root, int& minVal, Node*& lastMinNode, bool& first) {
    if (root == nullptr) return;

    findLastMinInorder(root->left, minVal, lastMinNode, first);

    // Інфіксна обробка
    if (first || root->data <= minVal) {
        minVal = root->data;
        lastMinNode = root;
        first = false;
    }

    findLastMinInorder(root->right, minVal, lastMinNode, first);
}

// --- Меню ---

void showMenu() {
    cout << "\n1. Create BST\n2. Print Tree\n3. Add Element\n4. Balance Tree\n";
    cout << "5. Delete Node\n6. Delete Branch\n7. Task 18 (Last Min)\n0. Exit\nChoice: ";
}

int main() {
    Node* root = nullptr;
    int choice, val, n;

    do {
        showMenu();
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "Count: "; cin >> n;
            for (int i = 0; i < n; i++) { cin >> val; insertBST(root, val); }
            break;
        case 2:
            printTree(root, 0);
            break;
        case 3:
            cout << "Value: "; cin >> val;
            insertBST(root, val);
            break;
        case 4:
            balanceTree(root);
            break;
        case 5:
            cout << "Key to remove: "; cin >> val;
            removeNode(root, val);
            break;
        case 6:
            deleteBranch(root);
            break;
        case 7: {
            int minVal = 0;
            Node* resNode = nullptr;
            bool first = true;
            findLastMinInorder(root, minVal, resNode, first);
            if (resNode) {
                cout << "Last minimum is " << resNode->data << endl;
                printTree(root, 0, resNode);
            }
            break;
        }
        }
    } while (choice != 0);

    deleteBranch(root);
    return 0;
}