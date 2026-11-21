/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Suffix automaton of a string. Every substring is matched by exactly one
 *  state, so a state stands for an endpos class; the suffix link points to the class
 *  of the longest suffix that is not in the same class. Answers the number of
 *  distinct substrings, the longest common prefix with a pattern, the longest suffix
 *  of a prefix that occurs in the automaton, and the size of every endpos set.
 * Time: $O(N \log E)$ to build with a map, $O(N)$ per query; endpos sizes in $O(N \log N)$.
 * Status: tested
 */
#pragma once

struct SuffixAutomaton {
	struct State {
		int len, link;
		map<char, int> next; // array<int, 26> next{};
	};
	vector<int> prefix = {-1}; // what prefix of the string is at state i
	vector<State> st = {{0, -1}};
	int last = 0, cursuf = 0;

	bool exists(int v, char c) { return st[v].next.count(c); } // { return st[v].next[c-'a']; }
	int& next(int v, char c) { return st[v].next[c]; } // { return st[v].next[c-'a']; }

	void addLetter(char c) {
		int p = last;
		st.push_back({st[last].len+1, 0});
		last = sz(st)-1;
		prefix.push_back(cursuf++);
		while (p != -1 && !exists(p, c))
			next(p, c) = last, p = st[p].link;
		if (p == -1) return;
		int q = next(p, c);
		if (st[p].len+1 == st[q].len) { st[last].link = q; return; }
		int clone = sz(st);
		st.push_back({st[p].len+1, st[q].link, st[q].next});
		prefix.push_back(-1);
		st[q].link = st[last].link = clone;
		while (p != -1 && next(p, c) == q)
			next(p, c) = clone, p = st[p].link;
	}

	// longest common prefix of 'p' and any substring of 's'
	int lcp(string &p) {
		int v = 0, pi = 0;
		while (pi < sz(p) && exists(v, p[pi]))
			v = next(v, p[pi++]);
		return pi;
	}

	int distinctSubstringCount() {
		int ans = 0;
		for (int i = 1; i < sz(st); i++)
			ans += st[i].len - st[st[i].link].len;
		return ans;
	}

	// maxMatch[i]: longest suffix of s[0..i] that is a substring of the automaton
	vector<int> maxMatch(string &s) {
		int v = 0, matchSz = 0;
		vector<int> res(sz(s));
		for (int i = 0; i < sz(s); i++) {
			while (v && !exists(v, s[i]))
				v = st[v].link, matchSz = st[v].len;
			if (exists(v, s[i])) v = next(v, s[i]), matchSz++;
			res[i] = matchSz;
		}
		return res;
	}

	// returns the size of each endpos set after building the automaton in nlogn time.
	vector<int> endposSize() {
		vector<int> ret(sz(st)), states(sz(st)-1);
		iota(all(states), 1); // does not have the root
		sort(all(states), [&](int u, int v) { return st[u].len > st[v].len; });
		for (int u : states) {
			if (prefix[u] != -1) ret[u]++;
			ret[st[u].link] += ret[u];
		}
		return ret;
	}
};

// smallest cyclic shift of s
string smallestCyclicShift(string const &s) {
	SuffixAutomaton sa;
	for (char c : s) sa.addLetter(c);
	for (char c : s) sa.addLetter(c);
	int v = 0;
	string ans;
	for (int i = 0; i < sz(s); i++) {
		auto [c, next] = *sa.st[v].next.begin();
		ans += c;
		v = next;
	}
	return ans;
}
