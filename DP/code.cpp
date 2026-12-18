#include<iostream>
#include<unordered_set>
#include<vector>
#include<algorithm>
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

// Longest Common Subsequence [Rec O(2^n+m)]
int lcsRec(string str1 , string str2){

    int n = str1.size();
    int m = str2.size();

    if(n == 0 || m == 0){
        return 0;
    }
    // Last Chars are Equal
    if(str1[n-1] == str2[m-1]){
        return 1 + lcsRec(str1.substr(0,n-1),str2.substr(0,m-1));
    } else {
        // Last Char's Are Not Equal
        int ans1 = lcsRec(str1.substr(0,n-1),str2);
        int ans2 = lcsRec(str1,str2.substr(0,m-1));
        return max(ans1,ans2);
    }
}

// LCS (Memoization) O(n*m)
int lcsRecMem(string s1,string s2,vector<vector<int>>&s){
    int n = s1.size();
    int m = s2.size();
    if(n == 0 || m == 0){
        return 0;
    }
    if(s[n][m] != -1){
        return s[n][m];
    }
    if(s1[n-1] == s2[m-1]){
        s[n][m] = lcsRecMem(s1.substr(0,n-1),s2.substr(0,m-1),s) + 1;
        return s[n][m];
    } else {
        int ans1 = lcsRecMem(s1.substr(0,n-1),s2,s);
        int ans2 = lcsRecMem(s1,s2.substr(0,m-1),s);
        s[n][m] = max(ans1,ans2);
        return s[n][m];
    }

}

int lcsRecTb(string str1,string str2){
    vector<vector<int>>s(str1.size()+1,vector<int>(str2.size()+1,0));
    int n = str1.size();
    int m = str2.size();
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<m+1;j++){
            if(str1[i-1] == str2[j-1]){
                s[i][j] = s[i-1][j-1] + 1;
            } else {
                s[i][j] = max(s[i-1][j],s[i][j-1]); 
            }
        }
    }
    return s[n][m];
}

string lcsMem(string str1,string str2,vector<vector<string>>&dp){
    int n = str1.size();
    int m = str2.size();
    if(n == 0 || m == 0){
        return "";
    }
    if(dp[n][m] != "-1"){
        return dp[n][m];
    }
    if(str1[n-1] == str2[m-1]){
        dp[n][m] = lcsMem(str1.substr(0,n-1),str2.substr(0,m-1),dp) + str1[n-1] ;
        
    } else {
        string ans1 = lcsMem(str1.substr(0,n-1),str2,dp);
        string ans2 = lcsMem(str1,str2.substr(0,m-1),dp);
        dp[n][m] = ans1.length() >= ans2.length() ? ans1 : ans2;
        
    }
    return dp[n][m];
}

// Longest Common SubString
int lcsubTb(string str1,string str2){
    vector<vector<int>>s(str1.size()+1,vector<int>(str2.size()+1,0));
    int n = str1.size();
    int m = str2.size();
    int ans = 0;
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<m+1;j++){
            if(str1[i-1] == str2[j-1]){
                s[i][j] = s[i-1][j-1] + 1;
                ans = max(ans,s[i][j]);
            } else {
                s[i][j] = 0; 
            }
        }
    }
    return ans;
}

// Longest incresing SubSequence
int LIS(vector<int>arr){
    unordered_set<int>s(arr.begin(),arr.end());
    vector<int>arr2(s.begin(),s.end());
    sort(arr2.begin(),arr2.end());

    // LCS =>LIS
    int n = arr.size();
    int m = arr2.size();
    vector<vector<int>>dp(n+1,vector<int>(m+1,0));
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<m+1;j++){
            if(arr[i-1] == arr2[j-1]){
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                int ans1 = dp[i-1][j];
                int ans2 = dp[i][j-1];
                dp[i][j] = max(ans1,ans2);
            }
        }
    }
    return dp[n][m];
}

// Edit Distance *****
int editDistn(string w1,string w2){
    int n = w1.size();
    int m = w2.size();
    vector<vector<int>>dp(n+1,vector<int>(m+1,0));
    for(int i = 0;i<n+1;i++){
        dp[i][0] = i;
    }
    for(int j = 0;j<m+1;j++){
        dp[0][j] = j;
    }
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<m+1;j++){
            if(w1[i-1] == w2[j-1]){
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + min(min(dp[i][j-1],dp[i-1][j]),dp[i-1][j-1]);
            }
        }
    }
    return dp[n][m];
}
// WildCard Matching
bool wildCard(string t,string p){
    int n = t.size();
    int m = p.size();
    vector<vector<bool>>dp(t.size()+1,vector<bool>(p.size()+1,false));
    dp[0][0] = true;
    for(int j = 1;j<m+1;j++){
        if(p[j-1] == '*'){
            dp[0][j] = dp[0][j-1];
        } else {
            dp[0][j] = false;
        }
    }

    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<m+1;j++){
            if(t[i-1] == p[j-1] || p[j-1] == '?'){
                dp[i][j] = dp[i-1][j-1];
            } else if(p[j-1] == '*'){
                dp[i][j] = dp[i-1][j] || dp[i][j-1];
            } else {
                dp[i][j] = false;
            }
        }
    }
    return dp[n][m];
}

