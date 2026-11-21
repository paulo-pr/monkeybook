/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Persistent segment tree over a value domain, keeping one root per
 *  array prefix. Each update copies O(log N) vertices and returns the new root,
 *  so every older version stays intact and can be queried. Answers k-th smallest
 *  on an array range, counts values in a value range, and has a variant for
 *  k-th smallest on a tree path (PathSegmentTree). Also has split and merge of
 *  frequency trees.
 * Usage: SegmentTree st(a, maxVal);
 *  int v = st.kth(l, r, k); // k is 1-indexed
 *  int c = st.countOnRange(l, r, lo, hi);
 *  PathSegmentTree pt(c, adj, maxVal);
 *  int w = pt.kth(u, v, lca, k);
 * Time: O(\log N) per update and query, O(N \log N) memory
 * Status: untested
 */
#pragma once

// Each update makes log(n) vertex copies and returns the new root of the modified tree.
// To make this sparse uncomment some codes below. query() doesn't handle sparsity yet.
struct Node {
    Node *l, *r;
    int sum = 0;
    Node(int x) : l(0), r(0), sum(x) {}
    Node(Node *l, Node *r) : l(l), r(r) { merge(); }
    void merge() {
        sum = 0;
        if (l) sum += l->sum;
        if (r) sum += r->sum;
    }
};

Node* build(vector<int> const &a, int tl, int tr) {
    if (tl == tr) return new Node(a[tl]);
    int mid = (tl+tr)/2;
    return new Node(build(a, tl, mid), build(a, mid+1, tr));
}

/*
void extend(Node* v, int tl, int tr) { // for sparse
    if (!v->l && tl != tr)
        v->l = new Node(0), v->r = new Node(0);
}
*/

Node* update(Node* v, int tl, int tr, int i, int delta) {
    if (tl == tr) return new Node(v->sum+delta); // extend(v, tl, tr); for sparse
    int mid = (tl+tr)/2;
    if (i <= mid) return new Node(update(v->l, tl, mid, i, delta), v->r);
    return new Node(v->l, update(v->r, mid+1, tr, i, delta));
}

int kth(Node* vl, Node* vr, int tl, int tr, int k) {
    if (tl == tr) return tl;
    int mid = (tl+tr)/2;
    int left = vr->l->sum - vl->l->sum; // int left = (v->l ? v->l->sum : 0); for sparse with 1 v
    if (left >= k) return kth(vl->l, vr->l, tl, mid, k);
    return kth(vl->r, vr->r, mid+1, tr, k-left);
}

int querySum(Node* v, int tl, int tr, int ql, int qr) {
    if (tl > qr || tr < ql) return 0;
    if (tl >= ql && tr <= qr) return v->sum;
    int mid = (tl+tr)/2;
    return querySum(v->l, tl, mid, ql, qr) + querySum(v->r, mid+1, tr, ql, qr);
}

struct SegmentTree {
    vector<Node*> pref;
    int tl, tr;
    SegmentTree(vector<int> &a, int maxVal) : pref(sz(a)+1), tl(0), tr(maxVal) {
        pref[0] = build(vector<int>(tr+1), tl, tr);
        for (int i = 1; i <= sz(a); i++)
            pref[i] = update(pref[i-1], tl, tr, a[i-1], 1);
    }
    // k 1-indexed
    int kth(int l, int r, int k) {
        return ::kth(pref[l], pref[r+1], tl, tr, k);
    }
    // return amount of elements small <= a[i] <= big on range [l, r]
    int countOnRange(int l, int r, int small, int big) {
        return querySum(pref[r+1], tl, tr, small, big) - querySum(pref[l], tl, tr, small, big);
    }
};

// K-th smallest on tree path from u to v
int kth(Node* vu, Node* vv, Node* vlca, Node* vplca, int tl, int tr, int k) {
    if (tl == tr) return tl;
    int mid = (tl+tr)/2;
    int left = vu->l->sum + vv->l->sum - vlca->l->sum - vplca->l->sum;
    if (left >= k) return kth(vu->l, vv->l, vlca->l, vplca->l, tl, mid, k);
    return kth(vu->r, vv->r, vlca->r, vplca->r, mid+1, tr, k-left);
}

// K-th smallest on the path u-v of a tree with vertex values c, rooted at 0.
struct PathSegmentTree {
    vector<Node*> pref; // pref[u]: root of the path 0..u
    vector<int> par;
    int tl, tr;
    Node* base; // the empty tree, used for the root's parent

    PathSegmentTree(vector<int> &c, vector<vector<int>> &adj, int maxVal)
        : pref(sz(c)), par(sz(c), -1), tl(0), tr(maxVal) {
        base = build(vector<int>(tr+1), tl, tr);
        dfs(0, -1, c, adj);
    }

    void dfs(int u, int p, vector<int> &c, vector<vector<int>> &adj) {
        pref[u] = update(p == -1 ? base : pref[p], tl, tr, c[u], 1);
        par[u] = p;
        for (int v : adj[u])
            if (v != p) dfs(v, u, c, adj);
    }

    // k is 1-indexed; lca(u, v) is passed in
    int kth(int u, int v, int lca, int k) {
        Node* plca = par[lca] == -1 ? base : pref[par[lca]];
        return ::kth(pref[u], pref[v], pref[lca], plca, tl, tr, k);
    }
};

// FOR SPARSE FREQUENCY SEGMENT TREES:
// Splits the frequency segtree v into two parts, the left with the k smallest guys and
// the other with v->sum - k remaining guys. Assumes 0 <= k <= v->sum. Nullptrs will mean
// a whole (sparse) frequency segtree attached. Destroys the tree v (you should only use
// l and r afterwards). Runs in strict O(logn) time.
using P = Node*;
void split(P v, P &l, P &r, int k, int tl, int tr) {
    if (!v) return void(l = r = nullptr);
    if (tl == tr) {
        r = new Node(v->sum - k);
        l = v; l->sum = k;
    }
    else {
        int mid = (tl+tr)/2, s = (v->l ? v->l->sum : 0);
        P t = new Node(nullptr, nullptr);
        if (s >= k) split(v->l, t->l, v->l, k, tl, mid), r = v, l = t;
        else split(v->r, v->r, t->r, k-s, mid+1, tr), l = v, r = t;
        t->merge(); v->merge();
    }
}

// Merges frequency segtrees a and b and puts the result on v. Destroys a and b. Runs 
// in O(logn) AMORTIZED time.
void merge(P a, P b, P &i, int tl, int tr) {
    if (!a || !b) return void(i = (a ? a : b));
    if (tl == tr) a->sum += b->sum;
    else {
        int mid = (tl+tr)/2;
        merge(a->l, b->l, a->l, tl, mid);
        merge(a->r, b->r, a->r, mid+1, tr);
        a->merge();
    }
    i = a; delete b;
}
