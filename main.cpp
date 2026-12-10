#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <random>
#include <algorithm>
#include <stdexcept>
using namespace std;
enum Order { Preorder, Inorder, Postorder };

class BST {
    struct Node {
        int key;
        Node *left = nullptr;
        Node *right = nullptr;
    };
    Node *root = nullptr;
    static Node *add(Node *p, int x) {
        // создаём новый лист
        if (!p)
            return new Node{x};
        if (x < p->key)
            p->left = add(p->left, x);
        else if (x > p->key)
            p->right = add(p->right, x);
        return p;
    }
    static Node *del(Node *p, int x) {
        if (!p)
            return p;
        if (x < p->key)
            p->left = del(p->left, x);
        else if (x > p->key)
            p->right = del(p->right, x);
        else {
            if (!p->left || !p->right) {
                // заменяем узел потомком
                auto q = p->left ? p->left : p->right;
                delete p;
                return q;
            }
            // минимум правого поддерева
            auto q = p->right;
            while (q->left)
                q = q->left;
            p->key = q->key;
            p->right = del(p->right, q->key);
        }
        return p;
    }
    static void clear(Node *p) {
        if (p) {
            clear(p->left);
            clear(p->right);
            delete p;
        }
    }
    // обходы в глубину
    static void walk(Node *p, Order order) {
        if (!p)
            return;
        if (order == Preorder)
            cout << p->key << ' ';
        walk(p->left, order);
        if (order == Inorder)
            cout << p->key << ' ';
        walk(p->right, order);
        if (order == Postorder)
            cout << p->key << ' ';
    }
    static int height(Node *p) {
        return p ? 1 + max(height(p->left), height(p->right)) : 0;
    }
    static void sum(const Node* p, long long& total, int& count) {
        if (!p)
            return;
        total += p->key;
        ++count;
        sum(p->left, total, count);
        sum(p->right, total, count);
    }

    // дерево выводится боком
    static void show(const Node* p, int depth) {
        if (!p)
            return;
        show(p->right, depth + 1);
        cout << string(depth * 2, ' ') << p->key << '\n';
        show(p->left, depth + 1);
    }

  public:
    BST() = default;
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;
    ~BST() {
        clear(root);
    }
    void insert(int x) {
        root = add(root, x);
    }
    void remove(int x) {
        root = del(root, x);
    }
    bool search(int x) const {
        auto p = root;
        while (p && p->key != x)
            p = x < p->key ? p->left : p->right;
        return p;
    }
    void traversal(Order order) const {
        walk(root, order);
        cout << '\n';
    }
    // обход по уровням
    void levelOrder() const {
        queue<Node *> q;
        if (root)
            q.push(root);
        while (!q.empty()) {
            auto p = q.front();
            q.pop();
            cout << p->key << ' ';
            if (p->left)
                q.push(p->left);
            if (p->right)
                q.push(p->right);
        }
        cout << '\n';
    }
    double average() const {
        long long total = 0;
        int count = 0;
        sum(root, total, count);
        if (count == 0)
            throw out_of_range("Empty");
        return static_cast<double>(total) / count;
    }
    void show() const {
        show(root, 0);
    }
    int height() const {
        return height(root);
    }
    int minValue() const {
        if (!root)
            throw out_of_range("Empty");
        auto p = root;
        while (p->left)
            p = p->left;
        return p->key;
    }
    int maxValue() const {
        if (!root)
            throw out_of_range("Empty");
        auto p = root;
        while (p->right)
            p = p->right;
        return p->key;
    }
};
int main() {
    BST example;
    for (int x : {8, 4, 12, 2, 6, 10, 14})
        example.insert(x);
    cout << "Tree:\n";
    example.show();
    cout << "Preorder: ";
    example.traversal(Preorder);
    cout << "Inorder: ";
    example.traversal(Inorder);
    cout << "Postorder: ";
    example.traversal(Postorder);
    cout << "Level order: ";
    example.levelOrder();
    cout << "Mean: " << example.average() << '\n';

    // двадцать случайных значений
    BST tree;
    mt19937 random(7);
    for (int i = 0; i < 20; ++i)
        tree.insert(static_cast<int>(random() % 100));
    cout << "Random tree: ";
    tree.traversal(Inorder);
    cout << "Min: " << tree.minValue() << " Max: " << tree.maxValue()
         << " Height: " << tree.height() << '\n';
    cout << "Remove key:\n";
    int key;
    if (!(cin >> key))
        return 1;
    cout << key << " found: " << tree.search(key) << '\n';
    tree.remove(key);
    cout << "After: ";
    tree.traversal(Inorder);
}
