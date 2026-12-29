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

bool search(Node* root,int val){
    if(root == NULL){
        return false;
    }
    if(root->val == val){
        return true;
    }
    if(root->val > val){
        return search(root->left,val);
    } else {
        return search(root->right,val);
    }
}

// Deleting Node in Bst's
Node* getInorderSuccessor(Node* root){
    while (root->left != NULL){
        root = root->left;
    }
    return root;
    
}
Node* deleteNode(Node* root,int val){
    if(root == NULL){
        return NULL;
    }
    if(root->val == val){
        if(root->left == NULL && root->right == NULL){
            delete root;
            return NULL;
        } else if(root->left == NULL || root->right == NULL){
            Node* child = NULL;
            if(root->left != NULL){
                child = root->left;
            } else {
                child = root->right;
            }
            delete root;
            return child;
        } else {
            // converting that root into leaf Node
            Node* inorderSuccessor = getInorderSuccessor(root->right);
            root->val = inorderSuccessor->val;
            root->right = deleteNode(root->right,inorderSuccessor->val);
            return root;
        }
    } else if(root->val > val){
        root->left = deleteNode(root->left,val);
    } else {
        root->right = deleteNode(root->right,val);
    }
    return root;
}

// Print In Range
void inorderHelper(Node* root,vector<int>&temp){
    if(root == NULL){
        return;
    }
    inorderHelper(root->left,temp);
    temp.push_back(root->val);
    inorderHelper(root->right,temp);

}
void print(Node* root,int src,int dest){
    vector<int>temp;
    inorderHelper(root,temp);
    for(int i = 0;i<temp.size();i++){
        if(temp[i] >= src && temp[i] <= dest){
            cout << temp[i] << " ";
        }
    }
}  

// Root to Leaf Path
void printPath(vector<int>&temp){
    for(int i = 0;i<temp.size();i++){
        cout << temp[i] << " ";
    }
    cout << endl;
}
void rtlhelper(Node* root,vector<int>&temp){
    if(root == NULL){
        return;
    }
    temp.push_back(root->val);
    if(root->left == NULL && root->right == NULL){
        printPath(temp);
        temp.pop_back();
        return;
    }
    
    rtlhelper(root->left,temp);
    rtlhelper(root->right,temp);
    temp.pop_back();

}
void rootToLeaf(Node* root){
    if(root == NULL){
        return;
    }
    vector<int>temp;
    rtlhelper(root,temp);
}

// Size of Largest BST in BT
class BSTNode{
    public:
    int min;
    int max;
    bool isbstNode;
    int size;

    BSTNode(int min,int max,bool isbstNode, int size){
        this->max = max;
        this->min = min;
        this->isbstNode = isbstNode;
        this->size = size;
    }

};
void largestBST(Node* root){

}
int main(){
    Node* root = new Node(50);
    root->right = new Node(60);
    root->right->right = new Node(70);
    root->right->right->left = new Node(65);
    root->right->right->right = new Node(80);
    root->right->left = new Node(45);
    root->left = new Node(30);
    root->left->right = new Node(20);
    root->left->left = new Node(5);
    largestBST(root);
    return 0;
}