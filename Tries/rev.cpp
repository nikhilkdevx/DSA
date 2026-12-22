#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include<unordered_map>
using namespace std;

class Node{
    public:
    unordered_map<char,Node*>child;
    bool endOfWord;
    vector<string>words;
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

    void insert(string word){
        Node* temp = root;
        string key = word;
        sort(key.begin(),key.end());
        
        for(char ch : key){
            if(temp->child.count(ch) == 0){
            temp->child[ch] = new Node();
            }
            temp = temp->child[ch];
        }
        temp->endOfWord = true;
        temp->words.push_back(word);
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
        int ans = countHelper(temp);
        return ans;
    }

    

};

bool wordBreak(string word,vector<string>&dict,Trie &trie){
    if(word.size() == 0){
        return true;
    }
    for(int i = 0;i<word.size();i++){
        string curr = word.substr(0,i+1);
        string leftOver = word.substr(i+1);
        if(trie.search(curr) && wordBreak(leftOver,dict,trie)){
            return true;
        }
    }
    return false;
}

int countUniqueSubStrings(string key){
    Trie trie;
    for(int i = 0;i<key.size();i++){
        string curr = key.substr(i);
        trie.insert(curr);
    }
    return trie.countNodes();
}

void longestWordWithAllPrefix(Trie &trie,vector<string>&dict){
    string ans = "";
    for(int i = 0;i<dict.size();i++){
        string currWord = dict[i];
        
    }
}

// Assign Question
// 1

void collect(Node* root,vector<vector<string>>&ans){
    if(root->endOfWord){
        ans.push_back(root->words);
    }

    for(auto p : root->child){
        collect(p.second,ans);
    }
}

void grpAna(Trie &trie){
    vector<vector<string>>ans;
    collect(trie.root,ans);
    for(int i = 0;i<ans.size();i++){
        for(int j = 0;j<ans[i].size();j++){
            cout << ans[i][j] << " ";
        }
        cout << endl;
    }
}


int main(){
    Trie trie;
    vector<string> dict = {"eat","tea","tan","ate","nat","bat"};
    for(auto i : dict){
        trie.insert(i);
    }
    grpAna(trie);
    return 0;
}