#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int INF = 1000000000;
const int BIG = 100000;

vector<string> a;
int n, m;
vector<vector<int>> d;

int hung(const vector<vector<int>>& c) {
    int k = c.size();
    vector<int> u(k + 1), v(k + 1), p(k + 1), way(k + 1);
    for (int i = 1; i <= k; i++) {
        p[0] = i;
        int j0 = 0;
        vector<int> mn(k + 1, INF);
        vector<char> used(k + 1, false);
        do {
            used[j0] = true;
            int i0 = p[j0], delta = INF, j1 = 0;
            for (int j = 1; j <= k; j++) {
                if (used[j]) continue;
                int t = c[i0 - 1][j - 1] - u[i0] - v[j];
                if (t < mn[j]) {
                    mn[j] = t;
                    way[j] = j0;
                }
                if (mn[j] < delta) {
                    delta = mn[j];
                    j1 = j;
                }
            }
            for (int j = 0; j <= k; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    mn[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    return -v[0];
}

int h(const string& s) {
    int k = s.size() / 2;
    vector<vector<int>> c(k, vector<int>(k));
    for (int i = 0; i < k; i++) {
        int pos = (unsigned char)s[2 * i] | ((unsigned char)s[2 * i + 1] << 8);
        for (int j = 0; j < k; j++) {
            c[i][j] = d[j][pos];
        }
    }
    return hung(c);
}

string enc(vector<int>& v) {
    sort(v.begin(), v.end());
    string s;
    for (int x : v) {
        s += (char)(x & 255);
        s += (char)(x >> 8);
    }
    return s;
}

struct Node {
    int f, g;
    string s;
    bool operator<(const Node& o) const {
        if (f != o.f) return f > o.f;
        return g < o.g;
    }
};

long long solve(const vector<string>& reg) {
    a = reg;
    n = a.size();
    m = a[0].size();

    vector<int> rob, sh;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] == '@') {
                rob.push_back(i * m + j);
                a[i][j] = '.';
            } else if (a[i][j] == 'S') {
                sh.push_back(i * m + j);
            }
        }
    }

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, 1, -1 };

    d.assign(sh.size(), vector<int>(n * m, BIG));
    for (int i = 0; i < sh.size(); i++) {
        queue<int> q;
        d[i][sh[i]] = 0;
        q.push(sh[i]);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int x = cur / m + dx[k];
                int y = cur % m + dy[k];
                if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#') continue;
                int np = x * m + y;
                if (d[i][np] != BIG) continue;
                d[i][np] = d[i][cur] + 1;
                q.push(np);
            }
        }
    }

    unordered_map<string, int> seen;
    priority_queue<Node> pq;
    string st = enc(rob);
    seen[st] = 0;
    pq.push({ h(st), 0, st });

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        if (seen[cur.s] < cur.g) continue;
        if (cur.f - cur.g == 0) return cur.g;

        int k = cur.s.size() / 2;
        vector<int> pos(k);
        for (int i = 0; i < k; i++) {
            pos[i] = (unsigned char)cur.s[2 * i] | ((unsigned char)cur.s[2 * i + 1] << 8);
        }
        for (int i = 0; i < k; i++) {
            for (int j = 0; j < 4; j++) {
                int x = pos[i] / m + dx[j];
                int y = pos[i] % m + dy[j];
                if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#') continue;
                int np = x * m + y;
                if (find(pos.begin(), pos.end(), np) != pos.end()) continue;
                vector<int> tmp = pos;
                tmp[i] = np;
                string key = enc(tmp);
                int g = cur.g + 1;
                auto it = seen.find(key);
                if (it != seen.end() && it->second <= g) continue;
                seen[key] = g;
                pq.push({ g + h(key), g, key });
            }
        }
    }
    return -1;
}

bool dfs(int i, int t, const vector<vector<int>>& c, vector<int>& match, vector<char>& vis) {
    for (int j = 0; j < c.size(); j++) {
        if (c[i][j] > t || vis[j]) continue;
        vis[j] = 1;
        if (match[j] < 0 || dfs(match[j], t, c, match, vis)) {
            match[j] = i;
            return true;
        }
    }
    return false;
}

