#include <bits/stdc++.h>
using namespace std;
typedef long long ll;


ll MOD = 1e9+7;
ll fact[5000005];

void setup() {
    fact[0] = 1;
    for (ll i = 1; i <= 5000000;i++) {
        fact[i] = (fact[i-1]*i)%MOD;
    }
}

ll fastexp(ll a, ll b) {
    if (!b) return 1;
    ll tmp = fastexp(a,b/2);
    tmp = (tmp*tmp) % MOD;
    if (b%2) tmp = (tmp*a) % MOD;
    return tmp;
}

ll cmb(ll n, ll k) {
    ll bt = (fact[k]*fact[n-k]) % MOD;
    bt = fastexp(bt,MOD-2);
    return (fact[n]*bt) % MOD;
}