#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/data-structures/WaveletTree.h"

int main() {
	rep(it,0,2000) {
		int E = 1 + rand() % 20;
		int EL = -10 + rand() % 21;
		int ER = EL + E - 1;
		int n = rand() % 25;
		vi a(n);
		rep(i,0,n) a[i] = EL + rand() % E;
		WaveletTree wt(a, EL, ER);
		if (!n) continue;
		rep(q,0,30) {
			int ql = rand() % n, qr = rand() % n;
			if (ql > qr) swap(ql, qr);
			vi b(a.begin() + ql, a.begin() + qr + 1);
			sort(all(b));
			int k = 1 + rand() % sz(b);
			assert(wt.kth(k, ql, qr) == b[k-1]);
			int small = EL + rand() % E, big = EL + rand() % E;
			if (small > big) swap(small, big);
			int cnt = 0;
			rep(i,ql,qr+1) cnt += small <= a[i] && a[i] <= big;
			assert(wt.countOnRange(small, big, ql, qr) == cnt);
		}
	}
	cout << "Tests passed!" << endl;
}
