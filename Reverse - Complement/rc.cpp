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

void init_S4(){
    array<int, 4> a = {1, 2, 3, 4};
    int c = -1;
    do{
        c++;
        string key;
        for(int x : a) key.push_back(char('0' + x));
        S4_index[key] = c;
        S4_patterns.push_back(a);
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
vector<int> keep;
void solve(){
    int m;
    cin >> m;
    vector<int> a(m+1);
    for(int i = 1; i <= m; i++){
        cin >> a[i];
    }
    auto rev = [&](int x) -> int{
        int res = 0;
        for(int i = 0; i < 24; i++){
            if(x&(1<<i)){
                auto t = S4_patterns[i];
                reverse(t.begin(), t.end());
                int b = which4(t);
                res += (1<<b);
            }
        }
        return res;
    };
    auto comp = [&](int x) -> int{
        int res = 0;
        for(int i = 0; i < 24; i++){
            if(x&(1<<i)){
                auto t = S4_patterns[i];
                for(int &i : t){
                    i = 5-i;
                }
                int b = which4(t);
                res += (1<<b);
            }
        }
        return res;
    };
    map<int, int> mp;
    vector<int> ans;
    for(int i = 1; i <= m; i++){
        int x = a[i];
        if(mp[rev(x)] || mp[comp(x)] || mp[rev(comp(x))] || mp[comp(rev(x))]){
            continue;
        }
        mp[x] = 1;
        ans.push_back(x);
    }
    cout << ans.size() << "\n";
    for(int i : ans){
        cout << i << "\n";
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("lm9.inp", "r", stdin);
    freopen("rc.txt", "w", stdout);
    n = 4;
    init_S4();
    solve();
}
