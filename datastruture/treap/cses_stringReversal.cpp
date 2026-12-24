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
    Node *left , *right;
    int size , weight;
    char val;
    bool rev = false;

    Node(char c) : val(c) , size(1) , weight(rng()) , rev(false) , left(nullptr) , right(nullptr) {};
} *root;

inline int size(Node *treap) {
    return treap ? treap->size : 0;
}

struct Treap{
    Node *root;
    explicit Treap() {root = nullptr;}

    static void push(Node *treap) {
        if (!treap) return;
        if (treap->rev) {
            treap->rev = false;
            swap(treap->left , treap->right);
            if (treap->left) treap->left->rev ^= true;
            if (treap->right) treap->right->rev ^= true;
        }
        return;
    }

    inline void split(Node *treap , Node *&left , Node *&right , int val){
        if (!treap) return void(left = right = nullptr);    
        push(treap);

        if (size(treap->left) < val){
            split(treap->right , treap->right , right , val - size(treap->left) - 1);
            left = treap;
        }
        else {
            split(treap->left , left , treap->left , val);
            right = treap;
        }

        treap->size = 1 + size(treap->left) + size(treap->right);
    }

    inline void merge(Node *&treap , Node *left , Node *right){
        push(left) , push(right);
        if (left == NULL) return void(treap = right);
        if (right == NULL) return void(treap = left);

        if (left->weight < right->weight) {
            merge(left->right , left->right , right);
            treap = left;
        }
        else {
            merge(right->left , left , right->left);
            treap = right;
        }

        treap->size = 1 + size(treap->left) + size(treap->right);
    } 

    void Reverse(int l , int r){
        Node *a , *b , *c , *d;
        split(root , a , b , l - 1);
        split(b , c , d , r - l + 1);
        c->rev = true;
        merge(root , a , c);
        merge(root , root , d);
        return;
    }

    static void print(ostream &os , Node *n){
        if (!n) return;
        push(n);
        print(os , n->left);
        os << n->val;
        print(os , n->right);
    }

    friend ostream &operator << (ostream &os , const Treap& t){
        print(os , t.root);
        return os;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0) ; cout.tie(0) ;

    if (fopen("main.inp","r")){
        freopen("main.inp","r",stdin);
        freopen("main.out","w",stdout);
    }

    int n , q; 
    cin >> n >> q;
    string s; cin >> s;

    Treap treap;

    for(char c : s) treap.merge(treap.root , treap.root , new Node(c));
    while(q--){
        int l , r; cin >> l >> r;
        treap.Reverse(l , r);
    }
    cout << treap;
}