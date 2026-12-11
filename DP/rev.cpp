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

// Memoization ---> O(n*W);
int knapSackMem(vector<int>wt,vector<int>val,int n,int W,vector<vector<int>>&dp){
    if(W == 0 || n == 0){
        return 0;
    }
    if(dp[n][W] != -1){
        return dp[n][W];
    }
    int itemWt = wt[n-1];
    int itemVal = val[n-1];
    if(itemWt <= W){
        int include = knapSackMem(wt,val,n-1,W-itemWt,dp) + itemVal;
        int exclude = knapSackMem(wt,val,n-1,W,dp);
        dp[n][W] = max(include,exclude);
    } else {
        dp[n][W] = knapSackMem(wt,val,n-1,W,dp);
    }
    return dp[n][W];
}

// Tabulation --> O(n*W)
int knapSackTb(vector<int>wt,vector<int>val,int n,int W){
    return 0;
}

int main(){
    vector<int>wt = {2,5,1,3,4};
    vector<int>val = {15,14,10,45,30};
    int W = 7;
    int n = 5;
    vector<vector<int>>dp(n+1,vector<int>(W+1,-1));
    // cout << knapSackRec(wt,val,n,W) << endl;
    cout << knapSackMem(wt,val,n,W,dp) << endl;
    return 0;
}