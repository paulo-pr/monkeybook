#include "../utilities/template.h"

#include "../../content/graph/DSUOnTree.h"

int main() {
	srand(5);
	rep(it,0,300) {
		int n = 1 + rand() % 30;
		vector<vi> adj(n);
		vi par(n, -1);
		rep(v,1,n) {
			int p = rand() % v;
			par[v] = p;
			adj[v].push_back(p);
			adj[p].push_back(v);
		}
		vi col(n);
		rep(i,0,n) col[i] = rand() % 4;

		map<int, int> freq;
		vi got(n);
		auto add = [&](int u) { freq[col[u]]++; };
		auto rmv = [&](int) { freq.clear(); };
		auto answer = [&](int u) { got[u] = sz(freq); };

		vector<vi> adj2 = adj;
		DSUOnTree dsu(adj2, add, rmv, answer);

		rep(u,0,n) { // subtree of u = vertices whose parent chain reaches u
			vi seen(4, 0);
			int cnt = 0;
			rep(x,0,n) {
				int y = x;
				while (y != -1 && y != u) y = par[y];
				if (y == u && !seen[col[x]]) seen[col[x]] = 1, cnt++;
			}
			assert(got[u] == cnt);
		}
	}
	cout << "Tests passed!" << endl;
}
