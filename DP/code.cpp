#include<iostream>
#include<vector>
using namespace std;

int fibonacci(int n){ // Normal Code with (O(2^n)) time complexity
    if( n == 0 || n == 1){
        return n;
    }
    return fibonacci(n-1) + fibonacci (n-2);
}

int fibonacciDP(int n,vector<int>&dp){ // Optimized Code with (O(n)) time complexity
    if( n == 0 || n == 1){
        return n;
    }
    if(dp[n] != -1){
        return dp[n];
    }
    dp[n] = fibonacci(n-1) + fibonacci (n-2);
    return dp[n];
}

int main(){
    int n = 5;
    vector<int>dp(n+1,-1);
    cout << fibonacciDP(n,dp) << endl;;
}