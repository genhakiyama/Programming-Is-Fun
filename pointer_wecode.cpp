
#include <iostream>
using namespace std;

void inputArray(int *&a , int &n){
    cin >> n;
    a = new int[n];
    for(int i = 0; i < n; ++i){
        cin >> *(a + i);
    }

    return;
}

void findElements(int *&a , int n, int m){
    cin >> m;
    while(m--){
        int x; cin >> x;
        bool flag = true;
        for(int i = 0; i < n; ++i){
            if (*(a + i) == x){
                cout << i << '\n';
                flag = false;
                break;
            }
        }
        if (flag) cout << "-1\n";
    }
}

int main()
{
    int n,m;
    int *a=NULL;
    inputArray(a,n);
    findElements(a,n,m);

    return 0;
}
