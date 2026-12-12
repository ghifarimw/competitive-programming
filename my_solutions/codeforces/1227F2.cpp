#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<ll,2> pii;
ll MOD = 998244353;
ll fact[200005];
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
    ll fx = 1;
    ll cnt = 0;
    for (ll i = 0; i < n;i++) {
        if (a[i] == a[(i+1)%n]) {
            fx = (fx*k) % MOD;
        } else {
            cnt++;
        }
    }
    ll ans = 0;
    ll div2 = fastexp(2,MOD-2);
    for (ll i = 1; i <= cnt;i++) {
        ll tmp = fastexp(2,i-1);
        if (i%2==0) {
        ll v = (fact[i] * fastexp((fact[i/2] * (fact[i - i/2]) % MOD) % MOD,MOD-2)) % MOD;
        if (i%2==0) v = (v*div2)%MOD;
        tmp = ( ((tmp - v) % MOD) + MOD ) % MOD;
        }
        tmp = (tmp * fastexp(k-2,cnt-i)) % MOD;
        ll pos = (fact[cnt] * fastexp((fact[i]*fact[cnt-i]) % MOD, MOD-2)) % MOD;
        tmp = (pos*tmp) % MOD;
        ans = (ans + tmp) % MOD;
    }
    ans = (ans*fx) % MOD;
    cout << ans << endl;
}


signed main() {
    ios_base::sync_with_stdio(false);
    cout.tie(NULL);
    ll t = 1;
    fact[0] = 1;
    for (ll i = 1; i < 200005;i++) {
        fact[i] = (fact[i-1] * i) % MOD;
    }
    //cin >> t;
    while (t--) {
        solve();
    }
}