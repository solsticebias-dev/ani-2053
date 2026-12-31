#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
typedef std::map<std::string, std::string> State;
static void cite(const State &s, std::set<std::string> &out) {
    for (const auto &e : s) out.insert(e.second);
}
int main() {
    size_t depth = 1;
    std::cin >> depth;
    State state;
    std::deque<State> undo, redo;
    std::set<std::string> alive;
    long long freed = 0, gesture = 0;
    std::string line;
    auto remember = [&]() {
        undo.push_back(state);
        if (undo.size() > depth) undo.pop_front();
    };
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string cmd, el, res;
        if (!(in >> cmd)) continue;
        long long current = 0;
        if (cmd == "AJOUTE" && in >> el >> res) {
            if (!state.count(el)) {
                remember();
                redo.clear();
                state[el] = res;
                alive.insert(res);
            }
        } else if (cmd == "SUPPRIME" && in >> el) {
            if (state.count(el)) {
                remember();
                redo.clear();
                state.erase(el);
            }
        } else if (cmd == "GLISSE" && in >> el >> current) {
            if (!state.count(el)) current = 0;
            else if (current != gesture) {
                remember();
                redo.clear();
            }
        } else if (cmd == "ANNULE" && !undo.empty()) {
            redo.push_back(state);
            state = undo.back();
            undo.pop_back();
        } else if (cmd == "REFAIT" && !redo.empty()) {
            remember();
            state = redo.back();
            redo.pop_back();
        }
        gesture = current;
        std::set<std::string> cited;
        cite(state, cited);
        for (const State &s : undo) cite(s, cited);
        for (const State &s : redo) cite(s, cited);
        for (auto it = alive.begin(); it != alive.end();) {
            if (cited.count(*it)) ++it;
            else {
                std::cout << "LIBERE " << *it << '\n';
                ++freed;
                it = alive.erase(it);
            }
        }
    }
    std::cout << "ELEMENTS " << state.size() << "\nANNULABLES " << undo.size() << "\nREFAISABLES " << redo.size()
              << "\nVIVANTES " << alive.size() << "\nLIBEREES " << freed << '\n';
}
