/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Offline dynamic connectivity. Each item (e.g. an edge) is added on a
 *  time interval, so add() places it in a segment tree over time; solve() then walks
 *  that tree calling your add, undo and answer callbacks, which lets a rollback
 *  structure see each item on the O(log Q) nodes covering its interval.
 * Time: $O((Q \log Q) \cdot \text{cost of add/undo})$.
 * Status: tested
 */
#pragma once

template <typename T>
struct DynaCon {
	int q;
	vector<vector<T>> t;

	DynaCon(int q = 0) : q(q), t(4*q) {}
	void add(int ql, int qr, T item) { add(1, 0, q-1, ql, qr, item); }
	void add(int v, int tl, int tr, int ql, int qr, T item) {
		if (tl >= ql && tr <= qr) return (void) t[v].push_back(item);
		int mid = (tl+tr)/2;
		if (qr <= mid) return add(2*v, tl, mid, ql, qr, item);
		if (ql >= mid+1) return add(2*v+1, mid+1, tr, ql, qr, item);
		add(2*v, tl, mid, ql, qr, item);
		add(2*v+1, mid+1, tr, ql, qr, item);
	}

	template <class F, class G, class H>
	void dfs(int v, int tl, int tr, F addItem, G undo, H ans) {
		for (T &item : t[v]) addItem(item);
		if (tl == tr) ans();
		else {
			int mid = (tl+tr)/2;
			dfs(2*v, tl, mid, addItem, undo, ans);
			dfs(2*v+1, mid+1, tr, addItem, undo, ans);
		}
		for (T &item : t[v]) undo();
	}

	template <class F, class G, class H>
	void solve(F addItem, G undo, H ans) { dfs(1, 0, q-1, addItem, undo, ans); }
};
