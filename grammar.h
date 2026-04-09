#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

using RHS = vector<string>;
using RuleList = vector<RHS>;

struct Grammar {
    string start;
    unordered_map<string, RuleList> rules;

    unordered_set<string> nonterminals() const;
    unordered_set<string> terminals() const;
};

Grammar parse_cfg(const string &path);

#endif 
