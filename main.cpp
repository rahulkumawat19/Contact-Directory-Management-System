// Contact Directory Management System using Binary Search Tree (BST)
#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <limits>
#include <cctype>
using namespace std;

struct Contact {
    string name, phone, email;
    Contact *left, *right;
    Contact(string n, string p, string e)
        : name(n), phone(p), email(e), left(nullptr), right(nullptr) {}
};

// Lowercase copy, so that searching ignores capital letters
string lowerCase(string s) {
    for (char &c : s) c = tolower((unsigned char)c);
    return s;
}

class ContactDirectory {
    Contact *root = nullptr;

    Contact* insert(Contact *node, const string &n, const string &p,
                    const string &e, bool &added) {
        if (!node) { added = true; return new Contact(n, p, e); }
        string key = lowerCase(n), cur = lowerCase(node->name);
        if (key < cur)      node->left = insert(node->left, n, p, e, added);
        else if (key > cur) node->right = insert(node->right, n, p, e, added);
        return node;
    }

    Contact* findMin(Contact *node) {
        while (node->left) node = node->left;
        return node;
    }

    Contact* remove(Contact *node, const string &key, bool &removed) {
        if (!node) return nullptr;
        string cur = lowerCase(node->name);
        if (key < cur)      node->left = remove(node->left, key, removed);
        else if (key > cur) node->right = remove(node->right, key, removed);
        else {
            removed = true;
            if (!node->left || !node->right) {          // 0 or 1 child
                Contact *child = node->left ? node->left : node->right;
                delete node;
                return child;
            }
            Contact *next = findMin(node->right);       // 2 children
            node->name = next->name;
            node->phone = next->phone;
            node->email = next->email;
            bool temp = false;
            node->right = remove(node->right, lowerCase(next->name), temp);
        }
        return node;
    }

    void show(Contact *c) {
        cout << c->name << " | " << c->phone << " | " << c->email << '\n';
    }
    void inorder(Contact *n) {
        if (!n) return;
        inorder(n->left); show(n); inorder(n->right);
    }
    void preorder(Contact *n) {
        if (!n) return;
        show(n); preorder(n->left); preorder(n->right);
    }
    void postorder(Contact *n) {
        if (!n) return;
        postorder(n->left); postorder(n->right); show(n);
    }
    void save(Contact *n, ofstream &out) {              // preorder keeps tree shape
        if (!n) return;
        out << n->name << '\n' << n->phone << '\n' << n->email << '\n';
        save(n->left, out); save(n->right, out);
    }
    void destroy(Contact *n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }

public:
    ~ContactDirectory() { destroy(root); }

    bool add(const string &n, const string &p, const string &e) {
        bool added = false;
        root = insert(root, n, p, e, added);
        return added;
    }

    Contact* search(const string &name) {
        string key = lowerCase(name);
        Contact *node = root;
        while (node) {
            string cur = lowerCase(node->name);
            if (key == cur) return node;
            node = key < cur ? node->left : node->right;
        }
        return nullptr;
    }

    bool erase(const string &name) {
        bool removed = false;
        root = remove(root, lowerCase(name), removed);
        return removed;
    }

    void print(Contact *c) { show(c); }

    void traverse(int type) {
        if (!root) { cout << "Directory is empty.\n"; return; }
        if (type == 1) inorder(root);
        else if (type == 2) preorder(root);
        else if (type == 3) postorder(root);
        else {                                          // level order
            queue<Contact*> q;
