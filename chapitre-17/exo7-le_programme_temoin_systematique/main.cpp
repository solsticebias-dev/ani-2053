#include <iostream>
#include <set>
#include <string>
int main() {
    size_t n = 0;
    std::cin >> n;
    std::set<std::string> seen;
    int series = 0, acts = 0, neg = 0, dep = 0, redo = 0;
    for (size_t i = 0; i < n; ++i) {
        std::string cls, prop, second, v;
        long long lines, control, diff;
        std::cin >> cls >> prop >> lines >> control >> diff >> second;
        if (!seen.insert(cls).second) v = "HORS_SERIE";
        else {
            ++series;
            if (lines > 50) v = "TROP_LONG";
            else if (control == 0) v = "TEMOIN_A_REVOIR";
            else if (diff > 0) v = "AGIT";
            else if (second == "-") v = "A_CONFIRMER";
            else if (std::stoll(second) > 0) v = "SELON_LE_CAS";
            else v = "NEGATIF_CONFIRME";
        }
        if (v == "AGIT") ++acts;
        if (v == "NEGATIF_CONFIRME") ++neg;
        if (v == "SELON_LE_CAS") ++dep;
        if (v == "TROP_LONG" || v == "TEMOIN_A_REVOIR" || v == "A_CONFIRMER") ++redo;
        std::cout << cls << '.' << prop << ' ' << v << '\n';
    }
    std::cout << "SERIE " << series << "\nAGIT " << acts << "\nNEGATIFS_CONFIRMES " << neg << "\nSELON_LE_CAS " << dep
              << "\nA_REPRENDRE " << redo << "\nBILAN " << (series >= 5 && redo == 0 ? "COMPLET" : "INCOMPLET") << '\n';
}
