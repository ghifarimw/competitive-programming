#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2")
using namespace std;
typedef long long ll;
typedef array<ll,3> pii;
ll tree[2000040][3];
ll vv[500005][3];
ll idxm = 0;
void upt_(ll v, ll tl, ll tr, ll idxc, ll val, ll a) {
    if (tl == tr) {
        tree[v][a] = val; 
        vv[idxc][a] = val;
        return;
    }
    ll tm = (tl+tr)/2;
    if (idxc <= tm) {
        upt_(2*v,tl,tm,idxc,val,a);
    } else {
        upt_(2*v+1,tm+1,tr,idxc,val,a);
    }
    tree[v][a] = max(tree[2*v][a],tree[2*v+1][a]);
}
ll qr_(ll v, ll tl, ll tr, ll l, ll r, ll a) {
    if (l > r) return -1e18;
    if (tl == l && tr == r) {
        return tree[v][a];
    }
    ll tm = (tl+tr)/2;
    return max(qr_(2*v,tl,tm,l,min(tm,r),a),qr_(2*v+1,tm+1,tr,max(tm+1,l),r,a));
}
ll qr(ll l, ll r, ll a) {return qr_(1,0,idxm,l,r,a);}
void upt(ll idxc, ll val, ll a) {upt_(1,0,idxm,idxc,val,a);}

void solve() {
    ll n; cin >> n;
    vector<ll> a,pref;
    pref.push_back(0);
    set<ll> cc; cc.insert(0);
    map<ll,ll> mp;
    for (ll i = 0; i < n;i++) {
        ll x; cin >> x; a.push_back(x);
        pref.push_back(pref[pref.size()-1]+x);
        cc.insert(pref[pref.size()-1]);
    }
    ll idx = 0;
    idxm = cc.size()-1;
    for (auto i : cc) {
        mp[i] = idx;
        upt(idx,-1e18,0);
        upt(idx,-1e18,1);
        upt(idx,-1e18,2);
        idx++;
    }
    upt(mp[pref[0]],1,0);
    upt(mp[pref[0]],0,1);
    upt(mp[pref[0]],-1,2);
    ll ans;
    for (ll i = 0; i < n;i++) {
        ll i_p = mp[pref[i+1]];
        ll tp = qr(0,i_p-1,0) + i;
        ll z = qr(i_p,i_p,1);
        ll bt = qr(i_p+1,idxm,2) - i;
        ans = max(tp,max(z,bt));
        upt(i_p,max(vv[i_p][0],ans-i),0);
        upt(i_p,max(vv[i_p][1],ans),1);
        upt(i_p,max(vv[i_p][2],ans+i),2);
    }
    cout << ans << endl;
}
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}