#include <iostream>
#include <set>
#include <string>
#include <vector>

// Décode un caractère UTF-8 à partir de la position i.
static unsigned decode(const std::string &s, size_t i, size_t &len) {
    unsigned char c = static_cast<unsigned char>(s[i]);
    unsigned cp = c;
    len = 1;
    if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
    else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
    else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
    if (i + len > s.size()) len = s.size() - i;
    for (size_t k = 1; k < len; ++k)
        cp = (cp << 6) | (static_cast<unsigned char>(s[i + k]) & 0x3F);
    return cp;
}

static bool isWordChar(unsigned c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return true;
    if (c >= 0xC0 && c <= 0x24F) return c != 0xD7 && c != 0xF7;
    return c >= 0x300 && c <= 0x36F;
}

static std::vector<std::string> split(const std::string &s) {
    std::vector<std::string> words;
    std::string w;
    for (size_t i = 0, len = 1; i < s.size(); i += len) {
        unsigned c = decode(s, i, len);
        if (isWordChar(c)) {
            if (c >= 'A' && c <= 'Z') w += static_cast<char>(c - 'A' + 'a');
            else w += s.substr(i, len);
        } else if (!w.empty()) {
            words.push_back(w);
            w.clear();
        }
    }
    if (!w.empty()) words.push_back(w);
    return words;
}

static bool isYear(const std::string &w) {
    return w.size() == 4 && w.compare(0, 2, "20") == 0 && w.find_first_not_of("0123456789") == std::string::npos;
}

int main() {
    const std::set<std::string> excuses = {"désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"};
    const std::set<std::string> promises = {"bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"};
    const std::set<std::string> jargon = {"texture", "sérialiser", "sérialisation", "importer", "instance",
                                          "compiler", "pointeur", "mémoire", "bibliothèque", "shader"};
    int n = 0, x = 0, p = 0, j = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        bool e = false, pr = false, ja = false;
        for (const std::string &w : split(line)) {
            if (excuses.count(w)) e = true;
            if (promises.count(w) || isYear(w)) pr = true;
            if (jargon.count(w)) ja = true;
        }
        ++n;
        x += e;
        p += pr;
        j += ja;
        std::cout << n;
        if (e) std::cout << " EXCUSE";
        if (pr) std::cout << " PROMESSE";
        if (ja) std::cout << " JARGON";
        if (!e && !pr && !ja) std::cout << " OK";
        std::cout << '\n';
    }
    const char *verdict = n == 0 ? "VIDE" : (!x && !p && !j && n <= 20) ? "HONNETE" : "A_RECRIRE";
    std::cout << "LIGNES " << n << "\nEXCUSES " << x << "\nPROMESSES " << p << "\nJARGONS " << j
              << "\nLONGUEUR " << (n > 20 ? "TROP_LONG" : "OK") << "\nVERDICT " << verdict << '\n';
}