int h2(const string& s) {
    int k = s.size() / 2;
    vector<vector<int>> c(k, vector<int>(k));
    vector<int> v;
    for (int i = 0; i < k; i++) {
        int pos = (unsigned char)s[2 * i] | ((unsigned char)s[2 * i + 1] << 8);
        for (int j = 0; j < k; j++) {
            c[i][j] = d[j][pos];
            v.push_back(c[i][j]);
        }
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int lo = 0;
    int hi = v.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        vector<int> match(k, -1);
        bool ok = true;
        for (int i = 0; i < k && ok; i++) {
            vector<char> vis(k, 0);
            if (!dfs(i, v[mid], c, match, vis)) ok = false;
        }
        if (ok) hi = mid;
        else lo = mid + 1;
    }
    return v[lo];
}

long long solve2(const vector<string>& reg) {
    vector<string> b = reg;
    int r = b.size();
    int c = b[0].size();

    vector<int> rob;
    vector<char> sh(r * c, 0);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (b[i][j] == '@') {
                rob.push_back(i * c + j);
            } else if (b[i][j] == 'S') {
                sh[i * c + j] = 1;
            }
        }
    }

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, 1, -1 };

    a = reg;
    n = r;
    m = c;
    d.assign(0, vector<int>());
    for (int i = 0; i < r * c; i++) {
        if (!sh[i]) continue;
        vector<int> dd(r * c, BIG);
        queue<int> q;
        dd[i] = 0;
        q.push(i);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int x = cur / c + dx[k];
                int y = cur % c + dy[k];
                if (x < 0 || x >= r || y < 0 || y >= c || b[x][y] == '#') continue;
                int np = x * c + y;
                if (dd[np] != BIG) continue;
                dd[np] = dd[cur] + 1;
                q.push(np);
            }
        }
        d.push_back(dd);
    }

    unordered_map<string, int> seen;
    priority_queue<Node> pq;
    string st = enc(rob);
    seen[st] = 0;
    pq.push({ h2(st), 0, st });

    while (!pq.empty()) {
        Node t2 = pq.top();
        pq.pop();
        string cur = t2.s;
        int g = t2.g;
        if (seen[cur] < g) continue;
        if (t2.f == g) return g;
        int k = cur.size() / 2;
        vector<int> pos(k);
        for (int i = 0; i < k; i++) {
            pos[i] = (unsigned char)cur[2 * i] | ((unsigned char)cur[2 * i + 1] << 8);
        }

        for (int j = 0; j < 4; j++) {
            vector<int> tmp = pos;
            sort(tmp.begin(), tmp.end(), [&](int p, int o) {
                return dx[j] * (p / c) + dy[j] * (p % c) > dx[j] * (o / c) + dy[j] * (o % c);
            });
            vector<char> used(r * c, 0);
            for (int p : tmp) used[p] = 1;
            for (int& p : tmp) {
                int x = p / c + dx[j];
                int y = p % c + dy[j];
                if (x < 0 || x >= r || y < 0 || y >= c || b[x][y] == '#') continue;
                int np = x * c + y;
                if (used[np]) continue;
                used[p] = 0;
                used[np] = 1;
                p = np;
            }
            string key = enc(tmp);
            auto it = seen.find(key);
            if (it != seen.end() && it->second <= g + 1) continue;
            seen[key] = g + 1;
            pq.push({ g + 1 + h2(key), g + 1, key });
        }
    }
    return -1;
}

int main() {
    ifstream in("../inputs/dayten.txt");
    string line;
    vector<string> reg;
    long long ans = 1;
    long long ans2 = 1;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) {
            if (!reg.empty()) {
                long long r = solve(reg);
                long long r2 = solve2(reg);
                ans *= r;
                ans2 *= r2;
            }
            reg.clear();
        } else {
            reg.push_back(line);
        }
    }
    if (!reg.empty()) {
        long long r = solve(reg);
        long long r2 = solve2(reg);
        ans *= r;
        ans2 *= r2;
    }
    cout << "part 1: " << ans << endl;
    cout << "part 2: " << ans2 << endl;
}
