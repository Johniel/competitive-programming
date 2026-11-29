// github.com/Johniel/contests
// atcoder/ahc075/main.cpp

#include <bits/stdc++.h>

#define each(i, c) for (auto& i : c)
#define unless(cond) if (!(cond))
#define __builtin_popcount(x) __builtin_popcountll(x)

using namespace std;


using int128 = __int128;

int128 sto128(const string& s)
{
  int i = 0;
  bool neg = false;
  if (i < s.size() && (s[i] == '-' || s[i] == '+')) neg = (s[i++] == '-');
  __int128 val = 0;
  for (; i < s.size() && isdigit(s[i]); ++i) {
    val = (10 * val) + (s[i] - '0');
  }
  return neg ? -val : val;
}

// https://kenkoooo.hatenablog.com/entry/2016/11/30/163533
ostream& operator << (ostream& os, __int128_t value)
{
  ostream::sentry s(os);
  if (s) {
    __uint128_t tmp = value < 0 ? -(__uint128_t)value : value;
    char buffer[128];
    char *d = end(buffer);
    do {
      --d;
      *d = "0123456789"[tmp % 10];
      tmp /= 10;
    } while (tmp != 0);
    if (value < 0) {
      --d;
      *d = '-';
    }
    int len = end(buffer) - d;
    if (os.rdbuf()->sputn(d, len) != len) {
      os.setstate(ios_base::badbit);
    }
  }
  return os;
}

istream& operator >> (istream& is, int128& val)
{
  string s;
  is >> s;
  val = sto128(s);
  return is;
}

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

inline uint32_t xorshift(void)
{
  // https://shindannin.hatenadiary.com/entry/2021/03/06/115415
  static uint32_t x = 123456789;
  static uint32_t y = 362436069;
  static uint32_t z = 521288629;
  static uint32_t w = 88675123;
  uint32_t t;

  t = x ^ (x << 11);
  x = y; y = z; z = w;
  return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
}

inline double rand01(void)
{
  return (xorshift() >> 11) * (1.0 / (1ULL << 53));
}

inline int128 myabs(int128 x)
{
  if (x < 0) return -x;
  return x;
}

const int K = (1 << 20);
int n;
int128 S;

const int N = 60;
const int SUM = 2000;
static lli dp[N + 2][SUM + 2];

// {diff, K}
pair<int128, int> eval(const vec<int>& a)
{
  fill(&dp[0][0], &dp[N + 2 - 1][SUM + 2 - 1] + 1, 0);
  dp[0][0] = 1;

  int sum = 0;
  for (int i = 0; i < a.size(); ++i) {
    sum = min(SUM, sum + a[i]);
    for (int j = 0; j <= sum; ++j) {
      if (j + a[i] <= SUM) dp[i + 1][j + a[i]] += dp[i][j];
      dp[i + 1][j] += dp[i][j];
    }
  }

  int128 inf = (int128)(1LL << 60) * (int128)(1LL << 60);
  pair<int128, int> x = make_pair(inf, -1);
  int128 z = 0;
  for (int128 i = 0; i <= sum; ++i) {
    z += dp[a.size()][i];
    pair<int128, int> y = make_pair(myabs(z - S), i);
    // setmin(x, y);
    if (x.first < y.first) break;
    x = y;
  }
  return x;
}

constexpr double TIME_LIMIT = 1.87;    // 実行時間（提出 TL − α）
constexpr double SA_T0 = 3.0;     // 焼き鈍し初期温度
constexpr double SA_T1 = 1e-3;    // 焼き鈍し最終温度

inline double cooling(double progress)
{
  return SA_T0 * pow(SA_T1 / SA_T0, progress);
}

int main(int argc, char *argv[])
{
  const auto time_start = chrono::steady_clock::now();
  cin >> n >> S;

  vec<int> a;
  for (int i = 1; i <= n; ++i) {
    a.push_back(i);
  }

  vec<int> best = a;
  int128 best_score = eval(best).first;
  int128 curr_score = best_score;

  int loop = 0;
  for (; ; ++loop) {
    double t = chrono::duration<double>(chrono::steady_clock::now() - time_start).count();
    if (TIME_LIMIT < t) break;

    int idx = xorshift() % a.size();
    vec<int> d = {-1, +1, -2, +2, -3, +3};
    int modify = d[xorshift() % d.size()];
    unless (1 <= a[idx] + modify && a[idx] + modify <= (1LL << 60)) continue;

    a[idx] += modify;

    int128 next_score = eval(a).first;

    bool accept = (curr_score < next_score);
    unless (accept) {
      int128 diff = log2((double)next_score) - log2((double)curr_score);
      double progress = t / TIME_LIMIT;
      double temp = cooling(progress);
      double prob = exp(-diff / temp);
      accept = (rand01() < prob);

      // https://shindannin.hatenadiary.com/entry/2021/03/06/115415
      // double startTemp   =  100;
      // double endTemp     =   10;
      // double temp        = startTemp + (endTemp - startTemp) * t / TIME_LIMIT;
      // double probability = exp(-(next_score - curr_score) / temp);  // 最大化なので、分子はnextScore - currentScoreで良い。
      // accept    = probability > rand01();
    }
    // if (loop && loop % 1000 == 0) sort(a.begin(), a.end());
    if (accept) {
      curr_score = next_score;
      if (next_score < best_score) {
        // cerr << loop << endl;
        sort(a.begin(), a.end());
        best = a;
        best_score = next_score;
      }
    } else {
      a[idx] -= modify;
    }
  }

  cout << eval(best).second << endl;
  each (i, best) cout << i << ' ';
  cout << endl;

  {
    cerr << eval(best) << ' ' << loop << endl;
    // each (i, best) cerr << i << ' '; cerr << endl;
  }

  return 0;
}
