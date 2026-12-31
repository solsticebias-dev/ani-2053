#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
int main() {
    std::vector<std::string> members, prefixes;
    std::map<std::string, int> writes;
    std::set<std::string> read;
    std::map<std::string, std::string> tri;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string kind, name, extra;
        if (!(in >> kind >> name)) continue;
        in >> extra;
        if (kind == "MEMBRE") members.push_back(name);
        else if (kind == "ECRIT") ++writes[name];
        else if (kind == "LIT") read.insert(name);
        else if (kind == "MACRO") prefixes.push_back(name);
        else if (kind == "TRI") tri[name] = extra;
    }
    int lus = 0, dead = 0, doubt = 0, done = 0, fp = 0, defects = 0;
    for (const std::string &m : members) {
        if (read.count(m)) { ++lus; continue; }
        bool built = false;
        for (const std::string &p : prefixes)
            if (m.compare(0, p.size(), p) == 0) built = true;
        if (built) {
            ++doubt;
            std::cout << m << " DOUTEUX " << writes[m] << '\n';
            continue;
        }
        ++dead;
        std::cout << m << " MORT " << writes[m];
        if (tri.count(m)) {
            ++done;
            if (tri[m] == "FAUX_POSITIF") ++fp;
            if (tri[m] == "DEFAUT") ++defects;
            std::cout << ' ' << tri[m];
        }
        std::cout << '\n';
    }
    std::cout << "LUS " << lus << "\nMORTS " << dead << "\nDOUTEUX " << doubt << "\nTRIES " << done
              << "\nFAUX_POSITIFS " << fp << "\nDEFAUTS " << defects << "\nPRECISION ";
    if (done) std::cout << done - fp << '/' << done << '\n';
    else std::cout << "NON_MESUREE\n";
}
