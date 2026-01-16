#include <iostream>
#include <bits/stdc++.h>
using namespace std;

// int dp[20][20];
map<pair<int, int>, int> fq;
int dp[100][100000];
bool t[100][100];
int memo[100][100];
// memset(dp, -1, sizeof(dp));

// subset is just the presence of some elements and some elements not being present

int knap(int wt[], int val[], int n, int w){
    if (w == 0 || n == 0){
        return 0;
    }


    if (wt[n-1] <= w){
        // there is available space
        return max(knap(wt, val, n-1, w - wt[n-1]) + val[n-1], knap(wt, val, n-1, w));
    }else{
        return knap(wt, val, n-1, w);
    }
}

int knapmemo(int wt[], int val[], int n, int w){
    if (w == 0 || n == 0){
        return 0;
    }

    if (fq[{n, w}] != 0){
        // if you have the amswer of the current state then return that answer
        // cout << "n: " << n << " w: " << w << endl;
        return fq[{n, w}];
    }


    if (wt[n] <= w){
        return fq[{n, w}] = max(knap(wt, val, n-1, w - wt[n-1]) + val[n-1], knap(wt, val, n-1, w));
    }else{ 
        return fq[{n, w}] = knap(wt, val, n-1, w);
    }
}

int dpknap(vector<int> wts, vector<int> val, int n, int w){

    for (int i = 1; i < n+1; i++){
        for (int j = 1; j < w+1; j++){
            if (wts[i-1] <= j){
                dp[i][j] = max(dp[i-1][j - wts[i-1]] + val[i-1], dp[i-1][j]);
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    cout << dp[n][w] << endl;
    return 0;
}

bool subsetpresent(vector<int> a, int n, int k){
    if (k == 0) return true;
    if (n == 0) return false;   

    if (a[n-1] <= k){
        return (subsetpresent(a, n-1, k - a[n-1]) || subsetpresent(a, n-1, k));
    }else{
        return (subsetpresent(a, n-1, k));
    }
}

// subset sum weather some combination of elements lets us form the sum j
bool dpsub(vector<int> a, int n, int k){
    for (int i = 0; i < n; i++){
        t[i][0] = true;
        // 0 sum is always possible by any number of elements
    }

    // dp[i][j] tells weather the sum j is possible using the i elements

    for (int i = 1; i < n+1; i++){
        // we are current using i elements
        for (int j = 1; j < k+1; j++){
            // weather the sum j is possible using the i elements
            if (a[i-1] <= j){
                t[i][j] = (t[i-1][j - a[i-1]] || t[i-1][j]);
                // using the i number of elements can i create the sum j
                // when the contribution of the ith element is made
                // now can rest of the contribution be made by the rest of the i - 1 elements
                // or this sum has already been made,
                //  
            }else{
                // when this element has no contribution in the result
                // then just copy the result that was made by the rest of the elements
                t[i][j] = t[i-1][j];
            }
        }
    }

    cout << t[n][k] << endl;
    return t[n][k];

}

int dpsubsum(vector<int> a, int n, int k){
    // you can always make the zero sum

    for (int i = 0; i < n+1; i++){
        dp[i][0] = 1;
    }
    // when the sum is zero take 1

    for (int i = 1; i < n+1; i++){
        for (int j = 1; j < k + 1; j++){
            if (a[i-1] <= j){
                // we calculate the best/optimal solution for each of the weights
                dp[i][j] = dp[i-1][j-a[i-1]] + dp[i-1][j];
                // i'th row contains all the aptimal answer with the contribution of ith element
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    cout << dp[n][k] << endl;
    return dp[n][k];
}

int minsubdiff(vector<int> a, int n, int s1, int s2){
    if (n == 0){
        // cout << s1 << " " << s2 << " " << s1 - s2 << endl;
        return abs(s1 - s2);
    }
    // when we have found an equal sum, uko,sing all the elements        // when the equal sum has not been found using all the elements

    return min(minsubdiff(a, n-1, s1 + a[n-1], s2), minsubdiff(a, n-1, s1, s2 + a[n-1]));
}

int minsubdiff2(vector<int> a, int n, int s, int tot){
    if (n == 0)
        return abs(tot - 2*s);

    if (s + a[n-1] <= (tot/2)){
        return min(minsubdiff2(a, n-1, s + a[n-1], tot), minsubdiff2(a, n-1, s, tot));
    }else{
        return minsubdiff2(a, n-1, s, tot);
    }
}

int minsubdiff3(vector<int> a, int n, int s, int tot){
    if (n == 0)
        return abs(tot - 2*s);

    return min(minsubdiff2(a, n-1, s + a[n-1], tot), minsubdiff2(a, n-1, s, tot));
}

void dpminsubdiff(vector<int> a, int n){
    // find the minimum subset diff
    int s = 0;
    for (int i = 0; i < n; i++){
        s += a[i];
    }   

    for (int i = 0; i < n+1; i++){
        dp[i][0] = 1;
        // we can always create the 0 sum using any of the elements
    }
    // we having two subsets s1 and s2, 
    for (int i = 1; i < n+1; i++){
        // we are having i elements
        for (int j = 1; j <= s; j++){
            if (a[i-1] <= j){
                dp[i][j] = (dp[i-1][j - a[i-1]] || dp[i-1][j]);
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    int r = 1e8;
    for (int i = 1; i <= ((s)); i++){
        if (dp[n][i]){
            r = min(r, abs(s - 2*i));
        }
    }
    cout << r << endl;
    return;
}

int coinch(vector<int> a, int n, int s){
    if (s == 0) return 0;
    if (n == 0) return 1e8;

    if (a[n-1] <= s){
        return min(coinch(a, n, s - a[n-1]) + 1, coinch(a, n - 1, s));
    }else{
        return coinch(a, n-1, s);
    }
}

int targetsum(vector<int> a, int n, int s){
    if(s == 0){
        return 1;
    }

    if (n == 0 || s < 0){
        return 0;
    } 

    return targetsum(a, n-1, s+a[n-1]) || targetsum(a, n-1, s-a[n-1]);
}

void sums(vector<int> a, int n){
    // i have to construct all the possible sums
    // 0 sum can always be costructed
    int s = 0;
    for (int i = 0; i < n+1; i++){
        dp[i][0] = 1;
        s += a[i-1];
    }
    // all the sums that can be constructed would definitely lie in the total sum
    for (int i = 1; i < n+1; i++){
        for (int j = 1; j < s+1; j++){
            if (a[i-1] <= j){
                // if the element is less than j then only we can construct a sum
                dp[i][j] = dp[i-1][j - a[i-1]] || dp[i-1][j];
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }
}

void subsets(vector<int> &a, int n, int s){
    // prints all the subsets that can be formed by the array
    // so when we are exhausted with all the elements then we get a subset sum
    if (n == 0){
        cout << s << endl;
        return;
    }

    subsets(a, n-1, s + a[n-1]);
    subsets(a, n-1, s);
}

// subsets is all about adding some elements and ignoring some while adding some constraints over them

void subsetsinx(vector<int> &a, int n, int s, int x){
    if (n == 0){
        cout << s << endl;
        return;
    }
    // generates all the possible subsets that can be created within x
    if (x >= a[n-1]){
        subsetsinx(a, n-1, s + a[n-1], x - a[n-1]);
        subsetsinx(a, n-1, s, x);
    }else{
        subsetsinx(a, n-1, s, x);
    }
}

void subsetsequaltox(vector<int> &a, int n, int s, int x){
    if (x == 0){
        cout << s << endl;
        return;
    }

    if (n == 0){
        return;
    }

    if (x >= a[n-1]){
        subsetsequaltox(a, n-1, s + a[n-1], x - a[n-1]);
        subsetsequaltox(a, n-1, s, x);
    }else{
        subsetsequaltox(a, n-1, s, x);
    } 
}

// in dp what you are doing you are actually making j sum using the i elements,
// like is it possible to make the sum j using the i elements
// what is the max sum that is possible to create using the i elements
// what is the min sum that is possible to create using the i elements
// what is the maximum value, you can get only in the j weights and i elements
// what is the min value, you would get using the all the elements, 

void gensubs(vector<int> &a, int n){
    // subsets are there until the sum of the a
    long long s = 0;
    // dp[0][0] = ;
    for (int i = 0; i < n; i++){
        s += a[i];
        // the maximum value of the subset can extend till the total sum of the array
        dp[i][0] = 1; 
    }

    for (int i = 1; i <= n; i++){
        for (int j = 1; j <= s; j++){
            if (j >= a[i-1]){
                dp[i][j] = dp[i-1][j - a[i-1]] || dp[i-1][j];
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }

    long long mn = 1e9;
    for (int i = 1; i <= s; i++){
        if (dp[n][i] != 0){
            mn = min(mn, abs(s - 2*i));
        }

    }

    cout << mn;
}


vector<int> stl(200);
vector<int> cl(200);
void putall(vector<pair<int, int>> &ac, vector<int> &p, int m){
    int st = ac[m-1].first;
    int ed = ac[m-1].second;

    for (int i = st; i <= ed; i++){
        stl[i]++;
    }

    for (int i = st; i <= ed; i++){
        cl[i] += p[m-1];
    }
}

void rmall(vector<pair<int, int>> &ac, vector<int> &p, int m){
    int st = ac[m-1].first;
    int ed = ac[m-1].second;

    for (int i = st; i <= ed; i++){
        stl[i]--;
    }

    for (int i = st; i <= ed; i++){
        cl[i] -= p[m-1];
    }
}

bool checkall(vector<pair<int, int>> &cw, vector<int> &tm){
    for (int i = 0; i < cw.size(); i++){
        for (int j = cw[i].first; j <= cw[i].second; j++){
            if (!stl[j] || tm[i] > cl[j]){
                return false;
            }
        }
    }
    return true;
}

long long mincst(vector<pair<int, int>> &ac, vector<int> &p, vector<int> &c, int m, vector<pair<int, int>> &cw, vector<int> tm){
    if (m == 0){
        if (checkall(cw, tm)){
            return 0;
        }else{
            return 1e7;
        }
    }

    putall(ac, p, m);
    int v1 = mincst(ac, p, c, m-1, cw, tm) + 1ll*c[m-1];
    rmall(ac, p, m);
    int v2 = mincst(ac, p, c, m-1, cw, tm);
    return min(v1, v2);
}

int unboundknap(vector<int> &a, vector<int> &b, int n, int w){
    if (w == 0 || n == 0){
        return 0;
    }

    if (a[n-1] <= w){
        return max(unboundknap(a, b, n, w - a[n-1]) + b[n-1], unboundknap(a, b, n-1, w));
        // if i can take an item then i will retake it 
    }else{
        // if i cannot take an item then i will leave it
        return unboundknap(a, b, n-1, w);
    }
}

int dpunbound(vector<int> &a, vector<int> &b, int n, int w){
    for (int i = 1; i <= n; i++){
        for (int j = 1; j <= w; j++){
            if (a[n-1] <= j){
                dp[i][j] = max(dp[i][j - a[i-1]] + b[i-1], dp[i-1][j]);
            }else{
                dp[i][j] = dp[i-1][j];
            }
        }
    }
}

int lcs(string &s1, string &s2, int n, int m)
{
    if (n == 0 || m == 0)
    {
        return 0;
    }
 
    if (s1[n - 1] == s2[m - 1])
    {
        return lcs(s1, s2, n - 1, m - 1) + 1;
    }
    else
    {
        return max(lcs(s1, s2, n, m - 1), lcs(s1, s2, n - 1, m));
    }
}

int lcsmemo(string &s1, string &s2, int n, int m)
{
    if (n == 0 || m == 0)
    {
        return 0;
    }
 
    if (dp[n][m])
    {
        return dp[n][m];
    }
 
    if (s1[n - 1] == s2[m - 1])
    {
        return dp[n][m] = lcsmemo(s1, s2, n - 1, m - 1) + 1;
    }
    else
    {
        return dp[n][m] = max(lcsmemo(s1, s2, n - 1, m), lcsmemo(s1, s2, n, m - 1));
    }
}

int lcsdp(string &s1, string &s2, int n, int m)
{
    // i need lcs for n and m, so i am manually going to built it
    // i will do it for all the subproblems
    for (int i = 1; i < n + 1; i++)
    {
        for (int j = 1; j < m + 1; j++)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
 
    return dp[n][m];
}

int editdist(string &s1, string &s2, int n, int m)
{
    if (n == 0 || m == 0)
    {
        return abs(n - m);
    }
 
    if (s1[n - 1] == s2[m - 1])
    {
        return editdist(s1, s2, n - 1, m - 1);
    }
    else
    {
        return min(editdist(s1, s2, n - 1, m) + 1, min(editdist(s1, s2, n, m - 1) + 1, editdist(s1, s2, n - 1, m - 1) + 1));
    }
}

int editdistmem(string &s1, string &s2, int n, int m){
    if (n == 0 || m == 0){
        return abs(n - m);
    }
 
    if (dp[n][m] != -1){
        return dp[n][m];
    }
 
    if (s1[n-1] == s2[m-1]){
        return dp[n][m] = editdistmem(s1, s2, n-1, m-1);
    }else{
        return dp[n][m] = min(editdistmem(s1, s2, n-1, m)+1, min(editdistmem(s1, s2, n, m-1) + 1, editdistmem(s1, s2, n-1, m-1)+1));
    }
}

int editdp(string &s1, string &s2, int n, int m){
    for (int i = 1; i <= n; i++){
        dp[i][0] = i;
    }
    for (int j = 1; j <= m; j++){
        dp[0][j] = j;
    }
 
    for (int i = 1; i <= n; i++){
        for (int j = 1; j <= m; j++){
            if (s1[i-1] == s2[j-1]){
                dp[i][j] = dp[i-1][j-1];
            }else{
                dp[i][j] = min(dp[i-1][j] + 1, min(dp[i][j-1] + 1, dp[i-1][j-1] + 1));
            }
        }
    }
 
    return dp[n][m];
}


int main(){



    // vector<pair<int, int>> cw(n);
    // vector<int> tm(n);
    // for (int i = 0; i < n; i++){
    //     cin >> cw[i].first >> cw[i].second >> tm[i];
    // }

    // vector<pair<int, int>> ac(m);
    // vector<int> p(m);
    // vector<int> c(m);
    // for (int i = 0; i < m; i++){
    //     cin >> ac[i].first >> ac[i].second >> p[i] >> c[i];
    // }

    // cout << mincst(ac, p, c, m, cw, tm);
    // cout << endl;
    // dpminsubdiff(a, n);
    // cout << dpsubsum(a, n, 10) << endl; 
    // dpsub(wt, n, w);
    // cout << minsubdiff2(a, n, 0, 22) << endl;
    // cout << minsubdiff(a, n, 0, 0) << endl;
    // cout << minsubdiff3(a, n, 0, 22 ) << endl;
    // dpminsubdiff(a, n);
    // cout << targetsum(a, n, 1) << endl;    
    // for (int i = 0; i < 12; i++){
    //     for (int j = 0; j < 12; j++){
    //         cout << t[i][j] << " ";
    //     }
    //     cout << endl;
    // }

    return 0;
}