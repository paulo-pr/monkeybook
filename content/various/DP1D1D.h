/**
 * Author: dunno
 * Date: dunno
 * License: CC0
 * Source: dunno
 * Description: Solves dp[i] = min over j < i of dp[j] + C(j+1, i) for i = 1..n,
 *  assuming the optimal j is non-decreasing, which holds when C satisfies the
 *  quadrangle inequality. C takes one-indexed range bounds. If the recurrence has a
 *  term depending only on i, fold it into C: C(j, i) = Constant(i) + (rest).
 * Time: $O(N \log N)$.
 * Status: tested
 */
#pragma once

template <class C>
vector<int> solve(int n, C &cost) {
	deque<array<int, 3>> q = {{0, 1, n}};
	vector<int> dp(n+1);
	auto eval = [&](int j, int i) { return dp[j] + cost(j+1, i); };

	for (int i = 1; i <= n; i++) {
		while (q.front()[2] < i) q.pop_front();
		dp[i] = eval(q.front()[0], i);
		while (!q.empty() && eval(i, q.back()[1]) < eval(q.back()[0], q.back()[1]))
			q.pop_back();
		if (q.empty()) { q.push_back({i, 1, n}); continue; }
		int l = q.back()[1], r = q.back()[2]+1;
		while (l < r) {
			int m = (l+r)/2;
			if (eval(i, m) < eval(q.back()[0], m)) r = m;
			else l = m+1;
		}
		if (r <= n) {
			q.back()[2] = r-1;
			q.push_back({i, r, n});
		}
	}
	return dp;
}
