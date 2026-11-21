#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/LiChaoTreeSparse.h"

const int BIG = 1e9;

int main() {
	srand(1);
	rep(it,0,500) { // small domain, same semantics as the dense tree
		int TL = -20 + rand() % 40, TR = TL + rand() % 60;
		int n = TR - TL + 1;
		LiChaoTreeSparse<true> tr(TL, TR);
		vi best(n, BIG);
		rep(op,0,50) {
			if (rand() % 2) {
				F f(rand() % 21 - 10, rand() % 41 - 20);
				tr.add(f);
				rep(x,0,n) best[x] = min(best[x], f.eval(TL + x));
			} else {
				int x = TL + rand() % n;
				F g = tr.get(x);
				if (best[x - TL] == BIG) assert(!g.exists);
				else { assert(g.exists); assert(g.eval(x) == best[x - TL]); }
			}
		}
	}

	rep(it,0,300) { // addOnRange on a sparse domain
		int TL = -30 + rand() % 60, TR = TL + rand() % 60;
		int n = TR - TL + 1;
		LiChaoTreeSparse<true> tr(TL, TR);
		vector<pii> range;
		vector<F> fs;
		rep(op,0,40) {
			if (rand() % 2) {
				int l = TL + rand() % n, r = TL + rand() % n;
				if (l > r) swap(l, r);
				F f(rand() % 21 - 10, rand() % 41 - 20);
				tr.addOnRange(f, l, r);
				range.push_back({l, r});
				fs.push_back(f);
			} else {
				int x = TL + rand() % n, want = BIG;
				rep(i,0,sz(fs))
					if (range[i].first <= x && x <= range[i].second)
						want = min(want, fs[i].eval(x));
				F g = tr.get(x);
				if (want == BIG) assert(!g.exists);
				else { assert(g.exists); assert(g.eval(x) == want); }
			}
		}
	}

	{ // sparsity: a huge domain with few insertions must not allocate 4*N nodes
		int TL = -1000000, TR = 1000000, N = TR - TL + 1;
		LiChaoTreeSparse<true> tr(TL, TR);
		rep(i,0,100) tr.add(F(rand() % 11 - 5, rand() % 1000 - 500));
		assert(tr.t.size() < 10000);
		assert(tr.t.size() < (size_t)N / 100);
		rep(it,0,1000) tr.get(TL + rand() % N);
	}
	cout << "Tests passed!" << endl;
}
