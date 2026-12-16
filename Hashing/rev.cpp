#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
#include<unordered_set>
using namespace std; 

// class Node{
//     public:
//     int val;
//     string key;
//     Node* next;

//     Node(string key,int val){
//         this->key = key;
//         this->val = val;
//         next = NULL;
//     }

//     ~Node(){
//         if(next != NULL){
//             delete next;
//         }
//     }
// };

// class HashTable{
//     public:
//     Node**table;
//     int totalSize;
//     int currSize;

//     int hashFunction(string key){
//         int idx = 0;
//         for(int i = 0;i<key.size();i++){
//             idx = idx + (key[i] * key[i]) % totalSize;
//         }
//         return idx % totalSize;
//     }
//     void rehash(){
//         Node**oldTable = table;
//         int oldSize = totalSize;

//         totalSize = 2 * oldSize;
//         currSize = 0;
//         table = new Node*[totalSize];

//         for(int i = 0;i<totalSize;i++){
//             table[i] = NULL;
//         }

//         for(int i = 0;i<oldSize;i++){
//             Node* temp = oldTable[i];
//             while(temp != NULL){
//                 insert(temp->key,temp->val);
//                 temp = temp->next;
//             }

//             if(oldTable[i] != NULL){
//                 delete oldTable[i];
//             }
            
//         }

//         delete [] oldTable;

//     }
    

//     HashTable(int size = 5){
//         currSize = 0;
//         totalSize = size;
//         table = new Node*[totalSize];
//         for(int i = 0;i<totalSize;i++){
//             table[i] = NULL;
//         }
//     }

//     void insert(string key,int val){
//         int idx = hashFunction(key);
//         Node* newNode = new Node(key,val);
//         newNode->next = table[idx];
//         table[idx] = newNode;
//         currSize++;

//         double lambda = currSize / (double)totalSize;
//         if(lambda > 1){
//             rehash();
//         } 
//     }

//     bool exists(string key){
//         int idx = hashFunction(key);
//         Node* temp = table[idx];
//         while(temp != NULL){
//             if(temp->key == key){
//                 return true;
//             }
//             temp = temp->next;
//         }
//         return false;
//     }

//     int search(string key){
//         int idx = hashFunction(key);
//         Node* temp = table[idx];
//         while(temp != NULL){
//             if(temp->key == key){
//                 return temp->val;
//             }
//             temp = temp->next;
//         }
//         return -1;
//     }

//     void remove(string key){
//         int idx = hashFunction(key);
//         Node* temp = table[idx];
//         Node* prev = temp;

//         while (temp != NULL){
//             if(temp->key == key){
//                 if(temp == prev){
//                     table[idx] = temp->next;
//                 } else{
//                     prev->next = temp->next;
//                 }
//                 temp->next = NULL;
//                 delete temp;
//                 currSize--;
//                 break;

//             }
//             prev = temp;
//             temp = temp->next;
            
//         }
        
//     }

//     void print (){
//         for(int i = 0;i<totalSize;i++){
//             cout << "idx" << i << "->";
//             Node* temp = table[i];
//             while(temp != NULL){
//                 cout << temp->key << " : " << temp->val << endl;
//                 temp = temp->next;
//             }
            
//         }
//     }
    
//     ~HashTable(){
//     for(int i = 0; i < totalSize; i++){
//         delete table[i];
//     }

//     delete[] table;
//     }



// };

// Majority Element
void majorityEle(vector<int>nums){
    int n = nums.size();
    unordered_map<int,int>mp;
    for(int i = 0;i<n;i++){
        mp[nums[i]]++;
    }

    for(auto i : mp){
        if(i.second > n/3){
            cout << i.first << endl;
        }
    }
}

// Valid Anagram
bool validAna(string s1,string s2){
    int s = s1.size();
    int t = s2.size();
    if(s != t){
        return false;
    }
    unordered_map<char,int>mp;
    for(int i = 0;i<s;i++){
        mp[s1[i]]++;
    }

    for(int i = 0;i<t;i++){
        if(mp.count(s2[i]) == 0){
            return false;
        }
        if(mp.count(s2[i]) == 1){
            mp[s2[i]]--;
        }
        if(mp[s2[i]] == 0){
            mp.erase(s2[i]);
        }
    }

    if(!mp.empty()){
        return false;
    }
    
    return true;

}

