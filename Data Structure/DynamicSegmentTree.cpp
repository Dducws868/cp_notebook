struct DynamicSegTree {
    struct Node {
        long long val = 0;
        int lc = 0, rc = 0;
    };

    long long L, R;
    vector<Node> t;
    int root = 0;

    DynamicSegTree(long long l, long long r, int reserve_nodes = 0)
        : L(l), R(r) {
        t.reserve(max(2, reserve_nodes));
        t.emplace_back(); // node 0 la node rong (dummy)
        root = new_node();
    }

    int new_node() {
        t.emplace_back();
        return (int)t.size() - 1;
    }

    int update(int id, long long l, long long r, long long pos, long long delta) {
        if (!id) id = new_node();
        if (l == r) {
            t[id].val += delta;
            return id;
        }
        long long mid = l + (r - l) / 2;
        if (pos <= mid) {
            int nlc = update(t[id].lc, l, mid, pos, delta);
            t[id].lc = nlc; // tach bien cuc bo de an toan khi vector reallocate
        } else {
            int nrc = update(t[id].rc, mid + 1, r, pos, delta);
            t[id].rc = nrc;
        }
        t[id].val = t[t[id].lc].val + t[t[id].rc].val;
        return id;
    }

    long long query(int id, long long l, long long r, long long u, long long v) const {
        if (!id || r < u || v < l) return 0;
        if (u <= l && r <= v) return t[id].val;
        long long mid = l + (r - l) / 2;
        return query(t[id].lc, l, mid, u, v)
             + query(t[id].rc, mid + 1, r, u, v);
    }

    long long kth(int id, long long l, long long r, long long k) const {
        if (l == r) return l;
        long long mid = l + (r - l) / 2;
        long long left_val = t[t[id].lc].val;
        if (k <= left_val) return kth(t[id].lc, l, mid, k);
        return kth(t[id].rc, mid + 1, r, k - left_val);
    }

    // --- Ham giao tiep ---
    void add(long long pos, long long delta) {
        if (pos < L || pos > R || delta == 0) return;
        root = update(root, L, R, pos, delta);
    }

    long long range_sum(long long u, long long v) const {
        if (u > v || v < L || u > R) return 0;
        return query(root, L, R, max(u, L), min(v, R));
    }

    // Tra ve {true, vi tri nho nhat co prefix sum >= k} (gia su cac phan tu >= 0)
    pair<bool, long long> find_kth(long long k) const {
        if (k < 1 || k > t[root].val) return {false, 0};
        return {true, kth(root, L, R, k)};
    }
};
