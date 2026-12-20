// github.com/Johniel/contests
// atcoder/abc489/E/main.cpp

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

namespace interval_count {

  using Interval = std::pair<long long, long long>;

// Static collection of nonempty half-open intervals. Queries are independent.
  class IntervalCounter {
  public:
    explicit IntervalCounter(std::vector<Interval> intervals)
      : leaf_count_(std::bit_ceil(std::max(std::size_t{1}, intervals.size()))),
        sorted_ends_(2 * leaf_count_) {
      std::ranges::sort(intervals);
      starts_.reserve(intervals.size());
      for (const auto& [left, right] : intervals) {
        sorted_ends_[leaf_count_ + starts_.size()].push_back(right);
        starts_.push_back(left);
      }
      for (auto node = leaf_count_ - 1; node > 0; --node) {
        const auto& left = sorted_ends_[2 * node];
        const auto& right = sorted_ends_[2 * node + 1];
        auto& ends = sorted_ends_[node];
        ends.reserve(left.size() + right.size());
        std::ranges::merge(left, right, std::back_inserter(ends));
      }
    }

    [[nodiscard]] long long count_containing(Interval query) const {
      const auto [left, right] = query;
      const auto prefix_size = std::ranges::upper_bound(starts_, left) - starts_.begin();
      // Decompose the prefix of intervals with start <= left into tree nodes.
      long long count = 0;
      for (auto node = leaf_count_ + prefix_size; node > 1; node /= 2) {
        if (node % 2 == 1) {
          const auto& ends = sorted_ends_[node - 1];
          count += ends.end() - std::ranges::lower_bound(ends, right);
        }
      }
      if (static_cast<std::size_t>(prefix_size) == leaf_count_) {
        const auto& ends = sorted_ends_[1];
        return ends.end() - std::ranges::lower_bound(ends, right);
      }
      return count;
    }

    [[nodiscard]] long long count_overlapping(Interval query) const {
      const auto [left, right] = query;
      const auto& ends = sorted_ends_[1];
      const auto started = std::ranges::lower_bound(starts_, right) - starts_.begin();
      const auto ended = std::ranges::upper_bound(ends, left) - ends.begin();
      return started - ended;
    }

  private:
    std::size_t leaf_count_;
    std::vector<long long> starts_;
    std::vector<std::vector<long long>> sorted_ends_;
  };

}  // namespace interval_count

using namespace interval_count;

int main(int argc, char *argv[])
{
  int n, m;
  while (cin >> n >> m) {
    vec<pair<int, int>> sl(n);
    cin >> sl;
    each (i, sl) --i.first;
    vec<Interval> v;
    each (i, sl) {
      v.push_back(make_pair(i.first, i.first + i.second));
    }
    sort(v.begin(), v.end(), [] (auto a, auto b) {
      return a.second < b.second;
    });
    IntervalCounter s(v);
    lli z = 0;
    each (i, v) {
      int begin = i.second;
      int end = i.first + m;
      z += s.count_containing(make_pair(begin, end));
    }
    cout << z << endl;
  }
  return 0;
}
