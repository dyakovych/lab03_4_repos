#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Node {
    string value;
    Node* left, * right;
    Node(string v, Node* l = nullptr, Node* r = nullptr) : value(v), left(l), right(r) {}
};

string expr;
size_t pos = 0;

Node* expression();

Node* factor() {
    if (expr[pos] == '(') {
        pos++;
        Node* node = expression();
        pos++;                                   // пропускаємо ')'
        return node;
    }
    return new Node(string(1, expr[pos++]));
}

Node* term() {
    Node* node = factor();
    while (pos < expr.size() && (expr[pos] == '*' || expr[pos] == '/')) {
        string op(1, expr[pos++]);
        node = new Node(op, node, factor());
    }
    return node;
}

Node* expression() {
    Node* node = term();
    while (pos < expr.size() && (expr[pos] == '+' || expr[pos] == '-')) {
        string op(1, expr[pos++]);
        node = new Node(op, node, term());
    }
    return node;
}

void preorder(Node* t, string& out) {
    if (!t) return;
    out += t->value + " ";
    preorder(t->left, out);
    preorder(t->right, out);
}

void inorder(Node* t, string& out) {
    if (!t) return;
    inorder(t->left, out);
    out += t->value + " ";
    inorder(t->right, out);
}

void postorder(Node* t, string& out) {
    if (!t) return;
    postorder(t->left, out);
    postorder(t->right, out);
    out += t->value + " ";
}

string withBrackets(Node* t) {
    if (!t->left) return t->value;
    return "(" + withBrackets(t->left) + t->value + withBrackets(t->right) + ")";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // українські літери (UTF-8)
#endif
    expr = "n+n/4-n*n*n";
    Node* tree = expression();
    string pre, in, post;
    preorder(tree, pre);
    inorder(tree, in);
    postorder(tree, post);
    cout << "Вираз:                 " << expr << endl;
    cout << "Інфікс (без дужок):    " << in << endl;
    cout << "Інфікс (з дужками):    " << withBrackets(tree) << endl;
    cout << "Префікс (польський):   " << pre << endl;
    cout << "Постфікс (зворотний):  " << post << endl;
    return 0;
}