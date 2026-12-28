class PersistentLazySegTree {
    struct Node {
        int lc = 0, rc = 0;
        long long sum = 0, lazy = 0;
    };

    int n;
    vector<Node> st;

    int newNode(Node node) {
        st.push_back(node);
        return st.size() - 1;
    }

    int applied(int id, int l, int r, long long x) {
        Node node = st[id];
        node.sum += x * (r - l + 1);
        node.lazy += x;
        return newNode(node);
    }

    void push(int id, int l, int r) {
        long long x = st[id].lazy;
        if (x == 0) return;
        int mid = (l + r) / 2;
        int lc = applied(st[id].lc, l, mid, x);
        int rc = applied(st[id].rc, mid + 1, r, x);
        st[id].lc = lc;
        st[id].rc = rc;
        st[id].lazy = 0;
    }

    int build(const vector<long long>& a, int l, int r) {
        if (l == r) return newNode({0, 0, a[l], 0});
        int mid = (l + r) / 2;
        int lc = build(a, l, mid);
        int rc = build(a, mid + 1, r);
        return newNode({lc, rc, st[lc].sum + st[rc].sum, 0});
    }

    int update(int id, int l, int r, int ql, int qr, long long x) {
        if (qr < l || r < ql) return id;
        if (ql <= l && r <= qr) return applied(id, l, r, x);
        push(id, l, r);
        int mid = (l + r) / 2;
        int lc = update(st[id].lc, l, mid, ql, qr, x);
        int rc = update(st[id].rc, mid + 1, r, ql, qr, x);
        return newNode({lc, rc, st[lc].sum + st[rc].sum, 0});
    }

    long long query(int id, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return st[id].sum;
        push(id, l, r);
        int mid = (l + r) / 2;
        long long left = query(st[id].lc, l, mid, ql, qr);
        long long right = query(st[id].rc, mid + 1, r, ql, qr);
        return left + right;
    }

public:
    PersistentLazySegTree(int n, int updates, int queries) : n(n) {
        long long lg = __lg(n) + 2;
        st.reserve(2 * n + lg * (8LL * updates + 4LL * queries) + 1);
        st.push_back(Node());
    }

    int build(const vector<long long>& a) {
        return build(a, 1, n);
    }

    int update(int root, int ql, int qr, long long x) {
        return update(root, 1, n, ql, qr, x);
    }

    long long query(int root, int ql, int qr) {
        return query(root, 1, n, ql, qr);
    }
};

void main() {
    vector<long long> a = {0, 1, 2, 3, 4, 5};
    PersistentLazySegTree t(5, 3, 3);

    vector<int> root = {t.build(a)};
    root.push_back(t.update(root[0], 1, 3, 10));
    root.push_back(t.update(root[1], 2, 5, 5));
    root.push_back(t.update(root[0], 4, 5, 20));

    cout << t.query(root[1], 1, 5) << '\n';
    cout << t.query(root[2], 2, 4) << '\n';
    cout << t.query(root[3], 1, 5) << '\n';
}
