#include <bits/stdc++.h>
#include <iostream>
using namespace std;

// knapsack is all about the subsets
// and a subset is just a collection of the elements which contains certain elements and it does not contain
// certain element so each of the element have a chance to whether be the part of the subset or not
// just some elements are present and some of the elements are not present

void GenerateAllSubset(vector<int> &a, int n, vector<int> &tm){
    if (n == 0){
        for (int i = 0; i < tm.size(); i++){
            cout << tm[i] << " ";
        }
        cout << endl;
        return;
    }

    tm.push_back(a[n-1]);
    GenerateAllSubset(a, n-1, tm);
    tm.pop_back();
    GenerateAllSubset(a, n-1, tm);
}

void AllSubsetSums(vector<int> &a, int s, int n){
    if (n == 0) {
        cout << s << endl;
        return;
    }

    AllSubsetSums(a, s + a[n-1], n-1);
    AllSubsetSums(a, s, n-1);
}

bool targetSubset(vector<int> &a, int s, int n, int target){
    if (s == target) return true;
    if (n == 0) return false;

    return targetSubset(a, s + a[n-1], n-1, target) || targetSubset(a, s, n-1, target);
}

bool targetSubset2(vector<int> &a, int target, int n){
    if (target == 0) return true;
    if (n == 0) return false;

    if (a[n-1] <= target){
        return targetSubset2(a, target - a[n-1], n-1) || targetSubset2(a, target, n-1);
    }else{
        return targetSubset2(a, target, n-1);
    }
}

// this is just the unoptimised code
// because here the subset sum while checking can go negative
// but in the standard format we don't let the subset sum go negative
// it is just little more optimized by maintaining the sums positive only
int countTargetSubsets(vector<int> &a, int s, int n){
    if (s == 0) return 1;
    if (n == 0) return 0;

    if (a[n-1] <= s){
        return countTargetSubsets(a, s - a[n-1], n-1) + countTargetSubsets(a, s, n-1);
    }else{
        return countTargetSubsets(a, s, n-1);
    }
}

// max elements/subsets of coins required to form the sum s

// this one is not so good looking format although it deals with negative subsets
// but there is -infinity used which can be reduced
int mxSubset(vector<int> &a, int n, int s){
    // just corrupt the wrong subsets
    if (s < 0 || n == 0) return -1e8;
    // let go the valid subsets
    if (s == 0) return 0;

    // form a subset of elements
    return max(mxSubset(a, n-1, s - a[n-1]) + 1, mxSubset(a, n-1, s));
}

// simple standard and optimized format

int mxSubset2(vector<int> &a, int n, int s){
    if (n == 0 || s == 0) return 0;

    if (a[n-1] <= s){
        return max(mxSubset2(a, n-1, s - a[n-1]) + 1, mxSubset2(a, n-1, s));
    }else{
        return mxSubset2(a, n-1, s);
    }
}

// minimum number of elements/subset required to form the sum s
int miSubset(vector<int> &a, int n, int s){
    // just the valid subsets are let go
    if (s == 0) return 0;
    // just corrupt the wrong subsets
    if (s < 0 || n == 0) return 1e8; 

    return min(miSubset(a, n-1, s - a[n-1]) + 1, miSubset(a, n-1, s));
}

// standard and optimised code format
int miSubset2(vector<int> &a, int n, int s){
    if (s == 0) return 0;
    if (s < 0 || n == 0) return 1e8;

    if (a[n-1] <= s){
        return min(miSubset2(a, n-1, s-a[n-1]), miSubset2(a, n-1, s));
    }else{
        return miSubset2(a, n-1, s);
    }
}

// unbounded knapsack subsets are different 
// you can add a single element repeatedly into the subset

int dp[10][1000];

void subsetTopDown(vector<int> &a, int n){
    // generate all the possible subsets from a
    int s = 0;
    for (int i = 0; i < n; i++){
        s += a[i];
    }

    for (int i = 0; i < n+1; i++){
        dp[i][0] = 1;
    }

    for (int i = 1; i < n+1; i++){
        for (int j = 1; j < s+1; j++){
            if (a[i-1] <= j){
                dp[i][j] = dp[i-1][j - a[i-1]] + dp[i-1][j];
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    for (int i = 0; i < s+1; i++){
        if (dp[n][i]){
            cout << i << " " << dp[n][i] << endl;
        }
    }
    cout << endl;
}

int main(){
    vector<int> a = {2, 6, 3, 1, 8, 5};
    int n = a.size();
    vector<int> tm;
    int k = 10;
    GenerateAllSubset(a, n, tm);
    // cout << targetSubset(a, 0, n, k) << endl;
    // cout << countTargetSubsets(a, k, n) << endl;
    // cout << mxSubset(a, n, k) << endl;
    // cout << mxSubset2(a, n, k) << endl;
    // cout << miSubset(a, n, k) << endl;
    // cout << endl;
    subsetTopDown(a, n);
}