struct DynamicSegTree {
    struct Node {
        int l = 0, r = 0;
        ll sum = 0, lz = 0;
    };

    ll lo, hi;
    int root = 0;
    vector<Node> t;

    DynamicSegTree(ll lo, ll hi, int cap = 0) : lo(lo), hi(hi) {
        t.reserve(cap + 1);
        t.emplace_back();
    }

    void update(ll u, ll v, ll x) {
        root = update(root, lo, hi, u, v, x);
    }

    ll query(ll u, ll v) const {
        return query(root, lo, hi, u, v);
    }

    int update(int p, ll l, ll r, ll u, ll v, ll x) {
        if (v < l || r < u) return p;
        if (!p) {
            p = t.size();
            t.emplace_back();
        }
        t[p].sum += x * (min(r, v) - max(l, u) + 1);
        if (u <= l && r <= v) {
            t[p].lz += x;
            return p;
        }
        ll m = l + (r - l) / 2;
        int a = update(t[p].l, l, m, u, v, x);
        t[p].l = a;
        int b = update(t[p].r, m + 1, r, u, v, x);
        t[p].r = b;
        return p;
    }

    ll query(int p, ll l, ll r, ll u, ll v) const {
        if (!p || v < l || r < u) return 0;
        if (u <= l && r <= v) return t[p].sum;
        ll m = l + (r - l) / 2;
        return t[p].lz * (min(r, v) - max(l, u) + 1)
             + query(t[p].l, l, m, u, v)
             + query(t[p].r, m + 1, r, u, v);
    }
};
