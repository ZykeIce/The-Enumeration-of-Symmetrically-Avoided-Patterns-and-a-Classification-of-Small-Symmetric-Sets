#include <bits/stdc++.h>
using namespace std;

const int N = 1<<24;
vector<int> P[24];
void gen_S4(){
    vector<int> a = {1, 2, 3, 4};
    int n = -1;
    do{
        n++;
        P[n] = a;
    }while(next_permutation(a.begin(), a.end()));
}
void solve(){
    int n;
    cin >> n;
    vector<int> d(N+1, 0);
    for(int i = 1; i <= n; i++){
        int mask;
        cin >> mask;
        d[mask] = 1;
    }
    int m;
    cin >> m;
    for(int i = 1; i <= m; i++){
        int mask;
        cin >> mask;
        d[mask]--;
    }
    cout << n - m << "\n";
    for(int i = 0; i < N; i++){
        if(d[i] == 0) continue;
        int mask = i;;
        int cnt = 0;
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                cnt++;
            }
        }
        cout << cnt << "\n";
        for(int i = 0; i < 24; i++){
            if(mask&(1<<i)){
                for(int j : P[i]){
                    cout << j << " ";
                }
                cout << "\n";
            }
        }
        cout << "\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // preserve your files
    freopen("symmetrically_avoided_exclude.txt  ", "r", stdin);
    freopen("symmetrically_avoided.txt", "w", stdout);
    gen_S4();
    solve();
    return 0;
}
