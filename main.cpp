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
            q.push(root);
            while (!q.empty()) {
                Contact *n = q.front(); q.pop();
                show(n);
                if (n->left) q.push(n->left);
                if (n->right) q.push(n->right);
            }
        }
    }

    void saveToFile(const string &file) {
        ofstream out(file);
        if (!out) { cout << "Could not save file.\n"; return; }
        save(root, out);
    }

    void loadFromFile(const string &file) {
        ifstream in(file);
        string n, p, e;
        while (getline(in, n) && getline(in, p) && getline(in, e)) add(n, p, e);
    }
};

// Read one line of text; returns false if input has ended
bool ask(const string &label, string &value) {
    cout << label;
    return static_cast<bool>(getline(cin, value));
}

int readNumber(const string &label) {
    string s;
    if (!ask(label, s)) return 0;
    if (s.size() == 1 && isdigit((unsigned char)s[0])) return s[0] - '0';
    return -1;
}

bool validPhone(const string &p) {
    if (p.size() < 7 || p.size() > 15) return false;
    for (char c : p)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

int main() {
    const string FILE_NAME = "contacts.txt";
    ContactDirectory dir;
    dir.loadFromFile(FILE_NAME);

    while (true) {
        cout << "\n===== CONTACT DIRECTORY =====\n"
             << "1. Add Contact\n2. Search Contact\n3. Update Contact\n"
             << "4. Delete Contact\n5. Display Contacts\n0. Exit\n";
        int choice = readNumber("Enter choice: ");
        string name, phone, email;

        if (choice == 0) break;
        else if (choice == 1) {
            if (!ask("Name: ", name) || !ask("Phone: ", phone) || !ask("Email: ", email)) break;
            if (name.empty()) cout << "Name cannot be empty.\n";
            else if (!validPhone(phone)) cout << "Phone must be 7 to 15 digits.\n";
            else if (dir.add(name, phone, email)) {
                dir.saveToFile(FILE_NAME);
                cout << "Contact added.\n";
            } else cout << "This name already exists.\n";
        }
        else if (choice >= 2 && choice <= 4) {
            if (!ask("Name: ", name)) break;
            Contact *c = dir.search(name);
            if (!c) cout << "Contact not found.\n";
            else if (choice == 2) dir.print(c);
            else if (choice == 3) {
                if (!ask("New phone: ", phone) || !ask("New email: ", email)) break;
                if (!validPhone(phone)) cout << "Phone must be 7 to 15 digits.\n";
                else {
                    c->phone = phone; c->email = email;
                    dir.saveToFile(FILE_NAME);
                    cout << "Contact updated.\n";
                }
            } else {
                dir.erase(name);
                dir.saveToFile(FILE_NAME);
                cout << "Contact deleted.\n";
            }
        }
        else if (choice == 5) {
            int t = readNumber("1.Inorder (A-Z) 2.Preorder 3.Postorder 4.Level order: ");
            if (t >= 1 && t <= 4) dir.traverse(t);
            else cout << "Invalid choice.\n";
        }
        else cout << "Invalid choice.\n";
    }
    cout << "Goodbye!\n";
    return 0;
}
