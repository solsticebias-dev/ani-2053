#include <cctype>
#include <iostream>
#include <map>
#include <string>
#include <vector>

static bool endsWith(const std::string &s, const std::string &e) {
    return s.size() >= e.size() && s.compare(s.size() - e.size(), e.size(), e) == 0;
}

static bool isSource(const std::string &p) {
    if (endsWith(p, ".cpp") || endsWith(p, ".h") || endsWith(p, ".hpp") || endsWith(p, ".inl"))
        return true;
    return ("/" + p).find("/src/") != std::string::npos;
}

int main() {
    size_t n = 0;
    std::cin >> n;
    std::vector<std::string> paths(n);
    std::map<std::string, long long> lines;
    for (size_t i = 0; i < n; ++i) {
        long long l = 0;
        std::cin >> paths[i] >> l;
        lines[paths[i]] = l;
    }

    std::string program = "MANQUE";
    bool programOk = false;
    for (const std::string &p : paths) {
        if (p.find('/') != std::string::npos || !endsWith(p, ".exe")) continue;
        std::string low = p;
        for (char &c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        programOk = p != "a.exe" && low.find("debug") == std::string::npos;
        program = (programOk ? "OK " : "DOUTEUX ") + p;
        break;
    }

    size_t m = 0;
    std::cin >> m;
    std::string missing;
    for (size_t i = 0; i < m; ++i) {
        std::string need;
        std::cin >> need;
        if (!lines.count(need)) missing += " " + need;
    }

    bool sample = false;
    for (const std::string &p : paths)
        if (p.compare(0, 9, "exemples/") == 0 && p.back() != '/') sample = true;

    std::string guide = "MANQUE";
    if (lines.count("LISEZMOI.txt") && lines["LISEZMOI.txt"] > 0)
        guide = lines["LISEZMOI.txt"] > 11 ? "TROP_LONG" : "OK";
    bool gaps = lines.count("MANQUES.txt") && lines["MANQUES.txt"] > 0;
    bool contact = lines.count("CONTACT.txt") && lines["CONTACT.txt"] > 0;

    size_t sources = 0;
    std::string remove;
    for (const std::string &p : paths)
        if (isSource(p)) {
            ++sources;
            remove += " " + p;
        }

    bool ready = programOk && missing.empty() && sample && guide == "OK" && gaps && contact && !sources;
    std::cout << "PROGRAMME " << program << '\n'
              << "BESOINS " << (missing.empty() ? "OK" : "MANQUE" + missing) << '\n'
              << "EXEMPLE " << (sample ? "OK" : "MANQUE") << '\n'
              << "MODE_D_EMPLOI " << guide << '\n'
              << "MANQUES " << (gaps ? "OK" : "MANQUE") << '\n'
              << "CONTACT " << (contact ? "OK" : "MANQUE") << '\n'
              << "SOURCES " << sources << '\n'
              << "A_RETIRER" << (sources ? remove : " AUCUN") << '\n'
              << "VERDICT " << (ready ? "LIVRABLE" : "A_REPRENDRE") << '\n';
}
