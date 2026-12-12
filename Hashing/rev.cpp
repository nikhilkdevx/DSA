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

class HashTable{
    public:
    Node**table;
    int totalSize;
    int currSize;

    int hashFunction(string key){
        int idx = 0;
        for(int i = 0;i<key.size();i++){
            idx = idx + (key[i] * key[i]) % totalSize;
        }
        return idx % totalSize;
    }

    void insert(string key,int val){
        int idx = hashFunction(key);
        Node* newNode = new Node(key,val);
        newNode->next = table[idx];
        currSize++;

        double lambda = currSize / (double)totalSize;
        if(lambda > 1){
            rehash();
        } 
    }

    void rehash(){
        Node**oldTable = table;
        int oldSize = totalSize;

        totalSize = 2 * oldSize;
        currSize = 0;
        table = new Node*[totalSize];

        for(int i = 0;i<totalSize;i++){
            table[i] = NULL;
        }

        for(int i = 0;i<oldSize;i++){
            Node* temp = oldTable[i];
            while(temp != NULL){
                insert(temp->key,temp->val);
                temp = temp->next;
            }

            if(oldTable[i] != NULL){
                delete oldTable[i];
            }
            
        }

        delete [] oldTable;

    }

    HashTable(int size = 5){
        int currSize = 0;
        totalSize = size;
        table = new Node*[totalSize];
        for(int i = 0;i<totalSize;i++){
            table[i] = NULL;
        }
    }

};

int main(){
    return 0;
}