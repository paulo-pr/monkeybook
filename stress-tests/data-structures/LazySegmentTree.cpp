#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/LazySegmentTree.h"

int main() {
	const int N = 8;
	SegTree st;
	vi v(N);
	rep(it,0,300000) {
		int l = rand() % N, r = rand() % N;
		if (l > r) swap(l, r);
		int op = rand() % 3;
		if (op == 0) {
			int x = rand() % 21 - 10;
			st.sumUpdate(l, r, x);
			rep(i,l,r+1) v[i] += x;
		} else if (op == 1) {
			int x = rand() % 21 - 10;
			st.setUpdate(l, r, x);
			rep(i,l,r+1) v[i] = x;
		} else {
			ll want = 0;
			rep(i,l,r+1) want += v[i];
			assert(st.query(l, r) == want);
		}
	}
	cout << "Tests passed!" << endl;
}
