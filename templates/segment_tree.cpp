#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int tree[200005]

void upt(int v, int tl, int tr, int idx, int vl) {
    if (tl == tr) {
        tree[v] = vl;
        return;
    }
    ll tm = (tl+tr)/2;
    if (idx <= tm) {
        upt(2*v,tl,tm,idx,vl);
    } else {
        upt(2*v+1,tm+1,tr,idx,vl);
    }
    tree[v] = max(tree[2*v],tree[2*v+1]); // replace max with combine func
}
int qr(int v, int tl, int tr, int l, int r) {
    if (l > r) return 0;
    if (tl == l && tr == r) {
        return tree[v];
    }
    int tm = (tl+tr)/2;
    return max(qr(2*v,tl,tm,l,min(r,tm)),qr(2*v+1,tm+1,tr,max(tm+1,l),r)); // same thing
}