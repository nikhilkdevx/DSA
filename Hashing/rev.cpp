#include<iostream>
#include<vector>
#include<string>
using namespace std; 

class Node{
    public:
    int val;
    string key;
    Node* next;

    Node(string key,int val){
        this->key = key;
        this->val = val;
        next = NULL;
    }

    ~Node(){
        if(next != NULL){
            delete next;
        }
    }
};

int main(){
    return 0;
}