#include "../utilities/template.h"

#include "../../content/various/DP1D1D.h"

int main() {
	srand(4);
	rep(it,0,300) {
		int n = 1 + rand() % 40;
		auto cost = [](int j, int i) { return (i-j)*(i-j); }; // convex, one-indexed
		vi dp = solve(n, cost);
		vi brute(n+1, 1e9);
		brute[0] = 0;
		rep(i,1,n+1) rep(j,0,i)
			brute[i] = min(brute[i], brute[j] + cost(j+1, i));
		rep(i,1,n+1) assert(dp[i] == brute[i]);
	}
	cout << "Tests passed!" << endl;
}
