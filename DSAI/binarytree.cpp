//A computer system needs to organize folders in a hierarchical structure. Develop a C++ Program using a Binary Tree to create a
//main folder and its subfolders. Display the folder structure using Preorder traversal and search for a particular folder
//We can use a simple tree with a fixed maximum of 2 subfolders per folder. This avoids using vector and makes the structure
//easier to understand.

#include <iostream>
using namespace std;

struct Folder {
    string name;
    Folder* left;
    Folder* right;
};

Folder* createFolder(string name) {
    Folder* newFolder = new Folder;
    newFolder->name = name;
    newFolder->left = NULL;
    newFolder->right = NULL;
    return newFolder;
}

void preorder(Folder* root) {
    if (root == NULL) 
        return;
    cout << root->name << " ";
    preorder(root->left);
    preorder(root->right);
}

void searchFolder(Folder* root, string key) {
    if (root == NULL)
        return;

     if (root->name == key) {
            cout << "Folder Found";
     }
     else {
        searchFolder(root->left, key);
        searchFolder(root->right, key);
    }
}

int main() {
    Folder* root = createFolder("Root");
    root->left = createFolder("Documents");
    root->right = createFolder("Pictures");
    root->left->left = createFolder("Assignments");
    root->left->right = createFolder("Notes");

    cout << "Folder Structure: ";
    preorder(root);
    cout << "Searching for Notes: " << endl;
    searchFolder(root, "Notes");

    return 0;
}