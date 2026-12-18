#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
using namespace std;

class Node{
    public:
    unordered_map<char,Node*>child;
    bool endOfWord;
    Node(){
        endOfWord = false;
    }
};

class Trie{
    public:
    Node* root;
    Trie(){
    root = new Node();
    }

    void insert(string key){
        Node* temp = root;
        for(int i = 0;i<key.size();i++){
            if(temp->child.count(key[i]) == 0){
                temp->child[key[i]] = new Node;
            }
            temp = temp->child[key[i]];
        }
        temp->endOfWord = true;
    }

    bool search(string key){
        Node* temp = root;
        for(int i = 0;i<key.size();i++){
            if(temp->child.count(key[i]) == 0){
                return false;
            }
            temp = temp->child[key[i]];
        }
        return temp->endOfWord;
    }

    bool startsWith (string preFix){
        Node* temp = root;
        for(int i = 0;i<preFix.size();i++){
            char curr = preFix[i];
            if(temp->child.count(curr)){
                temp = temp->child[curr];
            } else {
                return false;
            }
        }
        return true;
    }

    int countHelper(Node* root){
        int count = 1;
        for(auto i : root->child){
            count += countHelper(i.second);
        }
        return count;
    }

    int countNodes(){
        Node* temp = root;
        int ans = countHelper(temp) - 1;
        return ans;
    }

};

void wordBreak(string &word,vector<string>&dict){
    Trie trie;
    for(auto i : dict){
        trie.insert(i);
    }
    
}

int main(){
    vector<string>dict = {"i","like","app","apple","phone","ice"};
    string word = "ilikeapple";
    return 0;
}