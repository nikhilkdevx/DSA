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

};

int main(){
    return 0;
}