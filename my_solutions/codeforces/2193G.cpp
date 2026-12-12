#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<int,2> pii;
 
void solve() {
    int n;
    cin >> n;
    vector<pii> edge;
    vector<bool> vis;
    vis.push_back(0);
    for (int i = 0; i < n-1;i++) {
        int u,v; cin >> u >> v;
        edge.push_back({u,v});
        vis.push_back(0);
    }
    vis.push_back(0);
    pii pt = {0,0};
    bool fd = false;
    for (int i = 0; i < n-1;i++) {
        int u = edge[i][0];
        int v = edge[i][1];
        if (vis[u] || vis[v]) {
            continue;
        }
        cout << "? " << u << " " << v << endl;
        vis[u] = true;
        vis[v] = true;
        bool res; cin >> res;
        if (res) {
            pt = edge[i];
            fd = true;
            break;
        }
    }
    if (!fd) {
        vector<int> lone;
        for (int i = 1; i <= n;i++) {
            if (!vis[i]) lone.push_back(i);
        }
        for (int i = 1; i < lone.size();i+=2) {
            cout << "? " << lone[i-1] << " " << lone[i] << endl;
            bool res; cin >> res;
            if (res) {
                pt = {lone[i-1],lone[i]};
                fd = true;
                break;
            }
        }
        if (lone.size() % 2) {
            if (!fd) {
                pt = {lone[lone.size()-1],lone[lone.size()-1]};
            }
        }
    }
 
    cout << "? " << pt[0] << " " << pt[0] << endl;
    bool res; cin >> res;
    if (res) {
        cout << "! " << pt[0] << endl;
    } else {
        if (pt[0] == pt[1]) {
            cout << "-1" << endl;
            return;
        }
        cout << "! " << pt[1] << endl;
    }
}
 
 
signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}