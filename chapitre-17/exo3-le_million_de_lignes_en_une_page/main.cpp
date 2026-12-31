#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>
struct Module { std::string name; int layer; long long lines; };
int main() {
    const std::string layers[5] = {"FONDATION", "SYSTEME", "EXECUTION", "MOTEUR", "APPLICATION"};
    size_t n = 0, k = 0, deps = 0;
    std::cin >> n >> k;
    std::vector<Module> mods(n);
    std::map<std::string, int> layerOf;
    long long number[5] = {0, 0, 0, 0, 0}, size[5] = {0, 0, 0, 0, 0}, total = 0, sum = 0;
    for (Module &m : mods) {
        std::string l;
        std::cin >> m.name >> l >> m.lines;
        m.layer = 0;
        for (int i = 0; i < 5; ++i)
            if (l == layers[i]) m.layer = i;
        layerOf[m.name] = m.layer;
        ++number[m.layer];
        size[m.layer] += m.lines;
        total += m.lines;
    }
    std::cin >> deps;
    std::vector<std::string> back;
    int off = 0;
    for (size_t i = 0; i < deps; ++i) {
        std::string a, b;
        std::cin >> a >> b;
        if (!layerOf.count(a) || !layerOf.count(b)) ++off;
        else if (layerOf[a] < layerOf[b]) back.push_back(a + ">" + b);
    }
    for (int i = 0; i < 5; ++i) std::cout << layers[i] << ' ' << number[i] << ' ' << size[i] << '\n';
    std::cout << "TOTAL " << n << ' ' << total << "\nPLUS_GROS";
    std::sort(mods.begin(), mods.end(), [](const Module &a, const Module &b) {
        return a.lines != b.lines ? a.lines > b.lines : a.name < b.name;
    });
    const size_t shown = std::min(k, mods.size());
    for (size_t i = 0; i < shown; ++i) {
        std::cout << ' ' << mods[i].name;
        sum += mods[i].lines;
    }
    if (!shown) std::cout << " AUCUN";
    std::cout << "\nPART " << (total ? sum * 100 / total : 0) << "\nA_REBOURS " << back.size();
    for (const std::string &b : back) std::cout << ' ' << b;
    std::cout << "\nHORS_CARTE " << off << '\n';
}
