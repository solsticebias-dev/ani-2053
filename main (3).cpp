#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

typedef std::pair<std::string, std::string> Key;

struct Link {
    std::string from;
    bool faulty;
};

int main() {
    std::string policy, word;
    std::cin >> policy;
    std::vector<std::string> nodes;
    std::set<std::string> known;
    std::map<Key, std::string> inputs, outputs;
    std::set<Key> conversions;
    std::map<Key, Link> links;

    while (std::cin >> word) {
        if (word == "NOEUD") {
            std::string n;
            std::cin >> n;
            nodes.push_back(n);
            known.insert(n);
        } else if (word == "ENTREE" || word == "SORTIE") {
            std::string n, s, t;
            std::cin >> n >> s >> t;
            (word == "ENTREE" ? inputs : outputs)[Key(n, s)] = t;
        } else if (word == "CONVERSION") {
            std::string a, b;
            std::cin >> a >> b;
            conversions.insert(Key(a, b));
        } else if (word == "LIER") {
            std::string a, s, b, e, result;
            std::cin >> a >> s >> b >> e;
            Key from(a, s), to(b, e);
            bool fault = false;
            if (!known.count(a) || !known.count(b)) result = "REFUSE NOEUD_INCONNU";
            else if (a == b) result = "REFUSE MEME_NOEUD";
            else if (!outputs.count(from) || !inputs.count(to)) {
                if (inputs.count(from) || outputs.count(to)) result = "REFUSE SENS";
                else result = "REFUSE PRISE_INCONNUE";
            } else {
                fault = outputs[from] != inputs[to] && !conversions.count(Key(outputs[from], inputs[to]));
                if (fault && policy == "EMPECHER") result = "REFUSE TYPE";
                else {
                    std::set<std::string> seen;
                    std::vector<std::string> todo(1, b);
                    bool loop = false;
                    while (!todo.empty() && !loop) {
                        std::string cur = todo.back();
                        todo.pop_back();
                        if (cur == a) loop = true;
                        for (const auto &l : links)
                            if (l.second.from == cur && seen.insert(l.first.first).second)
                                todo.push_back(l.first.first);
                    }
                    if (loop) result = "REFUSE BOUCLE";
                    else {
                        result = (fault && policy == "SIGNALER") ? "ROUGE" : "ACCEPTE";
                        if (links.count(to)) result += " REMPLACE";
                        links[to] = Link{a, fault};
                    }
                }
            }
            std::cout << "LIER " << a << ' ' << s << ' ' << b << ' ' << e << ' ' << result << '\n';
        }
    }

    size_t faulty = 0;
    for (const auto &l : links)
        if (l.second.faulty) ++faulty;
    std::cout << "LIENS " << links.size() << "\nFAUTIFS " << faulty
              << "\nSIGNALES " << (policy == "SIGNALER" ? faulty : 0) << "\nORDRE";
    if (nodes.empty()) std::cout << " AUCUN";
    std::set<std::string> written;
    bool progress = true;
    while (written.size() < nodes.size() && progress) {
        progress = false;
        for (const std::string &n : nodes) {
            if (written.count(n)) continue;
            bool ready = true;
            for (const auto &l : links)
                if (l.first.first == n && !written.count(l.second.from)) ready = false;
            if (ready) {
                written.insert(n);
                std::cout << ' ' << n;
                progress = true;
            }
        }
    }
    std::cout << "\nEXECUTION " << (faulty ? "ECHEC" : "OK") << '\n';
}
