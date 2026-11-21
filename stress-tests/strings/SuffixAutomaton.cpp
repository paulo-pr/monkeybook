#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/strings/SuffixAutomaton.h"

int main() {
	srand(1);
	rep(it,0,500) {
		int n = 1 + rand() % 12;
		string s;
		rep(i,0,n) s += char('a' + rand() % 3);
		SuffixAutomaton sa;
		for (char c : s) sa.addLetter(c);

		set<string> subs;
		rep(i,0,n) rep(j,i+1,n+1) subs.insert(s.substr(i, j-i));
		assert(sa.distinctSubstringCount() == sz(subs));

		int m = 1 + rand() % 6;
		string p;
		rep(i,0,m) p += char('a' + rand() % 3);
		int wantLcp = 0;
		rep(k,1,m+1) if (subs.count(p.substr(0, k))) wantLcp = k;
		assert(sa.lcp(p) == wantLcp);

		string t;
		rep(i,0,n) t += char('a' + rand() % 3);
		vi mm = sa.maxMatch(t);
		rep(i,0,n) {
			int best = 0;
			rep(j,0,i+1) if (subs.count(t.substr(j, i-j+1))) best = max(best, i-j+1);
			assert(mm[i] == best);
		}
	}
	cout << "Tests passed!" << endl;
}
