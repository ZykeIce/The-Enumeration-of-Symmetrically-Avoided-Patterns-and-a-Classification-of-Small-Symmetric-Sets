#include <bits/stdc++.h>
using namespace std;

//----------------This part is just for faster output-----------------
const int BUF_SZ = 1 << 23; // ~8MB output buffer
static char buf[BUF_SZ];
static int pos = 0;

inline void flush_out() {
    fwrite(buf, 1, pos, stdout);
    pos = 0;
}
inline void write_char(char c) {
    if (pos == BUF_SZ) flush_out();
    buf[pos++] = c;
}
inline void write_int(int x) {
    static char num_buf[20];
    int len = 0;
    if (x < 0) { write_char('-'); x = -x; }
    do {
        num_buf[len++] = '0' + (x % 10);
        x /= 10;
    } while (x);
    while (len--) write_char(num_buf[len]);
    write_char(' ');
}
//------------------------------------------------------------------


// globals for general n
int n, NN; // NN is the current number of sets to check
int Nperm;
vector<int> patternMask;
vector<int> descentMask;
vector<vector<int>> run_groups;

// Step A: generate all 24 S4 patterns
vector<array<int, 4>> S4_patterns;
unordered_map<string, int> S4_index;

void init_S4(){
    array<int, 4> a = {1, 2, 3, 4};
    int c = -1;
    do {
        c++;
        string key;
        for(int x:a) key.push_back(char('0' + x));
        S4_index[key] = c;
        S4_patterns.push_back(a);
    } while(next_permutation(a.begin(), a.end()));
}

inline int which4(const array<int, 4> &sub){
    array<int, 4> r = sub;
    sort(r.begin(), r.end());
    vector<int> mpv(n+1);
    for(int i = 0; i < 4;i++) mpv[r[i]] = i + 1;
    string key;
    key.reserve(4);
    for(int x : sub) key.push_back(char('0' + mpv[x]));
    return S4_index[key];
}

// Step B: build run_groups for I : {1..n-1}
void build_run_groups() {
    int MI = 1 << (n - 1);
    unordered_map<string, int> seen;
    run_groups.clear();
    run_groups.reserve(MI);

    for(int I = 0; I < MI; ++I){
        vector<int> runs;
        int run_len = 0;

        // Compute run lengths
        for(int i = 0; i < n - 1; ++i){
            if(I & (1 << i)) {
                run_len++;
            }else if (run_len > 0){
                runs.push_back(run_len);
                run_len = 0;
            }
        }
        if(run_len > 0) runs.push_back(run_len);

        // Sort run lengths to form a canonical key
        sort(runs.begin(), runs.end(), greater<int>());
        string key;
        for(int r : runs){
            key += to_string(r) + ",";
        }

        int group_id;
        if(!seen.count(key)){
            group_id = run_groups.size();
            seen[key] = group_id;
            run_groups.emplace_back();
        }else{
            group_id = seen[key];
        }
        run_groups[group_id].push_back(I);
    }
}

// Step C: precompute all n-permutations' masks
void gen_Sn(){
    Nperm = 1;
    for(int i = 2;i <= n; i++) Nperm *= i;
    patternMask.assign(Nperm, 0);
    descentMask.assign(Nperm, 0);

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
            pm |= 1 << which4(sub); //pm will now contain that pattern
        }
        patternMask[idx] = pm;

        // descentMask
        int dm = 0;
        for(int i = 0; i + 1 < n; i++){
            if(perm[i] > perm[i+1]) dm |= 1<<i;
        }
        descentMask[idx++] = dm;

    }while(next_permutation(perm.begin(), perm.end())); // loop over all permutation size n
}

// The main program here
void solve(){
    vector<char> keep(Nperm);
    int MI = 1 << (n - 1);
    vector<int> H(MI);
    vector<int> good;
    good.reserve(NN);

    for(int t = 0; t < NN; t++){
        int forbid; // the set of pattern
        cin >> forbid;
        // build avoidance indicator
        for(int j = 0; j < Nperm; j++){
            keep[j] = ((patternMask[j] & forbid) == 0); // true if patternMask has no common element with the set of patterns
        }
        // compute H[I]
        fill(H.begin(), H.end(), 0);
        for(int j = 0;j < Nperm; j++){
            if(!keep[j]) continue;
            int dm = descentMask[j];
            int sub = dm;
            do{
                H[sub]++;
                sub = (sub-1) & dm;
            }while(sub != dm); // iterate over subset of descent mask
        }
        // check each run_group
        bool sym = true;
        for(auto &grp : run_groups){
            int ref = H[grp[0]];
            for(int k = 1; k < (int)grp.size(); k++){
                if(H[grp[k]] != ref){
                    sym = false;
                    break;
                }
            }
            if(!sym) break;
        }
        if(sym) good.push_back(forbid);
    }

    // output
    write_int((int)good.size());
    write_char('\n');
    for(auto m : good){
        write_int((int)m);
    }
    write_char('\n');
    flush_out();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // preserve your files
    freopen("in4.inp", "r", stdin);
    freopen("in5.inp", "w", stdout);

    // read n and NN
    n = 5;
    cin >> NN;

    // init and compute
    init_S4();
    build_run_groups();
    gen_Sn();

    solve();
    return 0;
}
