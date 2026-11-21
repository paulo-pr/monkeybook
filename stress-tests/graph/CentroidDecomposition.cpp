#include "../utilities/template.h"

#include "../../content/graph/CentroidDecomposition.h"

int main() {
	srand(2);
	rep(it,0,300) {
		int n = 1 + rand() % 40;
		vector<vi> adj(n);
		rep(v,1,n) {
			int p = rand() % v;
			adj[v].push_back(p);
			adj[p].push_back(v);
		}
		CentroidDecomposition cd(adj);
		vi painted(n, 0);
		rep(op,0,60) {
			int u = rand() % n;
			if (rand() % 2) { cd.paint(u); painted[u] = 1; continue; }
			pii got = cd.query(u);

			vi dist(n, -1);
			queue<int> q;
			q.push(u); dist[u] = 0;
			while (!q.empty()) {
				int x = q.front(); q.pop();
				for (int y : adj[x]) if (dist[y] < 0) dist[y] = dist[x]+1, q.push(y);
			}
			pii want(1e9, 1e9);
			rep(v,0,n) if (painted[v]) want = min(want, pii(dist[v], v));
			assert(got == want);
		}
	}
	cout << "Tests passed!" << endl;
}
