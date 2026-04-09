#include "cyk.h"
#include <unordered_map>
#include <tuple>
#include <iostream>

using namespace std;

int cyk_count(const Grammar &grammar, const vector<string> &tokens) {
    int n = (int)tokens.size();
    if (n == 0) return 0;

    unordered_map<string, vector<string>> term_rules;
    struct Bin { string A, B, C; };
    vector<Bin> bin_rules;

    for (auto &p : grammar.rules) {
        const string &A = p.first;
        for (auto &rhs : p.second) {
            if (rhs.size() == 1 && (!rhs[0].empty() && !isupper((unsigned char)rhs[0][0]))) {
                term_rules[rhs[0]].push_back(A);
            } else if (rhs.size() == 2 &&
                       !rhs[0].empty() && !rhs[1].empty() &&
                       isupper((unsigned char)rhs[0][0]) &&
                       isupper((unsigned char)rhs[1][0])) {
                bin_rules.push_back({A, rhs[0], rhs[1]});
            }
        }
    }

    vector<vector<unordered_map<string, long long>>> table;
    table.assign(n, vector<unordered_map<string, long long>>(n+1));

    for (int i = 0; i < n; ++i) {
        auto it = term_rules.find(tokens[i]);
        if (it != term_rules.end()) {
            for (auto &A : it->second) table[i][1][A] += 1;
        }
    }

    for (int l = 2; l <= n; ++l) {
        for (int i = 0; i + l <= n; ++i) {
            unordered_map<string, long long> accum;
            for (int split = 1; split < l; ++split) {
                auto &left = table[i][split];
                auto &right = table[i + split][l - split];
                if (left.empty() || right.empty()) continue;
                for (auto &br : bin_rules) {
                    auto itL = left.find(br.B);
                    if (itL == left.end()) continue;
                    auto itR = right.find(br.C);
                    if (itR == right.end()) continue;
                    long long add = itL->second * itR->second;
                    accum[br.A] += add;
                }
            }
            table[i][l] = move(accum);
        }
    }

    auto it = table[0][n].find(grammar.start);
    if (it == table[0][n].end()) return 0;
    long long val = it->second;
    if (val > INT_MAX) return INT_MAX;
    return (int)val;
}

static bool generate_and_test(const Grammar &g, const vector<string> &alphabet, int L,
                              vector<int> &idxs, int pos, pair<vector<string>, int> &out) {
    if (pos == L) {
        vector<string> tok(L);
        for (int i = 0; i < L; ++i) tok[i] = alphabet[idxs[i]];
        int c = cyk_count(g, tok);
        if (c > 1) { out.first = tok; out.second = c; return true; }
        return false;
    }
    for (size_t i = 0; i < alphabet.size(); ++i) {
        idxs[pos] = (int)i;
        if (generate_and_test(g, alphabet, L, idxs, pos + 1, out)) return true;
    }
    return false;
}

pair<vector<string>, int> search_ambiguous(const Grammar &g, const vector<string> &alphabet, int max_len) {
    for (int L = 1; L <= max_len; ++L) {
        vector<int> idxs(L, 0);
        pair<vector<string>, int> out;
        if (generate_and_test(g, alphabet, L, idxs, 0, out)) return out;
    }
    return {{}, 0};
}

