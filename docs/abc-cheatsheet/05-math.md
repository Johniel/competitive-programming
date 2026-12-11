# 式の形から引く変形・整数アルゴリズム

| 見えた式・条件 | 最初に試す変形 |
|---|---|
| 余りの和、商が変わる位置 | [余りを商に戻す](#余りと床関数abc483-f) |
| $\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$ | ユークリッド互除法型の floor_sum |
| $\sum_i\lfloor N/i\rfloor$ | 商が等しい区間を飛ばす |
| $\sum_{l,r}$、各区間の和の総和 | 各要素が含まれる区間数を掛ける |
| $\sum_{i<j}\lvert a_i-a_j\rvert$ | ソートして絶対値を外し、累積和 |
| $\sum_{i<j}a_i a_j$ | 総和の二乗を展開、または左側の累積和を掛ける |
| 全ペアの XOR、AND、OR の和 | ビットごとに 0 と 1 の個数 |
| $\max\lvert x_i-x_j\rvert+\lvert y_i-y_j\rvert$（距離全体を最大化） | $x+y$ と $x-y$ の値域幅 |
| 積が上限以下、積の最小化 | 正・負・0 を分ける。正の場合は乗算を除算で比較 |
| 約数、倍数、積が平方数 | 素因数の指数。平方数では指数の偶奇 |
| 期待値の和 | 指示変数に分解し線形性を使う |

## 余りと床関数（ABC483 F）

正の整数 $b$ に対して $t=bq+r$、$0\le r<b$。ここで $q=\lfloor t/b\rfloor$、$r=t\bmod b$ だから、

$$
t\bmod b=t-b\left\lfloor\frac{t}{b}\right\rfloor.
$$

たとえば $17\bmod5=17-5\cdot3=2$。各項で $t=x+A_i,\ b=B_i$ として足すと、

$$
\begin{aligned}
\sum_{i=1}^{N}((x+A_i)\bmod B_i)
 &=\sum_{i=1}^{N}(x+A_i)
   -\sum_{i=1}^{N} B_i\left\lfloor\frac{x+A_i}{B_i}\right\rfloor\\
 &=Nx+\sum_{i=1}^{N}A_i
   -\sum_{i=1}^{N} B_i\left\lfloor\frac{x+A_i}{B_i}\right\rfloor.
\end{aligned}
$$

$x$ は全項で同じなので $Nx$。$\sum_i A_i$ は全クエリで同じなので前計算できる。残った商の和は、整数 $x$ を 1 ずつ増やすときの**段差**を記録する。

- $B_i\lfloor(x+A_i)/B_i\rfloor$ は $x+A_i$ が $B_i$ の倍数に達するたび $B_i$ だけ増える。例として $(A_i,B_i)=(2,5)$ なら $x=3,8,13,\dots$ で +5。
- 全クエリが $0\le x\le M$ に収まるなら、$x=0$ の値を別に計算し、各段差を配列に加算。累積すれば各 $x$ で商の和が得られる。最初の正の段差は $B_i-(A_i\bmod B_i)$。
- 同じ $(A_i,B_i)$ が $c$ 回ならまとめて +$cB_i$。さらに一般化するなら $(A_i\bmod B_i,B_i)$ で段差をまとめられる。$A_i$ の商に由来する初期値は元の値から別途足す。ABC483 F の公式解説は同一ペアをまとめる。
- 異なるペアの集合を $P$ とすると、段差の列挙と累積の費用は $O(M+\sum_{(a,b)\in P}(1+M/b))$。入力・クエリ・ペア集約の費用は別。$M$ が大きいときは、実際の段差数やクエリ数を見積もって前計算を選ぶ。
- **分母が小さいペアの数に上限がある。** 正規化後、同じ分母 $b$ には余りが高々 $b$ 種。$b\le T$ の段差数は分母ごとに高々 $b\lfloor M/b\rfloor+b\le M+b$。$b>T$ の段差数はペアごとに高々 $1+M/T$。$T=\lceil\sqrt N\rceil$ とすれば、累積を含めて $O(M\sqrt N+N)$ と見積もれる（$N\ge1$）。頻度集約を map で行う分は別に $O(N\log N)$。

C++ の整数除算は 0 へ丸める。負の $t$ と正の $b$ で数学上の床・余りを求めるなら `q=t/b; r=t%b; if(r<0){--q; r+=b;}`。正の $b$ での天井は `t/b + (t%b>0)`。$(t+b-1)/b$ は非負 $t$ が前提で、加算の桁あふれに注意する。 [ABC483 F 公式解説](https://atcoder.jp/contests/abc483/editorial/28053)

### 段差を配列に記録する例

次の関数は $x=0,\ldots,M$ の答えを返す。`(A,B)` は $A\ge 0,\ B>0$ とし、値・集約・途中の積が `long long` に収まる場合を想定する。初期値を元のペアから計算するので、段差は正規化したペアをまとめられる。

```cpp
#include <map>
#include <utility>
#include <vector>

std::vector<long long> all_mod_sums(
    const std::vector<std::pair<int, int>>& pairs, int max_x) {
    std::map<std::pair<int, int>, long long> frequency;
    long long sum_a = 0;
    long long weighted_quotients = 0;
    for (auto [a, b] : pairs) {
        sum_a += a;
        weighted_quotients += 1LL * (a / b) * b;
        ++frequency[{a % b, b}];
    }

    std::vector<long long> delta(max_x + 1);
    for (const auto& [key, count] : frequency) {
        const auto [remainder, b] = key;
        for (long long x = b - remainder; x <= max_x; x += b) {
            delta[x] += count * b;
        }
    }

    const long long n = pairs.size();
    for (int x = 0; x <= max_x; ++x) {
        weighted_quotients += delta[x];
        delta[x] = n * x + sum_a - weighted_quotients;
    }
    return delta;
}
```

## 二重和・距離・ビット

- **すべての部分配列の和の総和。** 0-indexed の $a_i$ を含む区間は、左端が $i+1$ 通り、右端（排他的）が $N-i$ 通り。寄与は $a_i(i+1)(N-i)$。
- **ペアの絶対差和。** 昇順にして右端 $j$ の寄与は $j a_j-\sum_{i<j}a_i$。重み $w_iw_j$ が付くなら既出の $\sum w_i$ と $\sum w_i a_i$ を維持する。
- **ペアの積の和。** $2\sum_{i<j}a_i a_j=(\sum_i a_i)^2-\sum_i a_i^2$。mod で 2 の逆元を使えない場合も、$a_j\sum_{i<j}a_i$ を足す方法なら計算できる。
- **距離の二乗和。** $\sum_{i<j}(a_i-a_j)^2=N\sum_i a_i^2-(\sum_i a_i)^2$。2 次元のユークリッド距離の二乗は x 座標と y 座標に分ける。
- **マンハッタン距離。** $|dx|+|dy|=\max(|dx+dy|,|dx-dy|)$。最大値は $x+y$、$x-y$ 各々の最大−最小のうち大きい方。距離和なら x と y を別々にソートし絶対差和を足す。1 点からの距離和を最小化するなら各軸の中央値。
- **ペアのビット演算の和。** ビット $k$ の 0 と 1 の個数が $c_0,c_1$ なら、順序なしの XOR は $c_0c_1$、AND は $\binom{c_1}{2}$、OR は $\binom{N}{2}-\binom{c_0}{2}$ ペアに $2^k$ を足す。非負整数のビット幅を制約から決める。
- **連続部分 XOR の和。** $A_l\oplus\dots\oplus A_{r-1}=P_l\oplus P_r$。$N+1$ 個の累積 XOR のペアに変換できる。
- **線形の総和。** $N$ 項の等差数列は $N(a_0+a_{N-1})/2$。整数で割るなら偶数側を先に割るか広い型で積を取る。

## 整数・合同式

| 求めるもの | 手法と条件 |
|---|---|
| gcd・lcm | Euclid O(log min(a,b))。正の lcm は a/gcd(a,b)×b。0 は別扱い、積は型の上限確認 |
| 1 個の整数の因数分解・約数 | √n まで試し割り。約数列挙は d と n/d、平方根の重複を避ける |
| 小さい上限 M までを何度も素因数分解 | 最小素因数の篩。分解は素因数の個数に比例 |
| $n=\prod p^e$ の約数個数・約数和 | $\prod(e+1)$、$\prod(1+p+\dots+p^e)$ |
| 積が完全平方数となるペア | 正数は指数の奇偶で平方因子を取り除いた値が一致。0 とのペアは別。負数があれば同符号同士 |
| 高速な $a^k\bmod m$ | 繰り返し二乗法 O(log k)。積の型に注意 |
| $ax\equiv b\pmod m$ | $g=\gcd(a,m)$ が b を割れば g で割り、残った a の逆元を掛ける。解は m/g を法として一意 |
| 二つの合同条件 | CRT。法が互いに素でなければ剰余の差が gcd の倍数か検査。解は lcm を法として一意 |
| $\binom nk\bmod p$（p 素数、n<p） | 階乗と逆階乗を前計算し O(1)。n≥p や合成数 mod は前提に合わせて別法 |
| 区間内の d の倍数 | d>0 で $\lfloor R/d\rfloor-\lfloor(L-1)/d\rfloor$ |
| 多数の倍数／約数へ寄与 | 各 d から d,2d,… を巡回。上限 M まで合計 O(M log M) |
| $x \oplus a=b$ | $x=a\oplus b$。XOR は同じ値で再度 XOR すると打ち消し |
| ビット集合の部分集合を列挙 | `sub=(sub-1)&mask`。0 も処理しそこで停止。全 mask の全 sub は O(3^N) |

mod の除算は、分母 $b$ と法 $m$ が互いに素のとき $b^{-1}$ を掛ける。素数法でも $b\equiv0$ なら逆元は存在しない。一般には拡張 Euclid、素数法では繰り返し二乗で $b^{m-2}$。

### 同じ桁の繰り返しと乗法的位数

$k$ 桁の 9 は $10^k-1$。法 $m\ge2$ と 10 が互いに素なら、$10^k\equiv1\pmod m$ となる正の $k$ は、乗法的位数 $d=\operatorname{ord}_m(10)$ の倍数全体。10 と $m$ が互いに素でないなら解は存在しない。$m$ が小さければ剰余の反復、大きくて $\varphi(m)$ を素因数分解できるなら、$\varphi(m)$ の素因数を順に外せるか累乗で確認する。

二つの法の位数が $a,b$ で、桁数は $a$ の倍数かつ $b$ の倍数以外とする。$k=at$ と置くと、除くべき $t$ は $q=b/\gcd(a,b)$ の倍数。$q=1$ なら候補なし。$q>1$ なら $j$ 番目の正の候補は $t=j+\lfloor(j-1)/(q-1)\rfloor$。長い整数そのものが不要で答えを mod で求める場合は、桁数が決まった後に $10^k-1$ を累乗で計算する。 [ABC487 E 公式解説](https://atcoder.jp/contests/abc487/editorial/29983)

## 商・周期・多項式

- **商が等しい範囲。** $1\le l\le N$ で $q=\lfloor N/l\rfloor$ なら同じ $q$ が続く右端は $r=\lfloor N/q\rfloor$。足し込んで $l=r+1$ へ。異なる商は O(√N) 個。
- **floor_sum。** $\sum_{i=0}^{n-1}\lfloor(ai+b)/m\rfloor$ は ACL `floor_sum(n,m,a,b)` の形。$a=qm+r$ を代入すると $q\,n(n-1)/2$ を外へ出せる。$b=qm+r$ なら $qn$。残りは格子点の数え方を入れ替え、互除法型に処理する。ABC483 F は項ごとに分母が異なるので、上の段差の形が使える。
- **周期でまとめる。** 長さ P の列が繰り返すと判明したら、完全な周期の寄与を K/P 倍して端数 K mod P を処理する。周期に入る前の尾があれば先に除く。
- **すべてのペア和の頻度。** $a_s,b_t$ が値 s,t の頻度なら、$x^k$ の係数は和 k のペア数。FFT/NTT で畳み込み。負値はオフセットで扱う。mod の係数と整数の完全な個数を区別。
- **多変数の XOR 線形条件。** GF(2) の掃き出し法。矛盾行を確認し、自由変数 f 個なら $2^f$ 解。整数の XOR 最大化には XOR 基底も使える。
