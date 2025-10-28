#include <iostream>
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll maxn = 2*1e5+5, INF = 4e18+9;
// globals for general n
int n, NN;
int Nperm, Nperm1;
vector<int> patternMask;

// Step A: generate all 24 S4 patterns
vector<array<int, 4>> S4_patterns;
unordered_map<string, int> S4_index;
vector<array<int, 4>> to_s4;
void init_S4(){
    array<int, 4> a = {1, 2, 3, 4};
    int c = -1;
    do{
        c++;
        string key;
        for(int x : a) key.push_back(char('0' + x));
        S4_index[key] = c;
        S4_patterns.push_back(a);
        to_s4.push_back(a);
    }while(next_permutation(a.begin(), a.end()));
}

inline int which4(const array<int, 4>& sub){
    array<int, 4> r = sub;
    sort(r.begin(), r.end());
    vector<int> mpv(n+1);
    for(int i= 0; i < 4; i++) mpv[r[i]] = i+1;
    string key;
    key.reserve(4);
    for(int x : sub) key.push_back(char('0' + mpv[x]));
    return S4_index[key];
}
vector<vector<int>> to_perm;
void gen_Sn(){
    Nperm = 1;
    for(int i=2;i<=n;i++) Nperm *= i;
    Nperm1 = Nperm*(n+1);
    patternMask.assign(Nperm, 0);
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    int idx = 0;
    do{
        // patternMask: check all 4-subsets
        int pm = 0;
        for(int i = 0; i < n-3; i++)
        for(int j = i+1; j < n-2; j++)
        for(int k = j+1; k < n-1; k++)
        for(int l = k+1; l < n; l++){
            array<int, 4> sub = {perm[i], perm[j], perm[k], perm[l]};
            pm |= 1u << which4(sub);
        }
        patternMask[idx] = pm;
        idx++;
        to_perm.push_back(perm);
    }while(next_permutation(perm.begin(), perm.end()));
}
vector<int> keep;
void solve(){
    int m;
    cin >> m;
    vector<int> a(m+1);
    for(int i = 1; i <= m; i++){
        cin >> a[i];
    }
    keep.resize(Nperm, 0);
    map<vector<int>, vector<int>> mp;
    for(int i = 1; i <= m; i++){
        for(int j = 0; j < Nperm; j++){
            keep[j] = ((patternMask[j] & a[i]) == 0);
        }
        mp[keep].push_back(a[i]);
    }
    cout << mp.size() << "\n";
    for(auto it : mp){
        cout << "avoidance set : \n";
        int cnt = 0;
        cout << "number of element : ";
        for(int i = 0; i < Nperm; i++){
            if(it.first[i]){
                cnt++;
            }
        }
        cout << cnt << "\n";
        for(int i = 0; i < Nperm; i++){
            if(it.first[i]){
                for(int j : to_perm[i]){
                    cout << j << " ";
                }
                cout << "\n";
            }
        }
        {
        int mn = (1<<24)-1;
        int mask;
        for(int i : it.second){
            if(__builtin_popcount(mn) > __builtin_popcount(i)){
                mn = i;
            }
        }
        mask = mn;
        cout << "number of element in group : ";
        cout << it.second.size() << "\n";
        cout << "smallest representative size : ";
        cnt = 0;
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                cnt++;
            }
        }
        cout << cnt << "\n";
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                for(int j : to_s4[i]){
                    cout << j << " ";
                }
                cout << "\n";
            }
        }
        }
        {
        int mx = 0;
        int mask;
        for(int i : it.second){
            if(__builtin_popcount(mx) < __builtin_popcount(i)){
                mx = i;
            }
        }
        mask = mx;
        cout << "largest representative size : ";
        cnt = 0;
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                cnt++;
            }
        }
        cout << cnt << "\n";
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                for(int j : to_s4[i]){
                    cout << j << " ";
                }
                cout << "\n";
            }
        }
        cout << "\n";
        }
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("rc.txt", "r", stdin);
    freopen("gr_checked_sym_form.txt", "w", stdout);
    n = 9;
    init_S4();
    gen_Sn();
    solve();
}
