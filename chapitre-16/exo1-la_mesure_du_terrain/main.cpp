#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    size_t n = 0;
    std::cin >> n;
    std::vector<std::string> name(n), place(n);
    std::vector<long long> lines(n);
    std::map<std::string, size_t> id;
    for (size_t i = 0; i < n; ++i) {
        std::cin >> name[i] >> place[i] >> lines[i];
        id[name[i]] = i;
    }
    size_t m = 0;
    std::cin >> m;
    std::vector<std::vector<size_t>> out(n);
    std::vector<bool> included(n, false);
    for (size_t i = 0; i < m; ++i) {
        std::string a, b;
        std::cin >> a >> b;
        out[id[a]].push_back(id[b]);
        included[id[b]] = true;
    }

    long long total = 0, entries = 0, best = -1;
    std::string start = "AUCUN";
    for (size_t i = 0; i < n; ++i) total += lines[i];
    for (size_t i = 0; i < n; ++i) {
        if (included[i]) continue;
        std::vector<bool> seen(n, false);
        std::vector<size_t> todo(1, i);
        seen[i] = true;
        long long with = 0;
        while (!todo.empty()) {
            size_t cur = todo.back();
            todo.pop_back();
            with += lines[cur];
            for (size_t next : out[cur]) {
                if (!seen[next]) {
                    seen[next] = true;
                    todo.push_back(next);
                }
            }
        }
        std::cout << name[i] << " SEUL " << lines[i] << " AVEC " << with << '\n';
        entries += lines[i];
        if (with > best) {
            best = with;
            start = name[i];
        }
    }

    std::vector<std::string> order;
    std::map<std::string, long long> sum;
    for (size_t i = 0; i < n; ++i) {
        if (sum.find(place[i]) == sum.end()) order.push_back(place[i]);
        sum[place[i]] += lines[i];
    }
    for (const std::string &p : order) std::cout << "LIEU " << p << ' ' << sum[p] << '\n';

    long long share = (best < 0 || total == 0) ? 0 : 100 * best / total;
    std::cout << "TOTAL " << total << "\nENTREES " << entries << "\nCACHEES " << total - entries
              << "\nCOMMENCER_PAR " << start << "\nPART " << share << '\n';
}
