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
    public:

    HashTable(int size = 5){
        currSize = 0;
        totalSize = size;
        table = new Node*[totalSize];
        for(int i = 0;i<totalSize;i++){
            table[i] = NULL;
        }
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

    bool exists(string key){
        int idx = hashFunction(key);
        Node* temp = table[idx];
        while(temp != NULL){
            if(temp->key == key){
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    int search(string key){
        int idx = hashFunction(key);
        Node* temp = table[idx];
        while(temp != NULL){
            if(temp->key == key){
                return temp->val;
            }
            temp = temp->next;
        }
        return -1;
    }

    void remove(string key){
        int idx = hashFunction(key);
        Node* temp = table[idx];
        Node* prev = temp;

        while (temp != NULL){
            if(temp->key == key){
                if(temp == prev){
                    table[idx] = temp->next;
                } else{
                    prev->next = temp->next;
                }
                temp->next = NULL;
                delete temp;
                currSize--;
                break;

            }
            prev = temp;
            temp = temp->next;
            
        }
        
    }



};

int main(){
    HashTable table(6);
    table.insert("Delhi",100);
    table.insert("Mumbai",200);
    cout << table.exists("Delhi") << endl;
    return 0;
}