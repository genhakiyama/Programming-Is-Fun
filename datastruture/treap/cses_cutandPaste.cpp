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

ll seed = chrono::steady_clock::now().time_since_epoch().count();
mt19937 rng(seed);

struct Node{
  char val;
  unsigned int weight;
  int size;
  Node *left , *right;

  Node(char c) : val(c) , weight(rng()) , size(1) , left(NULL) , right(NULL) {}; 
} *root;

inline int size(Node *treap) { return treap ? treap->size : 0; }

void split(Node *treap , Node *&left , Node *&right , int val){
  if (!treap) return void(left = right = NULL);

  if (size(treap->left) < val) {
    split(treap->right , treap->right , right , val - size(treap->left) - 1);
    left = treap;
  } else {
    split(treap->left , left , treap->left , val);
    right = treap;
  }

  treap->size = 1 + size(treap->left) + size(treap->right);
}

void merge(Node *&treap , Node *left , Node *right){
  if (left == NULL) return void(treap = right);
  if (right == NULL) return void(treap = left);

  if (left->weight < right->weight) {
    merge(left->right , left->right , right);
    treap = left;
  }
  else{
      merge(right->left , left , right->left);
      treap = right;
  }
  treap->size = 1 + size(treap->left) + size(treap->right);
}

ostream &operator << (ostream &os , Node *root){
  if (!root) return os;
  os << root->left;
  os << root->val;
  os << root->right;
  return os;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0) ; cout.tie(0) ;

    if (fopen("main.inp","r")){
        freopen("main.inp","r",stdin);
        freopen("main.out","w",stdout);
    }
    
    int n , q;
    cin >> n >> q;
    string s ; cin >> s;
    
    for(int i = 0; i < n; ++i) {
      merge(root , root , new Node(s[i]));
    }

    while(q--){
      int l , r; cin >> l >> r;
      Node *a , *b , *c , *d;
      split(root , a , b ,l - 1);
      split(b , c , d , r - l + 1);

      merge(root , a , d);
      merge(root , root , c);
    }
    cout << root ;
}
