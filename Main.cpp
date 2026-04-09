#include <iostream>
#include <cstring>
#include <algorithm>
#include "grammar.h"
#include "cnf.h"
#include "cyk.h"

using namespace std;

static void print_usage() {
    cout << "Usage: ambiguity_checker --grammar PATH [--max-len N] [--alphabet a,b]\n";
}

int main(int argc, char **argv) {
    string grammar_path;
    int max_len = 6;
    string alphabet_arg;

    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        if (a == "--grammar" && i + 1 < argc) grammar_path = argv[++i];
        else if (a == "--max-len" && i + 1 < argc) max_len = stoi(argv[++i]);
        else if (a == "--alphabet" && i + 1 < argc) alphabet_arg = argv[++i];
        else { print_usage(); return 1; }
    }

    if (grammar_path.empty()) { print_usage(); return 1; }

    try {
        Grammar g = parse_cfg(grammar_path);
        cout << "Loaded grammar with start " << g.start << "\n";
        Grammar cnf = to_cnf(g);
        cout << "Converted to CNF (approx)\n";

        vector<string> alphabet;

        if (!alphabet_arg.empty()) {
            size_t pos = 0;
            while (pos < alphabet_arg.size()) {
                auto comma = alphabet_arg.find(',', pos);
                if (comma == string::npos) comma = alphabet_arg.size();
                string tok = alphabet_arg.substr(pos, comma - pos);
                size_t a = tok.find_first_not_of(" \t");
                if (a != string::npos) tok = tok.substr(a);
                size_t b = tok.find_last_not_of(" \t");
                if (b != string::npos) tok = tok.substr(0, b + 1);
                if (!tok.empty()) alphabet.push_back(tok);
                pos = comma + 1;
            }
        } else {
            auto terms = cnf.terminals();
            for (auto &t : terms) alphabet.push_back(t);
            sort(alphabet.begin(), alphabet.end());
        }

        cout << "Testing alphabet:";
        for (auto &t : alphabet) cout << " " << t;
        cout << "\n";

        auto witness = search_ambiguous(cnf, alphabet, max_len);

        if (!witness.first.empty()) {
            cout << "Ambiguity witness found: ";
            for (size_t i = 0; i < witness.first.size(); ++i) {
                if (i) cout << " ";
                cout << witness.first[i];
            }
            cout << " — " << witness.second << " parses\n";
        } else {
            cout << "No ambiguous witness found up to length " << max_len << ". This is NOT a proof of unambiguity.\n";
        }

    } catch (const exception &e) {
        cerr << "Error: " << e.what() << "\n";
        return 2;
    }

    return 0;
}