// Union & InterSection
void uni(vector<int>num1,vector<int>num2){
    unordered_set<int>s;
    for(int i = 0;i<num1.size();i++){
        s.insert(num1[i]);
    }

    for(int i = 0;i<num2.size();i++){
        s.insert(num2[i]);
    }

    for(auto i : s){
        cout << i << " ";
    }
    cout << endl;
}

void inter(vector<int>num1,vector<int>num2){
    unordered_set<int>s;
    for(int i = 0;i<num1.size();i++){
        s.insert(num1[i]);
    }

    for(int i = 0;i<num2.size();i++){
        if(s.count(num2[i]) == 1){
            cout << num2[i] << " ";
            s.erase(num2[i]); 
        }
    }
}

// Itinerary From Tickets
void itn(unordered_map<string,string>tickets){
    unordered_set<string>to;
    for(auto i : tickets){
        to.insert(i.second);
    }

    string st = "";
    for(auto i : tickets){
        if(to.count(i.first) == 0){
            st = i.first;
        }
    }

    cout << st << "->";
    while(tickets.count(st)){
        cout << tickets[st] << "->";
        st = tickets[st];
    }
    cout << "Destination Arrived\n";
}

// Largest Subarr with sum 0 [BruteForce O(n^3)]
void subArr(vector<int>nums){
    vector<vector<int>>ans;
    for(int i = 0;i<nums.size();i++){
        vector<int>temp;
        for(int j = i;j<nums.size();j++){
            temp.push_back(nums[j]);
            int sum = 0;
            for(int k = 0;k<temp.size();k++){
                sum += temp[k];
            }
            if(sum == 0){
                ans.push_back(temp);
            }
        }
    }
    pair<int,int>Final(0,0);
    
    for(int i = 0;i<ans.size();i++){
        int currLen = ans[i].size();
        if(Final.second < currLen){
            Final.first = i;
            Final.second = currLen;
        }
    }
    cout << "MaxSubArr : " << Final.first << endl; 
}

// Largest SubArr Optimized 
void largestSubArr(vector<int>nums){
    unordered_map<int,int>s;
    int sum = 0;
    int ans = 0;
    for(int i = 0;i<nums.size();i++){
        sum+= nums[i];
        if(s.count(sum)){
            int currLen = i - s[sum];
            ans = max(currLen,ans);
        } else {
            s[sum] = i;
        }
    }
    cout << ans << endl;
}

void subArrk(vector<int>nums,int k){
    unordered_map<int,int>m;
    int ans = 0;
    int sum = 0;
    m[0] = 1;
    for(int i = 0;i<nums.size();i++){
        sum += nums[i];
        if(m.count(sum-k)){
            int currLen = i - m[sum-k];
            ans = max(ans,currLen);
        } else {
            m[sum-k] = i;
        }
    }
    cout << ans << endl;
}
// Pair Sum [Brute Force]
void pairSum(vector<int>nums,int target){
    int n = nums.size();
    for(int i = 0;i<n;i++){
        for(int j = i+1 ;j<n;j++){
            if(nums[i] + nums[j] == target){
                cout << "Pairs are : " << nums[i] << "," << nums[j] << endl;
            }
        }
    }
}

// Pair Sum [Pointers Approach]
void pairSumPointers(vector<int>nums,int target){
    sort(nums.begin(),nums.end());
    int n = nums.size();
    int i = 0;
    int j = n-1;
    while( i < j ){
        if(nums[i] + nums[j] == target){
            cout << "Pairs are : " << nums[i] << "," << nums[j];
            break;
        } else if(nums[i] + nums[j] > target){
            j--;
        } else {
            i++;
        }
    }
}

void pairSumHashing(vector<int>nums,int target){
    unordered_map<int,int>m;
    for(int i = 0;i<nums.size();i++){
        int complete = target - nums[i];
        if(m.count(complete)){
            cout << "ans : " << m[complete] << "," << i << endl;
        } else {
            m[nums[i]] = i;
        }
    }
}

int main(){
    vector<int>nums = {1,2,11,7,15,5,9};
    int target = 9;
    pairSumHashing(nums,target);
    return 0;
}