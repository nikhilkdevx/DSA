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
    vector<vector<int>>dp(n+1,vector<int>(W+1,0));
    for(int i = 1;i<n+1;i++){
        int itemWt = wt[i-1];
        int itemVal = val[i-1];
        for(int j = 1;j<W+1;j++){
            if(itemWt <= j){
                dp[i][j] = max(dp[i-1][j-itemWt] + itemVal,dp[i-1][j]);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    for(int i = 0;i<n+1;i++){
        for(int j = 0;j<W+1;j++){
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }
    
    return dp[n][W];
}

// Target Sum SubSet
int targetSumMem(vector<vector<int>>&dp,int target,vector<int>nums,int n){
    
    if(target == 0){
        return 0;
    }
    if(n == 0){
        return -1;
    }
    if(dp[n][target] != -1){
        return dp[n][target];
    }
    int currNum = nums[n-1];
    if(currNum <= target){
        // include
        int include = targetSumMem(dp,target-nums[n-1],nums,n-1);
        if(include == 0){
            include = target;
        }
        // exclude
        int exclude = targetSumMem(dp,target,nums,n-1);
        if(exclude == 0){
            exclude = target;
        }
        dp[n][target] = max(include,exclude);
    } else {
        // exclude
        dp[n][target] = targetSumMem(dp,target,nums,n-1);
    }
    return dp[n][target];
}

bool targetSumHelper(vector<vector<int>>&dp,int target,int n){

    return dp[n][target] == target;
}

int main(){
    // vector<int>wt = {2,5,1,3,4};
    // vector<int>val = {15,14,10,45,30};
    // int W = 7;
    // int n = 5;
    // vector<vector<int>>dp(n+1,vector<int>(W+1,-1));
    // // cout << knapSackRec(wt,val,n,W) << endl;
    // // cout << knapSackMem(wt,val,n,W,dp) << endl;
    // cout << knapSackTb(wt,val,n,W) << endl;
    vector<int>nums = {1,2,5,7};
    int target = 7;
    int n = nums.size();
    vector<vector<int>>dp(n+1,vector<int>(target+1,-1));
    targetSumMem(dp,target,nums,n);
    // for(int i = 0;i<n+1;i++){
    //     for(int j = 0;j<target+1;j++){
    //         cout << dp[i][j] << " ";

    //     }
    //     cout << endl;
    // }
    cout << targetSumHelper(dp,target,n);
    return 0;
}