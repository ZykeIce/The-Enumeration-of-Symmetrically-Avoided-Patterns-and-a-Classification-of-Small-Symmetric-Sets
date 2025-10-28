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

inline int which4(const array<int, 4> &sub){
    array<int, 4> r = sub;
    sort(r.begin(), r.end());
    vector<int> mpv(n+1);
    for(int i = 0; i < 4; i++) mpv[r[i]] = i+1;
    string key;
    key.reserve(4);
    for(int x : sub) key.push_back(char('0' + mpv[x]));
    return S4_index[key];
}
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
    }while(next_permutation(perm.begin(), perm.end()));
}

// suffix 0 or 1 denotes the n (0 = m+0, 1 = m+1)
vector<vector<int>> g0, g1; // the knuth equivalent graph
map<int, vector<int>> ntp0, ntp1; //number to perm
map<vector<int>, int> ptn0, ptn1; //perm to number
vector<vector<int>> exclude;
void prepnodes(){
    vector<int> perm(n+1);
    iota(perm.begin(), perm.end(), 1);
    int idx = 0;
    do{
        ntp1[idx] = perm;
        ptn1[perm] = idx;
        idx++;
    }while(next_permutation(perm.begin(), perm.end()));
    perm.clear();
    perm.resize(n);
    iota(perm.begin(), perm.end(), 1);
    idx = 0;
    exclude.resize(Nperm);
    do{
        ntp0[idx] = perm;
        ptn0[perm] = idx;
        for(int i = 0; i <= n; i++){
            for(int c = 1; c <= n+1; c++){
                vector<int> t;
                for(int j = 0; j < i; j++){
                    t.push_back(perm[j] >= c ? perm[j]+1 : perm[j]);
                }
                t.push_back(c);
                for(int j = i; j < n; j++){
                    t.push_back(perm[j] >= c ? perm[j]+1 : perm[j]);
                }
                exclude[idx].push_back(ptn1[t]);
            }
        }

        idx++;
    }while(next_permutation(perm.begin(), perm.end()));

}
bool knuth_move(int a, int c, int b){
    return (a < b && b < c) || (c < b && b < a);
}
vector<int> head0, head1, sz0, sz1; //the representative of a component and size
void graph(){ // build the graph
    prepnodes();
    g0.resize(Nperm);
    g1.resize(Nperm1);
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    int idx = 0;
    do{
        for(int i = 0; i < n-1; i++){
            if(i != 0){
                if(knuth_move(perm[i], perm[i+1], perm[i-1])){
                    swap(perm[i], perm[i+1]);
                    int v = ptn0[perm];
                    g0[idx].push_back(v);
                    swap(perm[i], perm[i+1]);
                    continue;
                }
            }
            if(i != n-2){
                if(knuth_move(perm[i], perm[i+1], perm[i+2])){
                    swap(perm[i], perm[i+1]);
                    int v = ptn0[perm];
                    g0[idx].push_back(v);
                    swap(perm[i], perm[i+1]);
                    continue;
                }
            }
        }
        idx++;
    }while(next_permutation(perm.begin(), perm.end()));
    perm.clear();
    perm.resize(n+1);
    iota(perm.begin(), perm.end(), 1);
    idx = 0;
    do{
        for(int i = 0; i < n; i++){
            if(i != 0){
                if(knuth_move(perm[i], perm[i+1], perm[i-1])){
                    swap(perm[i], perm[i+1]);
                    int v = ptn0[perm];
                    g1[idx].push_back(v);
                    swap(perm[i], perm[i+1]);
                    continue;
                }
            }
            if(i != n-1){
                if(knuth_move(perm[i], perm[i+1], perm[i+2])){
                    swap(perm[i], perm[i+1]);
                    int v = ptn0[perm];
                    g1[idx].push_back(v);
                    swap(perm[i], perm[i+1]);
                    continue;
                }
            }
        }
        idx++;
    }while(next_permutation(perm.begin(), perm.end()));

    head0.resize(Nperm);
    head1.resize(Nperm1);
    sz0.resize(Nperm, 0);
    sz1.resize(Nperm1, 0);
    vector<bool> vis(Nperm, 0);
    int h;
    auto dfs0 = [&](auto dfs0, int u) -> void{
        vis[u] = true;
        head0[u] = h;
        sz0[h]++;
        for(int v : g0[u]){
            if(vis[v]) continue;
            dfs0(dfs0, v);
        }
    };
    for(int i = 0; i < Nperm; i++){
        if(vis[i]) continue;
        h = i;
        dfs0(dfs0, i);
    }
    vis.clear();
    vis.resize(Nperm1, 0);
    auto dfs1 = [&](auto dfs1, int u) -> void{
        vis[u] = true;
        head1[u] = h;
        sz1[h]++;
        for(int v : g1[u]){
            if(vis[v]) continue;
            dfs1(dfs1, v);
        }
    };
    for(int i = 0; i < Nperm1; i++){
        if(vis[i]) continue;
        h = i;
        dfs1(dfs1, i);
    }
}
vector<short> keep; // the new set that for each element in the set, it contains at least a pattern in pi
//we apply lemma 4.10 to this new set
//the condition is simply coverage of whole components
bool lemma410(){
    //n = m
    vector<int> cur0(Nperm, 0);
    for(int i = 0; i < Nperm; i++){
        if(!keep[i]) continue;
        cur0[head0[i]]++;
    }
    for(int i = 0; i < Nperm; i++){
        if(cur0[head0[i]] == 0) continue;
        if(cur0[head0[i]] != sz0[head0[i]]){
            return false;
        }
    }
    //n = m+1
    vector<int> keep1(Nperm1, 1), cur1(Nperm1, 0);
    for(int i = 0; i < Nperm; i++){
        if(!keep[i]) continue;
        for(int j : exclude[i]){
            keep1[j] = 0;
        }
    }
    for(int i = 0; i < Nperm1; i++){
        if(!keep1[i]) continue;
        cur1[head1[i]]++;
    }
    for(int i = 0; i < Nperm1; i++){
        if(cur1[head1[i]] == 0) continue;
        if(cur1[head1[i]] != sz1[head1[i]]){

            return false;
        }
    }
    return true;
}
//main program here
void solve(){
    int m;
    cin >> m;
    vector<int> a(m+1);
    for(int i = 1; i <= m; i++){
        cin >> a[i];
    }
    keep.resize(Nperm, 0);
    vector<int> ans;
    for(int i = 1; i <= m; i++){
        for(int j = 0; j < Nperm; j++){
            keep[j] = ((patternMask[j] & a[i]) > 0);
        }
        if(!lemma410()){
            ans.push_back(a[i]);
        }
    }
    cout << ans.size() << "\n";
    for(int i : ans){
        cout << i << "\n";
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("lm7.inp", "r", stdin);
    freopen("lm8.inp", "w", stdout);
    n = 7;
    init_S4();
    gen_Sn();
    graph();
    solve();
}
