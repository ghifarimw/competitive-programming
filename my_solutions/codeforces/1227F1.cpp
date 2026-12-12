#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,2> pii;
ll MOD = 998244353;
ll dp[2005][4100];

ll fastexp(ll a, ll b) {
    if (!b) return 1;
    ll tmp = fastexp(a,b/2);
    tmp = (tmp*tmp)%MOD;
    if (b%2) tmp = (tmp*a)%MOD;
    return tmp;
}

void solve() {
    ll n,k; cin >> n >> k;
    vector<ll> a;
    for (ll i = 0; i < n;i++) {
        ll x; cin >> x;
        a.push_back(x);
    }
    if (n == 1) {
        cout << 0 << endl;
        return;
    }
    a.push_back(a[0]);
    ll v = 2;
    if (a[0] == a[1]) v = 1;
    dp[0][(n/2)+5] = (k-v + (v==1));
    dp[0][(n/2)+6] = (v-1);
    dp[0][(n/2)+4] = (v-1);
    for (ll i = 1; i < n;i++) {
        for (ll j = 1; j <= 2*n+20;j++) {
            v = 2;
            if (a[i] == a[i+1]) v = 1;
            dp[i][j] = ((dp[i-1][j]*(k-v + (v==1)))%MOD + (dp[i-1][j-1] * (v-1) + dp[i-1][j+1] * (v-1)) % MOD) % MOD;
        }
    }
    ll ans = 0;
    for (ll i = (n/2)+6; i <= 2*n+20;i++) {
        ans = (ans + dp[n-1][i]) % MOD;
    }
    cout << ans << endl;
}


signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll t = 1;
    //cin >> t;
    while (t--) {
        solve();
    }
}