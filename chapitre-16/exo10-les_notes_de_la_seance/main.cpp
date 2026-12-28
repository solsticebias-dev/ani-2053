#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Fix {
    std::string name;
    int value;
    long long cost;
};

static void print(const char *label, const std::vector<std::string> &names) {
    std::cout << label;
    if (names.empty()) std::cout << " AUCUN";
    for (const std::string &n : names) std::cout << ' ' << n;
    std::cout << '\n';
}

int main() {
    std::string time, kind, name, firstUndo = "AUCUNE";
    long long seconds, cost;
    int value, notes = 0;
    std::map<std::string, int> count;
    std::map<std::string, size_t> place;
    std::vector<Fix> fixes;
    std::vector<std::string> serious;

    while (std::cin >> time >> kind >> seconds >> value >> cost >> name) {
        if (kind == "HESITATION" && seconds < 3) continue;
        ++notes;
        ++count[kind];
        if (kind == "ANNULATION" && firstUndo == "AUCUNE") firstUndo = time;
        if (kind == "ABANDON" && std::find(serious.begin(), serious.end(), name) == serious.end())
            serious.push_back(name);
        if (!place.count(name)) {
            place[name] = fixes.size();
            fixes.push_back(Fix{name, value, cost});
        } else {
            Fix &f = fixes[place[name]];
            f.value = std::max(f.value, value);
        }
    }

    std::vector<std::string> today, later;
    std::vector<Fix> rest;
    for (const Fix &f : fixes) {
        if (f.cost <= 5) today.push_back(f.name);
        else rest.push_back(f);
    }
    std::stable_sort(rest.begin(), rest.end(), [](const Fix &a, const Fix &b) {
        return a.value != b.value ? a.value > b.value : a.cost < b.cost;
    });
    for (const Fix &f : rest) later.push_back(f.name);

    std::cout << "NOTES " << notes << "\nHESITATIONS " << count["HESITATION"]
              << "\nQUESTIONS " << count["QUESTION"] << "\nCONTOURNEMENTS " << count["CONTOURNEMENT"]
              << "\nNON_ESSAYES " << count["NON_ESSAYE"] << "\nABANDONS " << count["ABANDON"]
              << "\nANNULATIONS " << count["ANNULATION"] << "\nPREMIERE_ANNULATION " << firstUndo << '\n';
    print("LE_PLUS_GRAVE", serious);
    print("JOUR_MEME", today);
    print("ENSUITE", later);
}
