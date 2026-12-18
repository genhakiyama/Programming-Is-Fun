#include<bits/stdc++.h>
using namespace std;

#define ll long long 
#define MASK(x) ((ll)(1)<<(x))
#define BIT(mask , x) (((mask)>>(x))&(1))
#define sz(x) (int)(x).size()

template<class T1, class T2>
    bool maximize(T1 &x , T2 y){
        if (x < y) return x = y , true;
        return false;
    }
template<class T1, class T2>    
    bool minimize(T1 &x , T2 y){
        if (x > y) return x = y , true;
        return false;
    }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0) ; cout.tie(0) ;

    if (fopen("main.inp","r")){
        freopen("main.inp","r",stdin);
        freopen("main.out","w",stdout);
    }

    int test; cin >> test;

    auto solve = [&]() -> void {
        int n; cin >> n;
        vector<int> arr(n * 2 + 1);
        vector<int> l(n + 1 , -1) , r(n + 1 , -1);
        for(int i = 1; i <= n * 2; ++i) {
            cin >> arr[i];
            l[arr[i]] = (l[arr[i]] == -1 ? i : l[arr[i]]);
            r[arr[i]] = (l[arr[i]] != -1 ? i : l[arr[i]]);
        }
        vector<ll>f(n * 2 + 1 , 0);
        for(int i = 1; i <= n * 2; ++i){
            int lef = l[arr[i]] , rig = r[arr[i]];
            
            maximize(f[i] , f[i - 1] + 1);
            if (rig == i) maximize(f[i] , f[lef - 1] + (ll)(rig - lef + 1) * (rig - lef + 1));
            
        }
        cout << f[n * 2] << '\n';
    };

    while(test--) solve();
}