// Catlan's Number
// Nth Catlan [Recursion]
int catlan(int n){
    if(n == 0 || n == 1){
        return 1;
    }
    int ans = 0;
    for(int i = 0;i<n;i++){
        ans += catlan(i) * catlan(n-1-i);
    }
    return ans;
}

int catlanMem(int n,vector<int>&dp){
    if(n == 0 || n == 1){
        return 1;
    }
    if(dp[n] != -1){
        return dp[n];
    }
    int ans = 0;
    for(int i = 0;i<n;i++){
        ans += catlanMem(i,dp) * catlanMem(n-i-1,dp);
    }
    return dp[n] = ans;
}

int catlanTb(int n){
    vector<int>dp(n+1,0);
    dp[0] = 1;
    dp[1] = 1;
    for(int i = 2;i<n+1;i++){
        for(int j = 0;j<i;j++){
            dp[i] += dp[j] * dp[i-j-1];
        }
    }
    return dp[n];

}

// Mountain Ranges
int mountainRange(int n){
    vector<int>dp(n+1,0);
    dp[0] = 1;
    dp[1] = 1;
    for(int i = 2;i<n+1;i++){
        for(int j = 0;j<i;j++){
            dp[i] += dp[j] * dp[i-j-1];
        }
    }
    return dp[n];
}

// Matrix Chain Multiplication
int mcmRec(vector<int>nums,int i,int j){
    if(i == j){
        return 0;
    }
    int ans = INT_MAX;
    for(int k = i;k<j;k++){
        int cost1 = mcmRec(nums,i,k);
        int cost2 = mcmRec(nums,k+1,j);

        int currCost = cost1 + cost2 + (nums[i-1] * nums[k] * nums[j]);
        ans = min(ans,currCost);
    }
    return ans;
}

int mcmMem(vector<int>nums,int i,int j,vector<vector<int>>&dp){
    if(i == j){
        return 0;
    }
    if(dp[i][j] != -1){
        return dp[i][j];
    }
    int ans = INT_MAX;
    for(int k = i;k<j;k++){
        int cost1 = mcmRec(nums,i,k);
        int cost2 = mcmRec(nums,k+1,j);

        int currCost = cost1 + cost2 + (nums[i-1] * nums[k] * nums[j]);
        ans = min(ans,currCost);
    }
    return dp[i][j] = ans;
}

int mcmTb(vector<int>nums){
    int n = nums.size();
    vector<vector<int>>dp(n,vector<int>(n,0));
    for(int i = 1;i<n;i++){
        dp[i][i] = 0;

    }

    for(int len = 2;len<n;len++){
        for(int i = 1;i<= n-len;i++){
            int j = i+len -1;
            dp[i][j] = INT_MAX;
            for(int k = i;k<j;k++){
                int cost1 = dp[i][k];
                int cost2 = dp[k+1][j];
                int currCost = cost1 + cost2 + (nums[i-1] *nums[k]*nums[j]);
                dp[i][j] = min(dp[i][j],currCost);
            }
        }
    }
    return dp[1][n-1];
}

// Minimum Paritioning
int getMinDiff(vector<int>nums){
    int n = nums.size();
    int totalSum = 0;
    for(int i = 0;i<n;i++){
        totalSum += nums[i];
    }
    int halfSum = totalSum / 2;
    vector<vector<int>>dp(n+1,vector<int>(halfSum+1,0));
    
    for(int i = 1;i<n+1;i++){
        for(int j = 1;j<halfSum+1;j++){
            if(nums[i-1] <= j){
                int include = dp[i-1][j - nums[i-1]] + nums[i-1];
                int exclude = dp[i-1][j];
                dp[i][j] = max(include,exclude);
            } else {
                dp[i][j] = dp[i-1][j];
            }
        }
    }
    int grp1Sum = dp[n][halfSum];
    int grp2Sum = totalSum - grp1Sum;
    return abs(grp1Sum - grp2Sum);
}


int main(){
    vector<int>nums = {1,6,11,5};
    int n = nums.size();
    vector<vector<int>>dp(n,vector<int>(n,-1));
    // cout << mcmRec(nums,1, n-1) << endl;
    // cout << mcmMem(nums,1,n-1,dp) << endl;
    // cout << mcmTb(nums) << endl;
    cout << getMinDiff(nums) << endl;
    return 0;
}