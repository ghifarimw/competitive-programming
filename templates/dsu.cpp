#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll root[200005];
ll cntr[200005];
ll getroot(ll a) {
    if (root[a] == a) {
        return a;
    }
    return root[a] = getroot(root[a]);
}
void join(ll a, ll b) {
    
    cntr[getroot(b)] += cntr[getroot(a)];
    root[getroot(a)] = getroot(b);
}