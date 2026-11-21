#include "../utilities/template.h"

#include "../../content/data-structures/DynamicConnectivity.h"

struct RollbackDSU {
	vi p, r; vector<pii> hist; int comps;
	RollbackDSU(int n) : p(n), r(n, 1), comps(n) { iota(all(p), 0); }
	int find(int x) { while (p[x] != x) x = p[x]; return x; }
	void unite(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return (void) hist.push_back({-1, -1});
		if (r[a] < r[b]) swap(a, b);
		hist.push_back({a, b});
		p[b] = a, r[a] += r[b], comps--;
	}
	void undo() {
		auto [a, b] = hist.back(); hist.pop_back();
		if (a < 0) return;
		p[b] = b, r[a] -= r[b], comps++;
	}
};

int main() {
	srand(3);
	rep(it,0,300) {
		int q = 1 + rand() % 12, n = 1 + rand() % 6, m = rand() % 8;
		vector<array<int, 2>> ed(m);
		vector<pii> when(m);
		rep(i,0,m) {
			ed[i] = {rand() % n, rand() % n};
			int l = rand() % q, r = rand() % q;
			if (l > r) swap(l, r);
			when[i] = {l, r};
		}

		DynaCon<int> dc(q);
		rep(i,0,m) dc.add(when[i].first, when[i].second, i);

		RollbackDSU dsu(n);
		vi got(q, -1);
		int t = 0;
		auto addItem = [&](int id) { dsu.unite(ed[id][0], ed[id][1]); };
		auto undo = [&]() { dsu.undo(); };
		auto answer = [&]() { got[t++] = dsu.comps; };
		dc.solve(addItem, undo, answer);

		rep(t,0,q) {
			RollbackDSU brute(n);
			rep(i,0,m) if (when[i].first <= t && t <= when[i].second)
				brute.unite(ed[i][0], ed[i][1]);
			assert(got[t] == brute.comps);
		}
	}
	cout << "Tests passed!" << endl;
}
