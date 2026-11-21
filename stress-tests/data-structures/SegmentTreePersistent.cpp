#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/SegmentTreePersistent.h"

int main() {
	srand(6);
	rep(it,0,500) {
		int n = 1 + rand() % 10;
		vector<vi> adj(n);
		vi par(n, -1), depth(n);
		rep(v,1,n) {
			int p = rand() % v;
			par[v] = p;
			depth[v] = depth[p] + 1;
			adj[p].push_back(v);
			adj[v].push_back(p);
		}
		int maxVal = 5;
		vi c(n);
		rep(i,0,n) c[i] = rand() % (maxVal + 1);

		PathSegmentTree t(c, adj, maxVal);
		rep(q,0,20) {
			int u = rand() % n, v = rand() % n;
			int a = u, b = v;
			while (depth[a] > depth[b]) a = par[a];
			while (depth[b] > depth[a]) b = par[b];
			while (a != b) a = par[a], b = par[b];
			int lca = a;

			vi path;
			for (int x = u; x != lca; x = par[x]) path.push_back(c[x]);
			for (int x = v; x != lca; x = par[x]) path.push_back(c[x]);
			path.push_back(c[lca]);
			sort(all(path));
			int k = 1 + rand() % sz(path);
			assert(t.kth(u, v, lca, k) == path[k-1]);
		}
	}
	cout << "Tests passed!" << endl;
}
