#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Node {
public:
    string name;
    vector<Node*> children;

    Node(string n) {
        name = n;
    }
};

void printTree(Node* root, int level = 0) {
    if (root == NULL) return;

    for(int i = 0; i < level; i++) {
        cout << "  ";
    }
    cout << "|-- " << root->name << endl;

    for(Node* child : root->children) {
        printTree(child, level + 1);
    }
}

void preorder(Node* node) {
    if(node == NULL) return;

    cout << node->name << " ";
    for(Node* child : node->children) {
        preorder(child);
    }
}

void postorder(Node* node) {
    if(node == NULL) return;

    for(Node* child : node->children) {
        postorder(child);
    }
    cout << node->name << " ";
}

bool search(Node* node, string target) {
    if(node->name == target) return true;

    for(Node* child : node->children) {
        if(search(child, target)) return true;
    }
    return false;
}

int countFolder(Node* node) {
    if (node == NULL) return 0;

    int total = 1; // Menghitung node itu sendiri
    for(Node* child : node->children) {
        total += countFolder(child);
    }
    return total;
}

bool printPath(Node* node, string target, string currentPath) {
    if (node == NULL) return false;

    string newPath = currentPath + (currentPath.empty() ? "" : "/") + node->name;

    if (node->name == target) {
        cout << "Path ditemukan: " << newPath << endl;
        return true;
    }

    for (Node* child : node->children) {
        if (printPath(child, target, newPath)) {
            return true;
        }
    }
    return false;
}

void deleteTree(Node* node) {
    if (node == NULL) return;
    for (Node* child : node->children) {
        deleteTree(child);
    }
    delete node;
}

int main() {
    Node* root = new Node("Root");

    Node* documents = new Node("Documents");
    Node* pictures = new Node("Pictures");
    Node* music = new Node("Music");

    root->children.push_back(documents);
    root->children.push_back(pictures);
    root->children.push_back(music);

    Node* kuliah = new Node("Kuliah");
    Node* tugas = new Node("Tugas");

    documents->children.push_back(kuliah);
    documents->children.push_back(tugas);

    cout << "===============================================" << endl;
    cout << "SIMULASI SISTEM FOLDER KOMPUTER (GENERAL TREE) " << endl;
    cout << "===============================================" << endl;

    cout << "\n[1] STRUKTUR DIREKTORI HIERARKI:" << endl;
    printTree(root);

    cout << "\n[2] PREORDER TRAVERSAL:" << endl;
    preorder(root);
    cout << endl;

    cout << "\n[3] POSTORDER TRAVERSAL:" << endl;
    postorder(root);
    cout << endl;

    cout << "\n[4] TOTAL FOLDER PADA SISTEM:" << endl;
    cout << "Jumlah folder aktif: " << countFolder(root) << " folder." << endl;

    cout << "\n[5] OPERASI PENCARIAN & PATH FOLDER:" << endl;
    string targetFolder = "Tugas";
    cout << "Mencari folder \"" << targetFolder << "\"... " << endl;

    if (search(root, targetFolder)) {
        cout << "Status: Folder Ditemukan!" << endl;
        printPath(root, targetFolder, "");
    } else {
        cout << "Status: Folder Tidak Ditemukan." << endl;
    }

    cout << "===============================================" << endl;

    deleteTree(root);
    return 0;
}
