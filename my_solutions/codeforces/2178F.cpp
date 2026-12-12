#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,2> pii;
ll MOD = 998244353;
ll bcnt[200005];
vector<ll> adj[200005];
bool vis[200005];
ll fact[200005];
vector<ll> wt;
pii dfs(ll a) {
    ll scnt = 1;
    ll bcnt1 = 1;
    vis[a] = true;
    for (ll i = 0;i<adj[a].size();i++) {
        if (vis[adj[a][i]]) continue;
        pii v = dfs(adj[a][i]);
        scnt += v[0];
        bcnt1 += v[1];
    }
    if (scnt%2==0) {
        bcnt[a] = bcnt1;
        if (a != 1) {
            wt.push_back(a);
        }
        return {scnt,0};
    }
    if (a == 1) {
        bcnt[a] = bcnt1;
    }
    return {scnt,bcnt1};
}
ll fastexp(ll a, ll b) {
    if (!b) return 1;
    ll tmp = fastexp(a,b/2);
    tmp = (tmp*tmp)%MOD;
    if (b%2) tmp = (tmp*a)%MOD;
    return tmp;
}

void solve() {
    ll n;
    cin >> n;
    wt.clear();
    for (ll i = 0; i <= n+2;i++) {
        vis[i] = false;
        adj[i].clear();
        bcnt[i] = 0;
    }
    for (ll i = 0; i < n-1;i++) {
        ll u,v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1);
    if (wt.size()==0) {
        cout << 1 << endl;
        return;
    }
    ll base = bcnt[1];
    for (ll i = 0; i < wt.size();i++) {
        //cout << wt[i] << endl;
        ll sq = (bcnt[wt[i]]*bcnt[wt[i]]) % MOD;
        base = (base*sq) % MOD;
    }
    ll ans = 0;
    for (ll i = 0; i < wt.size();i++) {
        ll nw = (base*fastexp(bcnt[wt[i]],MOD-2))%MOD;
        nw = (nw*fact[wt.size()-1]) % MOD;
        ans = (ans+nw)%MOD;
    }
    cout << ans << endl;
}


signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll t = 1;
    fact[0] = 1;
    for (ll i = 1; i <= 200000;i++) {
        fact[i] = (fact[i-1]*i)%MOD;
    }
    cin >> t;
    while (t--) {
        solve();
    }
}