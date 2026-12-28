#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Need {
    std::string file, moment;
};

int main() {
    std::vector<Need> needs;
    std::set<std::string> folder;
    std::vector<std::string> session;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string kind, a, b;
        if (!(in >> kind)) continue;
        if (kind == "BESOIN" && in >> a >> b) needs.push_back(Need{a, b});
        else if (kind == "LIVRE" && in >> a) folder.insert(a);
        else if (kind == "SEANCE")
            while (in >> a) session.push_back(a);
    }

    std::vector<std::string> moments(1, "LANCEMENT");
    moments.insert(moments.end(), session.begin(), session.end());

    int tries = 0, added = 0;
    for (bool done = false; !done;) {
        ++tries;
        done = true;
        for (size_t m = 0; m < moments.size() && done; ++m)
            for (const Need &need : needs) {
                if (need.moment != moments[m] || folder.count(need.file)) continue;
                std::cout << "ESSAI " << tries << ' ' << need.moment << " MANQUE " << need.file << '\n';
                folder.insert(need.file);
                ++added;
                done = false;
                break;
            }
    }
    std::cout << "ESSAI " << tries << " OK\nESSAIS " << tries << "\nAJOUTES " << added << "\nRISQUES";

    const std::set<std::string> tried(moments.begin(), moments.end());
    std::set<std::string> listed;
    for (const Need &need : needs)
        if (!tried.count(need.moment) && !folder.count(need.file) && listed.insert(need.file).second)
            std::cout << ' ' << need.file;
    if (listed.empty()) std::cout << " AUCUN";
    std::cout << '\n';
}
