#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
struct Object { std::string name, text; int faces; bool opened; };
int main() {
    std::string file, line;
    std::getline(std::cin, file);
    while (!file.empty() && (file.back() == '\r' || file.back() == ' ')) file.pop_back();
    std::vector<Object> objects(1, Object{file.substr(0, file.rfind('.')), "", 0, false});
    std::vector<std::string> verts, lostOrder;
    std::map<std::string, int> lost;
    long long triangles = 0, split = 0;
    for (int number = 1; std::getline(std::cin, line); ++number) {
        std::istringstream in(line);
        std::string word;
        if (!(in >> word) || word[0] == '#') continue;
        if (word == "v") {
            std::string x, y, z;
            in >> x >> y >> z;
            verts.push_back(x + " " + y + " " + z);
        } else if (word == "o") {
            std::string name;
            in >> name;
            objects.push_back(Object{name, "", 0, true});
        } else if (word == "f") {
            std::vector<long long> ids;
            std::string e;
            while (in >> e) ids.push_back(std::strtoll(e.c_str(), nullptr, 10));
            Object &o = objects.back();
            if (ids.size() < 3) {
                std::cout << "REFUS ligne " << number << " objet " << o.name << " FACE_TROP_COURTE\n";
                return 0;
            }
            for (long long i : ids)
                if (i < 1 || i > static_cast<long long>(verts.size())) {
                    std::cout << "REFUS ligne " << number << " objet " << o.name << " SOMMET_ABSENT " << i << '\n';
                    return 0;
                }
            for (size_t i = 1; i + 1 < ids.size(); ++i, ++triangles)
                o.text += "facet " + verts[ids[0] - 1] + " | " + verts[ids[i] - 1] + " | " + verts[ids[i + 1] - 1] + "\n";
            ++o.faces;
            if (ids.size() > 3) ++split;
        } else {
            if (!lost.count(word)) lostOrder.push_back(word);
            ++lost[word];
        }
    }
    int empty = 0;
    for (const Object &o : objects) {
        if (o.faces) std::cout << "solid " << o.name << '\n' << o.text << "endsolid " << o.name << '\n';
        else if (o.opened) ++empty;
    }
    std::cout << "TRIANGLES " << triangles << "\nTRIANGULEES " << split << '\n';
    for (const std::string &w : lostOrder) std::cout << "PERD " << w << ' ' << lost[w] << '\n';
    if (empty) std::cout << "PERD objet_vide " << empty << '\n';
    if (lostOrder.empty() && !empty) std::cout << "PERD RIEN\n";
}
