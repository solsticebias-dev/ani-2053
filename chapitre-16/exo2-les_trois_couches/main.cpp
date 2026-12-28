#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Line {
    std::string kind, a, b;
};

int main() {
    std::map<std::string, int> layer;
    std::vector<Line> checks;
    std::string text;
    while (std::getline(std::cin, text)) {
        std::istringstream in(text);
        Line l;
        if (!(in >> l.kind >> l.a >> l.b)) continue;
        if (l.kind == "COMPOSANT") layer[l.a] = std::stoi(l.b);
        else checks.push_back(l);
    }

    int up = 0, guard = 0, unknown = 0;
    std::vector<std::string> review;
    std::set<std::string> listed;
    for (const Line &l : checks) {
        std::string verdict = "OK";
        bool known = layer.count(l.a) > 0;
        if (l.kind == "UTILISE") {
            if (!known || !layer.count(l.b)) verdict = "INCONNU";
            else if (layer[l.a] < layer[l.b]) verdict = "MONTEE";
        } else {
            if (!known) verdict = "INCONNU";
            else if (layer[l.a] < 3) verdict = "GARDE_FOU";
        }
        if (verdict == "INCONNU") ++unknown;
        if (verdict == "MONTEE") ++up;
        if (verdict == "GARDE_FOU") ++guard;
        if ((verdict == "MONTEE" || verdict == "GARDE_FOU") && listed.insert(l.a).second)
            review.push_back(l.a);
        std::cout << l.kind << ' ' << l.a << ' ' << l.b << ' ' << verdict << '\n';
    }

    int count[4] = {0, 0, 0, 0};
    for (const auto &c : layer)
        if (c.second >= 1 && c.second <= 3) ++count[c.second];
    std::cout << "COUCHE1 " << count[1] << "\nCOUCHE2 " << count[2] << "\nCOUCHE3 " << count[3]
              << "\nMONTEES " << up << "\nGARDE_FOU " << guard << "\nINCONNUS " << unknown
              << "\nA_REVOIR";
    if (review.empty()) std::cout << " AUCUN";
    for (const std::string &r : review) std::cout << ' ' << r;
    std::cout << '\n';
}
