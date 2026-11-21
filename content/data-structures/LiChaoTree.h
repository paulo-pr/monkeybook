/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Li Chao tree over a discrete domain [0, N). Stores lines and answers
 *  the minimum (isMin is true by default) or the maximum at a point. addOnRange
 *  inserts a line on an index range. The functions must intersect only once, or
 *  only on a contiguous interval.
 * Time: $O(\log N)$ per add and get, $O(\log^2 N)$ per addOnRange, $O(N)$ memory.
 * Status: stress-tested
 */
#pragma once

struct F {
	int a, b;
	bool exists;
	F() : exists(0) {}
	F(int a, int b) : a(a), b(b), exists(1) {}
	int eval(int x) const { return a*x+b; }
	// Li Chao only calls cmp, so you can do whatever you want on eval()
	bool cmp(F const &o, int x, bool isMin) const { // whether "this" is better than 'o'
		if (!o.exists) return 1;
		if (!exists) return 0;
		// add tie breaker here
		if (isMin) return eval(x) < o.eval(x);
		return eval(x) > o.eval(x);
	}
};

template <bool isMin = 1>
struct LiChaoTree {
	int n;
	vector<F> t;
	LiChaoTree(int n) : n(n), t(4*n) {}

	F best(F const &a, F const &b, int x) { return a.cmp(b, x, isMin) ? a : b; }
	void add(F f) { add(f, 1, 0, n-1); }
	void add(F f, int v, int tl, int tr) {
		int m = (tl+tr)/2;
		bool lef = f.cmp(t[v], tl, isMin);
		bool mid = f.cmp(t[v], m, isMin);
		if (mid) swap(t[v], f);
		if (tl == tr) return;
		if (lef != mid) add(f, 2*v, tl, m);
		else add(f, 2*v+1, m+1, tr);
	}

	F get(int x) { return get(x, 1, 0, n-1); }
	F get(int x, int v, int tl, int tr) {
		int m = (tl+tr)/2;
		if (tl == tr) return t[v];
		if (x <= m) return best(t[v], get(x, 2*v, tl, m), x);
		return best(t[v], get(x, 2*v+1, m+1, tr), x);
	}

	// adds a function on a specific range in O(log^2(n))
	void addOnRange(F f, int ql, int qr) { addOnRange(f, 1, 0, n-1, ql, qr); }
	void addOnRange(F f, int v, int tl, int tr, int ql, int qr) {
		if (tl > qr || tr < ql) return;
		if (tl >= ql && tr <= qr) return add(f, v, tl, tr);
		int m = (tl+tr)/2;
		addOnRange(f, 2*v, tl, m, ql, qr);
		addOnRange(f, 2*v+1, m+1, tr, ql, qr);
	}
};
