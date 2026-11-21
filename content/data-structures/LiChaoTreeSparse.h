/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Sparsely allocated Li Chao tree on a domain [TL, TR]. Nodes are
 *  created on demand, so memory is proportional to the number of insertions
 *  rather than to the size of the domain. Uses F from LiChaoTree.h.
 * Time: $O(\log(TR-TL+1))$ per add and get, $O(\log^2(TR-TL+1))$ per addOnRange.
 * Status: stress-tested
 */
#pragma once

#include "LiChaoTree.h"

template <bool isMin = 1>
struct LiChaoTreeSparse {
	int TL, TR;
	vector<F> t;
	vector<array<int, 2>> c; // children
	LiChaoTreeSparse(int TL, int TR) : TL(TL), TR(TR), t(2), c(2) {}

	int make() { t.emplace_back(); c.emplace_back(); return sz(t)-1; }
	void extend(int v, int tl, int tr) {
		if (tl != tr && !c[v][0])
			c[v][0] = make(), c[v][1] = make();
	}

	F best(F const &a, F const &b, int x) { return a.cmp(b, x, isMin) ? a : b; }
	void add(F f) { add(f, 1, TL, TR); }
	void add(F f, int v, int tl, int tr) {
		extend(v, tl, tr);
		int m = tl+(tr-tl)/2;
		bool lef = f.cmp(t[v], tl, isMin);
		bool mid = f.cmp(t[v], m, isMin);
		if (mid) swap(t[v], f);
		if (tl == tr) return;
		if (lef != mid) add(f, c[v][0], tl, m);
		else add(f, c[v][1], m+1, tr);
	}

	F get(int x) { return get(x, 1, TL, TR); }
	F get(int x, int v, int tl, int tr) {
		extend(v, tl, tr);
		int m = tl+(tr-tl)/2;
		if (tl == tr) return t[v];
		if (x <= m) return best(t[v], get(x, c[v][0], tl, m), x);
		return best(t[v], get(x, c[v][1], m+1, tr), x);
	}

	// adds a function on a specific range in O(log^2(n))
	void addOnRange(F f, int ql, int qr) { addOnRange(f, 1, TL, TR, ql, qr); }
	void addOnRange(F f, int v, int tl, int tr, int ql, int qr) {
		extend(v, tl, tr);
		if (tl > qr || tr < ql) return;
		if (tl >= ql && tr <= qr) return add(f, v, tl, tr);
		int m = tl+(tr-tl)/2;
		addOnRange(f, c[v][0], tl, m, ql, qr);
		addOnRange(f, c[v][1], m+1, tr, ql, qr);
	}
};
