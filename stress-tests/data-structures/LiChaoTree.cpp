#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/LiChaoTree.h"

const int BIG = 1e9;

int main() {
	srand(1);
	rep(it,0,2000) { // min queries, add over the whole domain
		int n = 1 + rand() % 15;
		LiChaoTree<true> tr(n);
		vi best(n, BIG);
		rep(op,0,60) {
			if (rand() % 2) {
				F f(rand() % 21 - 10, rand() % 41 - 20);
				tr.add(f);
				rep(x,0,n) best[x] = min(best[x], f.eval(x));
			} else {
				int x = rand() % n;
				F g = tr.get(x);
				if (best[x] == BIG) assert(!g.exists);
				else { assert(g.exists); assert(g.eval(x) == best[x]); }
			}
		}
	}

	rep(it,0,1000) { // max queries
		int n = 1 + rand() % 10;
		LiChaoTree<false> tr(n);
		vi best(n, -BIG);
		rep(op,0,40) {
			if (rand() % 2) {
				F f(rand() % 21 - 10, rand() % 41 - 20);
				tr.add(f);
				rep(x,0,n) best[x] = max(best[x], f.eval(x));
			} else {
				int x = rand() % n;
				F g = tr.get(x);
				if (best[x] == -BIG) assert(!g.exists);
				else { assert(g.exists); assert(g.eval(x) == best[x]); }
			}
		}
	}

	rep(it,0,1000) { // addOnRange
		int n = 1 + rand() % 12;
		LiChaoTree<true> tr(n);
		vector<pair<int, F>> added; // (qr, f) with (ql, qr) stored below
		vector<pii> range;
		rep(op,0,40) {
			if (rand() % 2) {
				int l = rand() % n, r = rand() % n;
				if (l > r) swap(l, r);
				F f(rand() % 21 - 10, rand() % 41 - 20);
				tr.addOnRange(f, l, r);
				range.push_back({l, r});
				added.push_back({0, f});
			} else {
				int x = rand() % n, want = BIG;
				rep(i,0,sz(added)) {
					pii q = range[i];
					if (q.first <= x && x <= q.second) want = min(want, added[i].second.eval(x));
				}
				F g = tr.get(x);
				if (want == BIG) assert(!g.exists);
				else { assert(g.exists); assert(g.eval(x) == want); }
			}
		}
	}
	cout << "Tests passed!" << endl;
}
