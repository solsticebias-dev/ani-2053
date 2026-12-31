#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
int main() {
    const std::string sec[5] = {"FAIT", "POSSEDE", "ENTREES", "PIEGES", "DETTES"};
    std::map<std::string, int> count, asked;
    std::vector<std::string> bad, forgot;
    std::set<std::string> listed;
    int ok = 0, q = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string kind, a, id, nature, proof;
        if (!(in >> kind >> a)) continue;
        if (kind == "AFFIRMATION" && in >> id >> nature >> proof) {
            ++count[a];
            if (proof == "MESURE" || (proof == "LU" && nature == "PHRASE")) ++ok;
            else bad.push_back(id);
        } else if (kind == "LISTE") listed.insert(a);
        else if (kind == "QUESTION") { ++q; ++asked[a]; }
    }
    bool incomplete = false;
    for (const std::string &s : sec) {
        std::cout << s << ' ' << count[s] << '\n';
        if (!count[s]) incomplete = true;
    }
    for (const std::string &u : bad)
        if (!listed.count(u)) forgot.push_back(u);
    std::cout << "VERIFIEES " << ok << "\nNON_VERIFIEES " << bad.size();
    for (const std::string &u : bad) std::cout << ' ' << u;
    std::cout << "\nOUBLIEES " << forgot.size();
    for (const std::string &u : forgot) std::cout << ' ' << u;
    std::cout << "\nQUESTIONS " << q << "\nA_REPRENDRE";
    bool any = false;
    for (const std::string &s : sec)
        if (asked[s] > 0) { std::cout << ' ' << s; any = true; }
    if (!any) std::cout << " AUCUNE";
    std::cout << "\nVERDICT "
              << (incomplete ? "INCOMPLET" : !forgot.empty() ? "OUBLIS" : q ? "A_CORRIGER" : "UTILISABLE") << '\n';
}
