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

// 0-1 KnapSack


int main(){
    int n = 5;
    vector<int>dp(n+1,-1);
    // cout << fibonacciDP(n,dp) << endl;
    // cout << waysTb(n) << endl;
    // cout << wayToClimb(n,dp) << endl;
    cout << wayToClimbTb(n) << endl;
    return 0;
}