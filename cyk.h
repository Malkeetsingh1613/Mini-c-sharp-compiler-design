#ifndef CYK_H
#define CYK_H

#include "grammar.h"
#include <utility>
#include <vector>
#include <string>

using namespace std;

int cyk_count(const Grammar &g, const vector<string> &tokens);

pair<vector<string>, int> search_ambiguous(const Grammar &g,
                                           const vector<string> &alphabet,
                                           int max_len);

#endif 
