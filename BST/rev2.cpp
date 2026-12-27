#include<iostream>
#include<vector>
using namespace std;

class Node{
    public:
    int val;
    Node* left;
    Node* right;
    
    Node(int val){
        this->val = val;
        left = NULL;
        right = NULL;
    }

};

void inorder(Node* root){
    //left --> root --> right
    if(root == NULL){
        return;
    }
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

void preorder(Node* root){
    // root --> left --> right
    if(root == NULL){
        return;
    }
    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

Node* insert(Node* root,int idx){
    if(root == NULL){
        root = new Node(idx);
        return root;
    }
    if(root->val > idx){
        root->left = insert(root->left,idx);
    } else {
        root->right = insert(root->right,idx);
    }
    return root;
}

Node* buildTree(vector<int>&node){
    Node* root = NULL;
    for(int i = 0;i<node.size();i++){
        root = insert(root,node[i]);
    }
    return root;
}

int main(){
    vector<int>nodes = {1,2,3};
    Node* root = buildTree(nodes);
    preorder(root);
    cout << endl;
    inorder(root);
    return 0;
}