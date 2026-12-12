#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,2> pii;
ll tree[1000005];
ll dp[200005];
void upt(ll v, ll tl, ll tr, ll idx, ll val) {
    if (tl == tr) {tree[v] = val; return;}
    ll tm = (tl+tr)/2;
    if (idx <= tm) upt(2*v,tl,tm,idx,val);
    if (idx > tm) upt(2*v+1,tm+1,tr,idx,val);
    tree[v] = max(tree[2*v],tree[2*v+1]);
}
ll qr(ll v, ll tl, ll tr, ll l, ll r) {
    if (l > r) return 0;
    if (tl == l && tr == r) return tree[v];
    ll tm = (tl+tr)/2;
    return max(qr(2*v,tl,tm,l,min(tm,r)),qr(2*v+1,tm+1,tr,max(l,tm+1),r));
}
//sasakoi
void kaomari_forever() {
    ll n; cin >> n;
    vector<ll> pref;
    vector<pii> cpress;
    map<ll,ll> mp;
    pref.push_back(0);
    for (ll i = 1; i <= n;i++) {
        ll x; cin >> x;
        pref.push_back(pref[i-1]+x);
        cpress.push_back({pref[i],i});
        //cout << pref[i] << " ";
    }
    //cout << endl;
    cpress.push_back({0,0});
    sort(cpress.begin(),cpress.end());
    for (ll i = 0; i <= n;i++) {
        mp[cpress[i][1]] = i;
    }
    dp[0] = n;
    upt(1,0,n+2,mp[0],dp[0]);
    for (ll i = 1; i <= n;i++) {
        ll mqr = qr(1,0,n+2,0,mp[i]-1);
        dp[i] = max(dp[i-1]-1,mqr);
        //cout << dp[i] - (n-i) << endl;
        upt(1,0,n+2,mp[i],dp[i]);
    }
    cout << dp[n] << endl;
}


signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll yuri = 1;
    // cin >> yuri;
    while (yuri--) {
        kaomari_forever();
    }
}