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

int seed = chrono::steady_clock::now().time_since_epoch().count();
mt19937 rng(seed);

struct Node{
    Node *lef , *rig;
    ll x , sum;
    int weight , size = 0;
    bool rev = false;

    Node(ll x) : weight(rng()) , lef(nullptr) , rig(nullptr) , x(x) , rev(false) , size(1) , sum(x) {};
};

inline int size(Node *treap) { return (treap ? treap->size : 0); }
inline ll sum(Node *treap) { return (treap ? treap->sum : 0); }

struct Treap{
    Node *root;
    explicit Treap() {
        root = nullptr;
    }

    static void push(Node *treap){
        if (!treap) return;
        if (treap->rev) {
            treap->rev = false;
            swap(treap->lef , treap->rig);
            if (treap->lef) treap->lef->rev ^= true;
            if (treap->rig) treap->rig->rev ^= true;
        }
        return;
    }

    void split(Node *treap , Node *&left , Node *&right , int val){
        if (!treap) return void(left = right = nullptr); 
        push(treap);
        if (size(treap->lef) < val) {
            split(treap->rig , treap->rig , right , val - size(treap->lef) - 1);
            left = treap;
        }
        else {
            split(treap->lef , left , treap->lef , val);
            right = treap;
        }
        treap->size = 1 + size(treap->lef) + size(treap->rig);
        treap->sum = treap->x + sum(treap->lef) + sum(treap->rig);   
    }

    void merge(Node *&treap , Node *lef , Node  *rig) {
        push(lef) , push(rig);
        if (lef == NULL) return void(treap = rig);
        if (rig == NULL) return void(treap = lef);
        if (lef->weight < rig->weight) {
            merge(lef->rig , lef->rig , rig);
            treap = lef;
        }
        else {
            merge(rig->lef , lef , rig->lef);
            treap = rig;
        }
        treap->size = 1 + size(treap->lef) + size(treap->rig);
        treap->sum = treap->x + sum(treap->lef) + sum(treap->rig);
    }

    void reverse(int l , int r){
        Node *a , *b , *c , *d;
        split(root , a , b , l - 1);
        split(b , c , d , r - l + 1);
        c->rev = true;
        merge(root , a , c);
        merge(root , root , d);
        return;
    }

    ll get(int l, int r){
        Node *a , *b , *c , *d;
        split(root , a , b , l - 1);
        split(b , c , d , r - l + 1);
        ll ans = c->sum;
        merge(root , a , c);
        merge(root , root , d);
        return ans;
    }
};



int main(){
    ios::sync_with_stdio(false);
    cin.tie(0) ; cout.tie(0) ;

    if (fopen("main.inp","r")){
        freopen("main.inp","r",stdin);
        freopen("main.out","w",stdout);
    }

    int test = 1;

    auto solve = [&]() -> void {
        int n , q ;
        cin >> n >> q;

        vector<int> x(n + 1 , 0);
        for(int i = 1; i <= n; ++i) cin >> x[i];
        Treap treap;

        for(int i = 1; i <= n; ++i) treap.merge(treap.root , treap.root , new Node(x[i]));

        while(q--){
            int t , l , r; cin >> t >> l >> r;
            if (t == 1) treap.reverse(l , r);
            else cout << treap.get(l , r) << '\n';
        }
    };

    while (test--) solve();
    return 0;
}