#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
typedef std::vector<std::string> List;
static void print(const char *label, const List &v) {
    std::cout << label;
    if (v.empty()) std::cout << " AUCUN";
    for (const std::string &s : v) std::cout << ' ' << s;
    std::cout << '\n';
}
int main() {
    size_t n = 0;
    std::cin >> n;
    std::map<std::string, List> deps;
    for (size_t i = 0; i < n; ++i) {
        std::string name, d;
        size_t k = 0;
        std::cin >> name >> k;
        deps[name];
        for (size_t j = 0; j < k; ++j) { std::cin >> d; deps[name].push_back(d); }
    }
    int external = 0;
    std::set<std::string> used;
    for (auto &m : deps) {
        List in;
        for (const std::string &d : m.second) {
            if (deps.count(d)) { in.push_back(d); used.insert(d); }
            else ++external;
        }
        m.second = in;
    }
    List order, bases, tops, blocked;
    std::map<std::string, int> height;
    bool progress = true;
    while (progress) {
        progress = false;
        for (const auto &m : deps) {
            if (height.count(m.first)) continue;
            int h = 1;
            bool ready = true;
            for (const std::string &d : m.second) {
                if (!height.count(d)) ready = false;
                else if (height[d] + 1 > h) h = height[d] + 1;
            }
            if (ready) {
                height[m.first] = h;
                order.push_back(m.first);
                progress = true;
                break;
            }
        }
    }
    for (const auto &m : deps) {
        if (m.second.empty()) bases.push_back(m.first);
        if (!used.count(m.first)) tops.push_back(m.first);
        if (!height.count(m.first)) blocked.push_back(m.first);
    }
    print("ORDRE", order);
    if (!blocked.empty()) std::cout << "CHAINE INDEFINIE\n";
    else if (deps.empty()) std::cout << "CHAINE 0\n";
    else {
        std::string cur;
        int best = 0;
        for (const auto &m : deps)
            if (height[m.first] > best) { best = height[m.first]; cur = m.first; }
        std::string chain = cur;
        while (!deps[cur].empty()) {
            std::string next;
            for (const std::string &d : deps[cur])
                if (next.empty() || height[d] > height[next] || (height[d] == height[next] && d < next)) next = d;
            cur = next;
            chain = cur + ">" + chain;
        }
        std::cout << "CHAINE " << best << ' ' << chain << '\n';
    }
    print("SOCLES", bases);
    print("SOMMETS", tops);
    std::cout << "EXTERNES " << external << '\n';
    print("BLOQUES", blocked);
}
