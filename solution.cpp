#include <bits/stdc++.h>
using namespace std;

class CashFlowMinimizer {
private:
    int dfs(int start, vector<long long>& debt) {
        while (start < debt.size() && debt[start] == 0)
            start++;

        if (start == debt.size())
            return 0;

        int ans = INT_MAX;

        unordered_set<long long> used;

        for (int i = start + 1; i < debt.size(); i++) {

            if (debt[start] * debt[i] < 0 &&
                used.find(debt[i]) == used.end()) {
                used.insert(debt[i]);
                debt[i] += debt[start];
                ans = min(ans, 1 + dfs(start + 1, debt));
                debt[i] -= debt[start];

                if (debt[i] + debt[start] == 0)
                    break;
            }
        }

        return ans;
    }

    bool buildSolution(
        int start,
        vector<long long>& debt,
        vector<string>& names,
        int remaining,
        vector<tuple<string,string,long long>>& result
    ) {

        while (start < debt.size() && debt[start] == 0)
            start++;

        if (start == debt.size())
            return remaining == 0;

        unordered_set<long long> used;

        for (int i = start + 1; i < debt.size(); i++) {

            if (debt[start] * debt[i] < 0 &&
                used.find(debt[i]) == used.end()) {
                used.insert(debt[i]);
                long long transfer =
                    min(llabs(debt[start]), llabs(debt[i]));

                bool startPays = debt[start] < 0;

                debt[i] += debt[start];
                if (dfs(start + 1, debt) == remaining - 1) {
                    if (startPays)
                        result.push_back(
                            {names[start], names[i], transfer});
                    else
                        result.push_back(
                            {names[i], names[start], transfer});

                    if (buildSolution(
                            start + 1,
                            debt,
                            names,
                            remaining - 1,
                            result))
                        return true;

                    result.pop_back();
                }

                debt[i] -= debt[start];
            }
        }
        return false;
    }

public:
    vector<tuple<string,string,long long>>
    minimizeCashFlow(
        vector<tuple<string,string,long long>>& transactions
    ) {

        unordered_map<string,long long> balance;

        for (auto& t : transactions) {
            string from, to;
            long long amt;
            tie(from, to, amt) = t;
            balance[from] -= amt;
            balance[to] += amt;
        }

        vector<long long> debt;
        vector<string> names;

        for (auto& p : balance) {
            if (p.second != 0) {
                names.push_back(p.first);
                debt.push_back(p.second);
            }
        }

        vector<long long> temp = debt;

        int minimumTransactions = dfs(0, temp);

        vector<tuple<string,string,long long>> result;

        buildSolution(
            0,
            debt,
            names,
            minimumTransactions,
            result
        );

        return result;
    }
};

int main() {

    vector<tuple<string,string,long long>> transactions = {
        {"Tom","Jerry",1000},
        {"Jerry","Spike",1000},
        {"Spike","Tom",500}
    };

    CashFlowMinimizer solver;

    auto ans = solver.minimizeCashFlow(transactions);

    cout << "Optimized Transactions:\n";

    for (auto& t : ans) {
        string from, to;
        long long amt;

        tie(from,to,amt) = t;

        cout << from
             << " pays "
             << to
             << " : "
             << amt
             << "\n";
    }

    return 0;
}