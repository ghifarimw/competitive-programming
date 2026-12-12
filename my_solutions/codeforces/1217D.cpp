#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,3> pii;
//sasakoi
bool vis[5005];
vector<pii> adj[5005];
ll col[5005];
bool cycle = false;
void dfs(ll idx, ll st) {
    for (ll i = 0; i < adj[idx].size();i++) {
        ll v = adj[idx][i][0];
        if (adj[idx][i][2] == 1) continue;
        if (v == st) {
            cycle = true;
            return;
        }
        if (vis[v]) continue;
        vis[v] = true;
        dfs(v,st);
    }
    return;
}

void kaomari_forever() {
    memset(col,-1,sizeof(col));
    ll n,m; cin >> n >> m;
    for (ll i = 0; i < m;i++) {
        ll x,y; cin >> x >> y;
        adj[x].push_back({y,i,0});
        adj[y].push_back({x,i,1});
    }
    for (ll i = 1; i <= n;i++) {
        dfs(i,i);
        memset(vis,0,sizeof(vis));
    }
    
    queue<ll> q;
    for (ll i = 1; i <= n;i++) {
        if (vis[i]) continue;
        q.push(i); vis[i] = true;
        while (!q.empty()) {
            ll u = q.front();
            q.pop();
            bool in = true;
            bool out = false;
            for (ll i = 0; i < adj[u].size();i++) {
                ll v = adj[u][i][0];
                if (vis[v] || col[adj[u][i][1]] < 0) continue;
                if (adj[u][i][2]) {
                    in = col[adj[u][i][1]];
                    out = !in;
                } else {
                    out = col[adj[u][i][1]];
                    in = !out;
                }
            }
            for (ll i = 0; i < adj[u].size();i++) {
                ll v = adj[u][i][0];
                if (col[adj[u][i][1]] >= 0) continue;
                vis[v] = true;
                q.push(v);
                if (adj[u][i][2]) {
                    col[adj[u][i][1]] = in;
                } else {
                    col[adj[u][i][1]] = out;
                }
            }
        }
    }
    if (cycle) {
        cout << 2 << endl;
        for (ll i = 0; i < m;i++) {
            cout << col[i]+1 << " ";
        }
    } else {
        cout << 1 << endl;
        for (ll i = 0; i < m;i++) {
            cout << 1 << " ";
        }
    }
    cout << endl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll yuri = 1;
    //cin >> yuri;
    while (yuri--) {
        kaomari_forever();
    }
}