/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Centroid decomposition of a tree, built in $O(N \log N)$. For any path
 *  the LCA in the centroid tree lies on it, so keeping the ancestroids updated is
 *  enough for dynamic queries. paint(u) marks u, query(u) returns the closest painted
 *  vertex to u as a (distance, vertex) pair.
 * Time: $O(\log N)$ per paint and query, $O(N \log N)$ memory.
 * Status: tested
 */
#pragma once

struct CentroidDecomposition {
	static constexpr int INF = 1e9;
	int n;
	vector<vector<int>> adj;
	vector<int> sub, rmv;
	vector<vector<pii>> anc; // {d, ancestroid}
	vector<pii> closest; // {d, id}

	CentroidDecomposition(vector<vector<int>> &adj, int root = 0)
		: n(sz(adj)), adj(adj), sub(n), rmv(n), anc(n), closest(n, {INF, INF}) {
		build(root);
	}

	int dfsSz(int u, int p = -1) {
		sub[u] = 1;
		for (int v : adj[u])
			if (v != p && !rmv[v])
				sub[u] += dfsSz(v, u);
		return sub[u];
	}

	int centroid(int u, int p, int treesz) {
		for (int v : adj[u])
			if (v != p && !rmv[v] && 2*sub[v] > treesz)
				return centroid(v, u, treesz);
		return u;
	}

	int dfsDist(int u, int p, int c, int d = 0) {
		for (int v : adj[u])
			if (v != p && !rmv[v])
				anc[v].push_back({dfsDist(v, u, c, d+1), c});
		return d;
	}

	void build(int u) {
		int c = centroid(u, u, dfsSz(u));
		rmv[c] = 1;
		dfsDist(c, c, c);
		for (int v : adj[c])
			if (!rmv[v])
				build(v);
	}

	void paint(int u) {
		closest[u] = {0, u};
		for (auto [d, p] : anc[u])
			closest[p] = min(closest[p], {d, u});
	}

	pii query(int u) {
		pii ans = closest[u];
		for (auto [d, p] : anc[u])
			ans = min(ans, {d+closest[p].first, closest[p].second});
		return ans;
	}

	// The code below computes paths of length k. You just need to define ans and pass k to build().
	/*
	void getDists(int u, int p, int d, vector<int> &out) {
		out.push_back(d);
		for (int v : adj[u])
			if (v != p && !rmv[v])
				getDists(v, u, d+1, out);
	}

	void build(int u, int k) {
		int c = centroid(u, u, dfsSz(u));
		rmv[c] = 1;
		vector<int> freq(sub[u]);
		freq[0] = 1;
		for (int v : adj[c]) {
			if (!rmv[v]) {
				vector<int> dists;
				getDists(v, c, 1, dists);
				for (int d : dists)
					if (d <= k && k-d < sub[u])
						ans += freq[k-d];
				for (int d : dists)
					freq[d]++;
			}
		}
		for (int v : adj[c])
			if (!rmv[v])
				build(v, k);
	}
	*/
};
