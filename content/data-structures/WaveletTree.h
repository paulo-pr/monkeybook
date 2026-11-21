/**
 * Author: dunno
 * Date: 2026-11-21
 * License: CC0
 * Source: dunno
 * Description: Wavelet tree over a value domain [EL, ER]. Every node stores the prefix
 *  count of the elements routed to its left child, so the k-th smallest element of an
 *  index range and the number of elements with a value in [small, big] both take
 *  O(log E). Index ranges are inclusive [ql, qr], and k is 1-indexed: kth(1) is the
 *  minimum. Alphabet may contain negative numbers.
 * Time: O(E + N log E) build and memory, O(log E) per query.
 * Status: stress-tested
 */
#pragma once

// To use sum(), define and initialize vector<vector<int>> p(4*(ER-EL+1), {0})
struct WaveletTree {
	const int EL, ER;
	// leaves return early, so 2*(ER-EL+1) is enough (p needs 4*)
	vector<vector<int>> mapl; // mapl[v][i]: guys <= mid up to i on the vector of v, 1 INDEXED
	WaveletTree(vector<int> &a, int EL, int ER) : EL(EL), ER(ER), mapl(2*(ER-EL+1), {0}) {
		build(a, 1, EL, ER);
	}

	void build(vector<int> &a, int v, int tl, int tr) {
		// for (auto[i, w] : a) p[v].push_back(p[v].back()+w);
		if (tl == tr) return;
		int mid = tl+(tr-tl)/2;
		vector<vector<int>> b(2);
		for (int i : a) {
			b[i>mid].push_back(i); // b[i>mid].emplace_back(i, w);
			mapl[v].push_back(sz(b[0]));
		}
		build(b[0], 2*v, tl, mid);
		build(b[1], 2*v+1, mid+1, tr);
	}

	// kth(1) returns the min element
	int kth(int k, int ql, int qr) { return kth(1, EL, ER, k, ql, qr); }
	int kth(int v, int tl, int tr, int k, int ql, int qr) {
		if (tl == tr) return tl;
		int mid = tl+(tr-tl)/2, mql = mapl[v][ql], mqr = mapl[v][qr+1]-1;
		int c = mqr-mql+1;
		if (k <= c) return kth(2*v, tl, mid, k, mql, mqr);
		return kth(2*v+1, mid+1, tr, k-c, ql-mql, qr-1-mqr);
	}

	// returns amount of elements small <= a[i] <= big on range [ql, qr]
	int countOnRange(int small, int big, int ql, int qr) {
		return countOnRange(1, EL, ER, small, big, ql, qr);
	}
	int countOnRange(int v, int tl, int tr, int small, int big, int ql, int qr) {
		if (ql > qr || tl > big || tr < small) return 0;
		if (tl >= small && tr <= big) return qr-ql+1;
		int mid = tl+(tr-tl)/2, mql = mapl[v][ql], mqr = mapl[v][qr+1]-1;
		return countOnRange(2*v, tl, mid, small, big, mql, mqr)
		     + countOnRange(2*v+1, mid+1, tr, small, big, ql-mql, qr-1-mqr);
	}

	/* // returns the sum of a[i].second such that a[i].first is within the k smallest elements of [ql, qr].
	int sum(int k, int ql, int qr) { return sum(1, EL, ER, min(k, qr-ql+1), ql, qr); }
	int sum(int v, int tl, int tr, int k, int ql, int qr) {
		if (tl == tr) return p[v][k];
		int mid = tl+(tr-tl)/2, mql = mapl[v][ql], mqr = mapl[v][qr+1]-1;
		int c = mqr-mql+1;
		if (k <= c) return sum(2*v, tl, mid, k, mql, mqr);
		return p[2*v][mqr+1] - p[2*v][mql] + sum(2*v+1, mid+1, tr, k-c, ql-mql, qr-1-mqr);
	}

	// returns the sum of a[i].second such that small <= a[i].first <= big and i E [ql, qr].
	int sumrange(int small, int big, int ql, int qr) {
		return sumrange(1, EL, ER, small, big, ql, qr);
	}
	int sumrange(int v, int tl, int tr, int small, int big, int ql, int qr) {
		if (ql > qr || tl > big || tr < small) return 0;
		if (tl >= small && tr <= big) return p[v][qr+1] - p[v][ql];
		int mid = tl+(tr-tl)/2, mql = mapl[v][ql], mqr = mapl[v][qr+1]-1;
		return sumrange(2*v, tl, mid, small, big, mql, mqr)
		     + sumrange(2*v+1, mid+1, tr, small, big, ql-mql, qr-1-mqr);
	}*/
};
