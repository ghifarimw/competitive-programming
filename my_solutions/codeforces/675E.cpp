#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,2> pii;
map<int,vector<int>> vv;
ll tree[400005];
ll dp[100005];
ll val[100005];
ll mxr[100005];
ll n;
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
    tree[v] = max(tree[2*v],tree[2*v+1]);
}
int qr(int v, int tl, int tr, int l, int r) {
    if (l > r) return 0;
    if (tl == l && tr == r) {
        return tree[v];
    }
    int tm = (tl+tr)/2;
    return max(qr(2*v,tl,tm,l,min(r,tm)),qr(2*v+1,tm+1,tr,max(tm+1,l),r));
}
int idxqr(int l, int r) {
    int vx = qr(1,0,n-1,l,r);
    return *lower_bound(vv[vx].begin(),vv[vx].end(),l);
}
void solve() {
    cin >> n;
    for (int i = 0; i < n-1;i++) {
        int x; cin >> x; x--;
        vv[x].push_back(i);
        upt(1,0,n-1,i,x);
        val[i] = x;
    }
    vv[0].push_back(n-1);
    ll ans = 0;
    for (ll i = n-2; i>=0;i--) {
        dp[i] = val[i] - i;
        int idx = idxqr(i+1,val[i]);
        if (val[idx]>val[i]) {
            dp[i] += dp[idx] - (val[i]-idx) + (mxr[idx]-val[i]);
        }
        ans += dp[i];
        mxr[i] = max(mxr[idx],val[i]);
    }
    cout << ans << endl;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll t = 1;
    //cin >> t;
    while (t-- ) {
        solve();
    }
}