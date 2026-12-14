#include<iostream>
#include<vector>
using namespace std;

int fibonacci(int n){ // Normal Code with (O(2^n)) time complexity
    if( n == 0 || n == 1){
        return n;
    }
    return fibonacci(n-1) + fibonacci (n-2);
}
// Memoization Dp App. [Recursion Based]
int fibonacciDP(int n,vector<int>&dp){ // Optimized Code with (O(n)) time complexity
    if( n == 0 || n == 1){
        return n;
    }
    if(dp[n] != -1){
        return dp[n];
    }
    dp[n] = fibonacciDP(n-1,dp) + fibonacciDP(n-2,dp);
    return dp[n];
}

// Tabulation Dp App. [Loops Based]
int fibTb(int n){
    vector<int>dp(n+1,-1);
    dp[0] = 0;
    dp[1] = 1;

    for(int i = 2;i<= n;i++){
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n]; 
}

// climbing Upstairs Problem
int ways(int n,vector<int>&dp){
    if(n == 0 || n == 1){
        return 1;
    }
    if(dp[n] != -1){
        return dp[n];
    }
    dp[n] =  ways(n-1,dp) + ways(n-2,dp);
    return dp[n];
}

int waysTb(int n){
    vector<int>dp(n+1,-1);
    dp[0] = 1;
    dp[1] = 1;
    for(int i = 2;i<= n;i++){
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n];
}

// Climbing Upstairs Variation [Through Memoization]
int wayToClimb(int n,vector<int>&dp){
    if(n == 0 || n == 1){
        return 1;
    }
    if(n == 2){
        return n;
    }
    if(dp[n] != -1){
        return dp[n];
    }
    dp[n] = wayToClimb(n-1,dp) + wayToClimb(n-2,dp) + wayToClimb(n-3,dp);
    return dp[n]; 
}

// Climbing Upstairs Variation [Through Tabulation]
int wayToClimbTb(int n){
    vector<int>dp(n+1,-1);
    dp[0] = 1;
    dp[1] = 1;
    dp[2] = 2;
    for(int i = 3;i<=n;i++){
        dp[i] = dp[i-1] + dp[i-2] + dp[i-3];
    }
    return dp[n];
}

// 0-1 knapSackRec
int knapSackRec(vector<int> &val,vector<int> &wt, int W,int n){ // Rec Based O(2^n)
    if(n == 0 || W == 0){
        return 0;
    }

    int itemWt = wt[n-1];
    int itemVal = val[n-1];

    if(itemWt <= W){ // valid wt
        // include
        int include = knapSackRec(val,wt,W-itemWt, n-1) + itemVal; 
        
        // exclude
        int exclude = knapSackRec(val,wt,W,n-1);
        return max(include,exclude);

    } else {
        return knapSackRec(val,wt,W,n-1);
    }
}
// Memoization O(n*W)
int knapSackMem(vector<int> &val,vector<int> &wt, int W,int n,vector<vector<int>>&dp){ // Rec Based O(2^n)
    if(n == 0 || W == 0){
        return 0;
    }
    if(dp[n][W] != -1){
        return dp[n][W];
    }
    int itemWt = wt[n-1];
    int itemVal = val[n-1];

    if(itemWt <= W){ // valid wt
        // include
        int include = knapSackMem(val,wt,W-itemWt, n-1,dp) + itemVal; 
        
        // exclude
        int exclude = knapSackMem(val,wt,W,n-1,dp);
        dp[n][W] = max(include,exclude);

    } else {
        dp[n][W] = knapSackMem(val,wt,W,n-1,dp);
    }
    return dp[n][W];
}

int knapSackTb(vector<int> &val,vector<int> &wt, int W,int n){ // O(n*W)
    vector<vector<int>>dp(n+1,vector<int>(W+1,0));
    for(int i = 1;i<n+1;i++){
        for(int j = 1 ;j<W+1;j++){
            int itemWt = wt[i-1];
            int itemVal = val[i-1];
            if(itemWt <= j){
                dp[i][j] = max(itemVal + dp[i-1][j-itemWt],dp[i-1][j]);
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

// Target Sum Subset
bool targetSumTb(vector<int> nums,int target){
    int n = nums.size();
    vector<vector<int>> dp(n+1, vector<int>(target+1,0));

    for(int i=1;i<=n;i++){
        for(int j = 1;j<=target;j++){
            if(nums[i-1] <=j){
                dp[i][j] = max(nums[i-1] + dp[i-1][j-nums[i-1]],dp[i-1][j]);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }
    return dp[n][target] == target;
    
} 

// Unbounded KnapSack --> Items are infinte here
int unboundedKnapSack(vector<int> &val,vector<int> &wt, int W,int n){
    vector<vector<int>> dp(n+1, vector<int>(W+1,0));
    
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<W+1;j++){
            int itemVal = val[i-1];
            int itemWt = wt[i-1];
            if(itemWt <= j){
                dp[i][j] = max(dp[i][j-itemWt]+itemVal,dp[i-1][j]);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }
    return dp[n][W];
}

// Variations of Unbounded KnapSack
// Coin Change
// Rod Cutting
int rodCut(vector<int>price,vector<int>len,int n,int rodLen){
    vector<vector<int>>dp(n+1,vector<int>(rodLen + 1,0));

    for(int i = 1;i<n+1;i++){
        int currPrice = price[i-1];
        int currLen = len[i-1];
        for(int j = 1;j<rodLen+1;j++){
            if(currLen <= j){
                int include = dp[i][j-currLen] + currPrice;
                int exclude = dp[i-1][j];
                dp[i][j] = max(include,exclude);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    for(int i = 0;i<n+1;i++){
        for(int j = 0;j<rodLen+1;j++){
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }

    return dp[n][rodLen];

}

int main(){
    vector<int>price = {1,5,8,9,10,17,17,20};
    vector<int>len = {1,2,3,4,5,6,7,8};
    int n = price.size();
    int rodLen = 8;
    cout << rodCut(price,len,n,rodLen);
    return 0;
}