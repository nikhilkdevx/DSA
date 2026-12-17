#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
#include<queue>
#include<map>
using namespace std; 

// Assign Quest n1
class Node{
    public:
    int val;
    Node* left;
    Node* right;
    Node(int val){
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }

};

void bottomViewTree(Node* root){
    if(root == NULL){
        return;
    }
    map<int,int>m;
    queue<pair<Node*,int>>q;
    int hD = 0;
    q.push(make_pair(root,hD));
    while(!q.empty()){
        pair<Node*,int>curr = q.front();
        q.pop();
        if(m.count(curr.second)){
            m[curr.second] = curr.first->val;
        } else {
            m[curr.second] = curr.first->val;
        }
        if(curr.first->left != NULL){
            q.push(make_pair(curr.first->left,curr.second-1));
        }
        if(curr.first->right != NULL){
            q.push(make_pair(curr.first->right,curr.second+1));
        }
    }
    for(auto i : m){
        cout << i.second << " ";
    }
    cout << endl;
}


int main(){
    Node* root = new Node(20);
    root->left = new Node(8);
    root->right = new Node(22);
    root->right->right = new Node(25);
    root->left->left = new Node(5);
    root->left->right = new Node(3);
    root->left->right->left = new Node(10);
    root->left->right->right = new Node(14);
    bottomViewTree(root);
    return 0;
}                                                               