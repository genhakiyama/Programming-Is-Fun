#include<bits/stdc++.h>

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

struct Suffix_Array{
    int n = 0;

    std::vector<int> sa;
    std::vector<int> rnk;
    std::vector<int> height;

    explicit Suffix_Array(std::string_view s) { build(s); }

    void build(std::string_view s){
        n = static_cast<int>(s.size());
        sa.assign(n+1,0) , 
        rnk.assign(n+1,0);
        height.assign(n+1,0);

        if (n==0) return;
        if (n==1){
            sa[1] = rnk[1] = 1;
            return;
        }

        int m = 256;

        std::vector<int>oldrnk(2 * n + 5 , 0);
        std::vector<int>id(n+1,0);
        std::vector<int> px(n+1,0); //... temp rank - 
        std::vector<int> cnt(std::max(m,n) + 1 , 0);

        for(int i = 1; i <= n; ++i) {
            rnk[i] = static_cast<unsigned char>(s[i - 1]) + 1; 
            ++cnt[rnk[i]];
        }

        for(int i = 1; i <= m; ++i) cnt[i] += cnt[i - 1];
        for(int i = n; i >= 1; --i) sa[cnt[rnk[i]]--] = i;

        auto cmp = [&](int a ,  int b , int w) -> bool{
            return oldrnk[a] == oldrnk[b] && oldrnk[a + w] == oldrnk[b + w];
        };

        for(int w = 1 , p = 0; w < n; w <<= 1 , m = p){
            p = 0;
            for(int i = n - w + 1; i <= n; ++i) id[++p] = i;
            for(int i = 1; i <= n; ++i){
                if (sa[i] > w) id[++p] = sa[i] - w;
            }

            std::fill(cnt.begin(),cnt.begin() + m + 1,0);
            for(int i = 1; i <= n; ++i){
                px[i] = rnk[id[i]];
                ++cnt[px[i]];
            }

            for(int i = 1; i <= m; ++i) cnt[i] += cnt[i - 1];
            for(int i = n; i >= 1; --i) sa[cnt[px[i]]--] = id[i];
            
            std::copy(rnk.begin() + 1 , rnk.begin() + n + 1 , oldrnk.begin() + 1);

            p = 0;
            for(int i = 1; i <= n; ++i){
                rnk[sa[i]] = (i > 1 && cmp(sa[i] , sa[i - 1] , w) ? p : ++p);
            }

            if (p==n) break;
        }

        for(int i = 1 , k = 0; i <= n; ++i){
            if (rnk[i] == 1){
                k = 0;
                continue;
            }

            if (k > 0) --k;
            int j = sa[rnk[i] - 1];
            while (i + k <= n && j + k <= n && s[i + k - 1] == s[j + k - 1]) ++k;
            height[rnk[i]] = k;
        }

        return;
    }
};

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0) ; std::cout.tie(0) ;

    if (fopen("main.inp","r")){
        freopen("main.inp","r",stdin);
        freopen("main.out","w",stdout);
    }

    std::string s; 
    std::cin >> s;

    Suffix_Array SA(s);

    ll ans = (ll)(sz(s)) * ((sz(s)+1))/2;
    for(int i = 2; i <= sz(s); ++i) ans -= SA.height[i];
    std::cout << ans;
}