#include<iostream>
#include<vector>
using namespace std;

// Simple Recursion Logic --> O(2^n)
int knapSackRec(vector<int>wt,vector<int>val,int n,int W){
    if(W == 0 || n == 0){
        return 0;
    }
    int itemWt = wt[n-1];
    int itemVal = val[n-1];
    if(itemWt <= W){
        int include = knapSackRec(wt,val,n-1,W-itemWt) + itemVal;
        int exclude = knapSackRec(wt,val,n-1,W);
        return max(include,exclude);
    } else {
        return knapSackRec(wt,val,n-1,W);
    }
}

int main(){
    vector<int>wt = {2,5,1,3,4};
    vector<int>val = {15,14,10,45,30};
    int W = 7;
    int n = 5;
    cout << knapSackRec(wt,val,n,W) << endl;
    return 0;
}