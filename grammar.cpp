#include "grammar.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <regex>
#include <cctype>
#include <algorithm>


using namespace std;


static string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}


static vector<string> split_tokens(const string &s) {
    vector<string> out;
    regex re("'[^']*'|\\S+");
    auto begin = sregex_iterator(s.begin(), s.end(), re);
    auto end = sregex_iterator();
    for (auto it = begin; it != end; ++it) {
        string tok = it->str();
        if (tok.size() >= 2 && tok.front() == '\'' && tok.back() == '\'')
            tok = tok.substr(1, tok.size() - 2);
        out.push_back(tok);
    }
    return out;
}


Grammar parse_cfg(const string &path) {
    ifstream in(path);
    if (!in) throw runtime_error("Cannot open grammar file: " + path);
    ostringstream sb;
    sb << in.rdbuf();
    string text = sb.str();

    text = regex_replace(text, regex("#.*"), "");//remove comments..

    istringstream lines(text);
    string ln;
    Grammar g;

    while (getline(lines, ln)) {
        ln = trim(ln);
        if (ln.empty()) continue;

        string prefix = ln.size() >= 6 ? ln.substr(0, 6) : ln;
        string lowerpref = prefix;
        transform(lowerpref.begin(), lowerpref.end(), lowerpref.begin(),
                 [](unsigned char c){ return tolower(c); });
        if (lowerpref == "start:") {
            size_t pos = ln.find(':');
            if (pos != string::npos) g.start = trim(ln.substr(pos + 1));
            continue;
        }

        size_t pos = ln.find("::=");
        if (pos == string::npos) continue;

        string left = trim(ln.substr(0, pos));
        string right = ln.substr(pos + 3);

        vector<string> alts;
        string cur;
        bool inq = false;
        for (size_t i = 0; i < right.size(); ++i) {
            char c = right[i];
            if (c == '\'') {
                inq = !inq;
                cur.push_back(c);
            } else if (c == '|' && !inq) {
                alts.push_back(trim(cur));
                cur.clear();
            } else {
                cur.push_back(c);
            }
        }
        if (!cur.empty()) alts.push_back(trim(cur));
        //tokenization start...
        for (auto &alt : alts) {
            if (alt.empty()) continue;
            auto toks = split_tokens(alt);
            RHS rhs;
            for (auto &t : toks) rhs.push_back(t);
            g.rules[left].push_back(rhs);
        }
    }

    if (g.start.empty()) throw runtime_error("Start symbol not declared (add: Start: S)");
    return g;
}


unordered_set<string> Grammar::nonterminals() const {
    unordered_set<string> s;
    for (auto &p : rules) s.insert(p.first);
    return s;
}


unordered_set<string> Grammar::terminals() const {
    unordered_set<string> s;
    for (auto &p : rules) {
        for (auto &rhs : p.second) {
            for (auto &sym : rhs) {
                if (!sym.empty() && isupper((unsigned char)sym[0])) continue;
                s.insert(sym);
            }
        }
    }
    return s;
}
