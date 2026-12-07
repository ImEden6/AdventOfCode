#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

using namespace std;

struct Equation {
    map<string, int> terms;
    int x, y;
};

map<string, Equation> parents;
bool progress = true;

Equation reduce(const Equation& e) {
    Equation out = { {}, e.x, e.y };
    for (auto [name, factor] : e.terms) {
        string root = name;
        while (parents.count(root)) {
            const Equation& step = parents[root];
            out.x -= factor * step.x;
            out.y -= factor * step.y;
            root = step.terms.begin()->first;
        }
        out.terms[root] += factor;
    }
    out.terms.erase("");
    erase_if(out.terms, [](const auto& term) { return term.second == 0; });
    return out;
}

void apply(const Equation& e) {
    Equation r = reduce(e);
    if (r.terms.empty() || r.terms.size() > 2) {
        return;
    }
    auto [name, factor] = *r.terms.begin();
    string other = "";
    if (r.terms.size() == 2) {
        if (r.terms.rbegin()->second != -factor) {
            return;
        }
        other = r.terms.rbegin()->first;
    }
    parents[name] = { { { other, 1 } }, r.x / factor, r.y / factor };
    progress = true;
}

int main() {
    ifstream input("../inputs/dayseven.txt");
    string line;

    vector<Equation> equations;

    while (getline(input, line)) {
        string name, word1, word2, word3, word4, word5;
        stringstream ss(line);
        ss >> name >> word1 >> word2 >> word3 >> word4 >> word5;

        int x = 0, y = 0;
        char comma;
        Equation e;

        if (word2 == "at") {
            stringstream(word3) >> x >> comma >> y;
            e.terms[name]++;
        }
        else if (word2 == "between") {
            e.terms[name] += 2;
            e.terms[word3]--;
            e.terms[word5]--;
        }
        else {
            stringstream(word2) >> x >> comma >> y;
            e.terms[name]++;
            e.terms[word4]--;
        }

        e.x = x;
        e.y = y;
        equations.push_back(e);
    }

    while (progress) {
        progress = false;

        for (const Equation& e : equations) {
            apply(e);
        }

        for (size_t i = 0; i < equations.size(); i++) {
            Equation p = reduce(equations[i]);
            if (p.terms.empty()) {
                continue;
            }
            for (size_t j = i + 1; j < equations.size(); j++) {
                Equation difference = p;
                Equation q = reduce(equations[j]);
                for (auto [name, factor] : q.terms) {
                    difference.terms[name] -= factor;
                }
                difference.x -= q.x;
                difference.y -= q.y;
                apply(difference);
            }
        }
    }

    for (const string name : { "SHOVEL", "X" }) {
        Equation r = reduce({ { { name, 1 } }, 0, 0 });
        if (r.terms.empty()) {
            cout << name << ": " << -r.x << ',' << -r.y << '\n';
        }
        else {
            cout << name << ": UNKNOWN\n";
        }
    }

    return 0;
}
