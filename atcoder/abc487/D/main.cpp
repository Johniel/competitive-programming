// github.com/Johniel/contests
// atcoder/abc487/D/main.cpp

#include <bits/stdc++.h>

#define each(i, c) for (auto& i : c)
#define unless(cond) if (!(cond))
#define __builtin_popcount(x) __builtin_popcountll(x)

using namespace std;

template<typename P, typename Q> ostream& operator << (ostream& os, pair<P, Q> p);
template<typename P, typename Q> istream& operator >> (istream& is, pair<P, Q>& p);
template<typename... Ts> ostream& operator << (ostream& os, const tuple<Ts...>& t) { os << "("; if constexpr (sizeof...(Ts) > 0) { apply([&](const Ts&... args) { ((os << args << ','), ...); }, t); } os << ")"; return os; }
template<typename... Ts> istream& operator >> (istream& is, tuple<Ts...>& t) { apply([&](Ts&... args) { ((is >> args), ...); }, t); return is; }
template<typename T> ostream& operator << (ostream& os, const vector<T>& v) { os << "("; for (const auto& i: v) os << i << ","; os << ")"; return os; }
template<typename T> istream& operator >> (istream& is, vector<T>& v) { for (auto& i: v) is >> i; return is; }
template<typename T> ostream& operator << (ostream& os, const set<T>& s) { os << "set{"; for (const auto& i: s) os << i << ","; os << "}"; return os; }
template<typename K, typename V> ostream& operator << (ostream& os, const map<K, V>& m) { os << "map{"; for (const auto& i: m) os << i << ","; os << "}"; return os; }
template<typename E, size_t N> istream& operator >> (istream& is, array<E, N>& a) { for (auto& i: a) is >> i; return is; }
template<typename E, size_t N> ostream& operator << (ostream& os, array<E, N>& a) { os << "[" << N << "]{"; for (const auto& i: a) os << i << ","; os << "}"; return os; }
template<typename T> ostream& operator << (ostream& os, stack<T> s) { os << "stack{"; while (s.size()) { os << s.top() << ","; s.pop(); } os << "}"; return os; }
template<typename T> ostream& operator << (ostream& os, queue<T> q) { os << "queue{"; while (q.size()) { os << q.front() << ","; q.pop(); } os << "}"; return os; }
template<typename T> ostream& operator << (ostream& os, const deque<T>& q) { os << "deque{"; for (int i = 0; i < q.size(); ++i) os << q[i] << ","; os << "}"; return os; }
template<typename T> ostream& operator << (ostream& os, priority_queue<T> q) { os << "heap{"; while (q.size()) { os << q.top() << ","; q.pop(); } os << "}"; return os; }
template<typename P, typename Q> ostream& operator << (ostream& os, pair<P, Q> p) { os << "(" << p.first << "," << p.second << ")"; return os; }
template<typename P, typename Q> istream& operator >> (istream& is, pair<P, Q>& p) { is >> p.first >> p.second; return is; }

template<typename T> inline T setmax(T& a, T b) { return a = std::max(a, b); }
template<typename T> inline T setmin(T& a, T b) { return a = std::min(a, b); }

__attribute__((constructor)) static void _____(void) { ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.setf(ios_base::fixed); cout.precision(15); return ; }

using lli = long long int;
using ull = unsigned long long;
using str = string;
template<typename T> using vec = vector<T>;

constexpr lli mod = 998244353; // 1e9 + 7;

int main(int argc, char *argv[])
{
  int n, m;
  while (cin >> n >> m) {
    vec<pair<int, int>> s(n);
    vec<pair<int, int>> t(m);
    cin >> s >> t;
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());

    set<pair<int, int>> vis;
    set<pair<int, int>> removed;
    each (i, t) vis.insert(i);

    vec<pair<int, int>> v;
    if (vis.size()) {
      auto p = *vis.begin();
      const pair<int, int> k = make_pair(p.first - s.front().first, p.second - s.front().second);
      v.push_back(k);
      each (i, s) {
        pair<int, int> x = make_pair(i.first + k.first, i.second + k.second);
        if (vis.count(x)) {
          vis.erase(x);
          removed.insert(x);
        } else if (removed.count(x)) {
        } else {
          v.push_back(k);
          v.push_back(k);
          v.push_back(k);
          break;
        }
      }
    }
    if (vis.size()) {
      auto p = *vis.rbegin();
      const pair<int, int> k = make_pair(p.first - s.back().first, p.second - s.back().second);
      v.push_back(k);
      each (i, s) {
        pair<int, int> x = make_pair(i.first + k.first, i.second + k.second);
        if (vis.count(x)) {
          vis.erase(x);
          removed.insert(x);
        } else if (removed.count(x)) {
        } else {
          v.push_back(k);
          v.push_back(k);
          v.push_back(k);
          break;
        }
      }
    }

    if (vis.empty() && v.size() <= 2) {
    cout<< v.size() << endl;
    each (i, v) cout << i.first << ' ' << i.second << endl;
    } else {
      cout << -1 << endl;
    }
  }
  return 0;
}
