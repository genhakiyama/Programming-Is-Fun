hile(q--){
            int t , l , r; cin >> t >> l >> r;
            if (t == 1) treap.reverse(l , r);
            else cout << treap.root->sum << '\n';
        }