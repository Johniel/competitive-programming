// github.com/Johniel/contests
// atcoder/awc0225/C/main.cpp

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

namespace grid2d {
  template<typename T>
  void rot90(vec<vec<T>>& g, int base_i, int base_j, int k) {
    vec<vec<T>> tmp(k, vec<T>(k));
    for (int i = 0; i < k; ++i) {
      for (int j = 0; j < k; ++j) {
        tmp[i][j] = g[base_i + j][base_j + (k - 1) - i];
      }
    }
    for (int i = 0; i < k; ++i) {
      for (int j = 0; j < k; ++j) {
        g[base_i + i][base_j + j] = tmp[i][j];
      }
    }
    return ;
  }
  template<typename T>
  void rot180(vec<vec<T>>& g, int base_i, int base_j, int h, int w) {
    // ABC336F
    set<pair<pair<int, int>, pair<int, int>>> vis;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        pair<int, int> a = make_pair(base_i + i, base_j + j);
        pair<int, int> b = make_pair(base_i + (h - 1) - i, base_j + (w - 1) - j);
        unless (vis.count(make_pair(a, b))) {
          swap(g.at(a.first).at(a.second), g.at(b.first).at(b.second));
          vis.insert(make_pair(a, b));
          vis.insert(make_pair(b, a));
        }
      }
    }
    return ;
  }
  // n*nのグリッド上の点(i,j)が最外層から何層目かを返す。
  constexpr int nth_layer(int n, int i, int j) {
    return min({i, j, n - i - 1, n - j - 1});
  }
};

int main(int argc, char *argv[])
{
  int n, q;
  while (cin >> n >> q) {
    vec<vec<int>> a(n, vec<int>(n));
    cin >> a;
    while (q--) {
      int op;
      cin >> op;
      if (op == 1) rot(a, 0, 0, n);
      if (op == 2) {
        int i, j;
        cin >> i >> j;
        --i;
        --j;
        cout << a[i][j] << endl;
      }
    }
  }
  return 0;
}
