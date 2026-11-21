/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: DSU on tree ("sack"): answers a query on every subtree by keeping the
 *  heavy child's data and re-adding the light subtrees. add(u) adds u to the current
 *  table, rmv(u) is called on the vertices being cleared (it may wipe the whole
 *  table), and answer(u) must store the answer for u's subtree.
 * Time: $O(N \log N)$, assuming add and rmv are $O(1)$.
 * Status: tested
 */
#pragma once

template <class Add, class Rmv, class Answer>
struct DSUOnTree {
	int n, timer = 0;
	vector<vector<int>> adj;
	vector<int> sub, tin, tour;
	Add add; Rmv rmv; Answer answer;

	DSUOnTree(vector<vector<int>> &adj, Add add, Rmv rmv, Answer answer)
		: n(sz(adj)), adj(adj), sub(n, 1), tin(n), tour(n),
		  add(add), rmv(rmv), answer(answer) { dfs1(0); dfs2(0); }

	void dfs1(int u, int p = -1) {
		tin[u] = timer++;
		tour[tin[u]] = u;
		for (int &v : adj[u]) {
			if (v == p) swap(v, adj[u].back());
			if (v == p) continue;
			dfs1(v, u);
			sub[u] += sub[v];
			if (sub[v] > sub[adj[u][0]])
				swap(v, adj[u][0]);
		}
		if (sz(adj[u]) && adj[u].back() == p) adj[u].pop_back();
	}

	void dfs2(int u) {
		for (int v : adj[u]) {
			if (v != adj[u][0]) {
				dfs2(v);
				for (int pos = tin[v]; pos < tin[v]+sub[v]; pos++)
					rmv(tour[pos]);
			}
		}
		for (int v : adj[u]) {
			if (v == adj[u][0]) dfs2(v);
			else for (int pos = tin[v]; pos < tin[v]+sub[v]; pos++)
				add(tour[pos]);
		}
		add(u); answer(u);
	}
};
