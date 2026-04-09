#include "cnf.h"
#include <algorithm>
#include <stdexcept>
#include <sstream>

using namespace std;

static int fresh_counter = 0;

static string fresh(const string &base) {
    ++fresh_counter;
    return base + to_string(fresh_counter);
}

static void add_rhs_unique(unordered_map<string, vector<RHS>> &m, const string &A, const RHS &r) {
    auto &v = m[A];
    for (auto &ex : v) if (ex == r) return;
    v.push_back(r);
}


Grammar to_cnf(const Grammar &g) {
    Grammar out;
    out.start = g.start;

    unordered_map<string, string> term_map;
    unordered_map<string, vector<RHS>> new_rules;

    for (auto &p : g.rules) {
        const string &A = p.first;
        for (auto &rhs : p.second) {
            if (rhs.size() <= 1) {
                add_rhs_unique(new_rules, A, rhs);
                continue;
            }
            RHS new_rhs = rhs;
            for (size_t i = 0; i < new_rhs.size(); ++i) {
                const string &sym = new_rhs[i];
                if (!sym.empty() && isupper((unsigned char)sym[0])) continue;
                string T;
                auto it = term_map.find(sym);
                if (it != term_map.end()) T = it->second;
                else {
                    T = fresh("T");
                    term_map[sym] = T;
                    add_rhs_unique(new_rules, T, RHS{sym});
                }
                new_rhs[i] = T;
            }
            add_rhs_unique(new_rules, A, new_rhs);
        }
    }

    unordered_map<string, vector<RHS>> bin_rules;
    for (auto &p : new_rules) {
        const string &A = p.first;
        for (auto &rhs : p.second) {
            if (rhs.size() <= 2) {
                add_rhs_unique(bin_rules, A, rhs);

            } else {
                RHS cur = rhs;
                string left = A;
                while (cur.size() > 2) {
                    string B = fresh("Y");
                    RHS part{cur[0], B};
                    add_rhs_unique(bin_rules, left, part);
                    left = B;
                    cur.erase(cur.begin());
                }
                add_rhs_unique(bin_rules, left, cur);
            }
        }
    }

    unordered_map<string, vector<RHS>> rules_set = bin_rules;

    vector<pair<string, string>> unit_pairs;
    for (auto &p : rules_set) {
        for (auto &rhs : p.second) {
            if (rhs.size() == 1) {
                const string &sym = rhs[0];
                if (rules_set.count(sym)) unit_pairs.emplace_back(p.first, sym);
            }
        }
    }

    bool changed = true;
    while (changed) {
        changed = false;
        vector<pair<string, string>> to_add;
        for (auto &pr : unit_pairs) {
            const string &A = pr.first;
            const string &B = pr.second;
            for (auto &rhs : rules_set[B]) {
                if (rhs.size() == 1 && rules_set.count(rhs[0])) {
                    auto paircand = make_pair(A, rhs[0]);
                    if (find(unit_pairs.begin(), unit_pairs.end(), paircand) == unit_pairs.end() &&
                        find(to_add.begin(), to_add.end(), paircand) == to_add.end()) {
                        to_add.push_back(paircand);
                    }
                } else {
                    auto &vA = rules_set[A];
                    bool exists = false;
                    for (auto &ex : vA) if (ex == rhs) { exists = true; break; }
                    if (!exists) {
                        vA.push_back(rhs);
                        changed = true;
                    }
                }
            }
        }
        if (!to_add.empty()) {
            for (auto &x : to_add) unit_pairs.push_back(x);
            changed = true;
        }
    }

    out.rules.clear();
    for (auto &p : rules_set) {
        for (auto &rhs : p.second) out.rules[p.first].push_back(rhs);
    }

    return out;
}
