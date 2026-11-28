# 近年のABCを横断した過去問照合

対象は ABC400（2025年）、ABC450・ABC483（2026年）の A〜G 全21問。手法の適用例を比較するため、開催番号を離した3回を選んだ。以下は ABC400・450 の14問。ABC483 の7問は [個別の照合](12-abc483-audit.md) に掲載。各行から公式解説と、別の問題にも使える解法の章へ進める。

## ABC400

| 問 | 問題文の手がかり | 着眼点 | 参照 |
|---|---|---|---|
| A | 積が固定された正整数を求める | 割り切れるか判定し商を出す | [手法](05-math.md) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12622) |
| B | 等比和と上限超過を判定 | 非負の項を足し、上限を超えた時点で打ち切る。乗算前に型と上限を確認 | [手法](07-toolbox.md) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12623) |
| C | 同じ整数が複数の指数の組で表せる | 指数を偶奇で正規化し、互いに素な二つの集合のサイズを整数平方根で求める | [手法](14-advanced-patterns.md#正規形と不変量) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12629) |
| D | 移動は無料で障害物を壊す回数を最小化 | 壊した壁の集合を持たずに済むことを示し、有料移動を辺として 0-1 BFS | [手法](04-graphs-trees.md) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12678) |
| E | 多数の上限クエリと素因数の条件 | 平方根側を篩で前計算し、候補一覧から二分探索 | [手法](05-math.md) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12646) |
| F | 円環を区間単位で上書きする | 逆順に消去する問題へ変換し、最後の消去で区間を分割。配列を二周分用意 | [手法](14-advanced-patterns.md#上書きの逆順処理) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12625) |
| G | ちょうど K 組、個数以外の制約は少数の偶奇 | 組数に罰金を掛け、偶奇の状態だけで DP。個数別最適値の凹性を証明して復元 | [手法](14-advanced-patterns.md#個数制約を罰金に移す) ／ [公式解説](https://atcoder.jp/contests/abc400/editorial/12675) |

## ABC450

| 問 | 問題文の手がかり | 着眼点 | 参照 |
|---|---|---|---|
| A | 降順の値を区切り文字付きで出力 | 区切り条件をループ中に持つか、join を使う | [手法](07-toolbox.md) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17730) |
| B | 順序付きの三つの候補を選ぶ、小さい N | a<b<c を列挙して判定 | [手法](03-dp-counting.md) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17278) |
| C | 外周とつながらない白領域 | BFS で成分を調べ、外周に触れた成分を除く | [手法](06-strings-geometry.md) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17732) |
| D | K を足せる数の最大値と最小値の差 | 値を mod K の円周へ写し、最大の空白を除いた弧の長さ | [手法](14-advanced-patterns.md#正規形と不変量) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17279) |
| E | 連結で増える巨大文字列の区間内個数 | 長さと文字数を前計算し、部分区間を二つの接頭辞に分解 | [手法](14-advanced-patterns.md#圧縮された列の接頭辞) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17731) |
| F | 追加辺の部分集合を数え、到達可能な頂点の集合に構造がある | 到達できる最大添字だけを状態にし、同じ遷移を区間和・区間乗算にまとめる | [手法](14-advanced-patterns.md#まとまった遷移を区間操作にする) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17271) |
| G | 添字に対称なランダム操作の二乗期待値 | 二乗を展開し、全ペアに共通な符号積の期待値を分離 | [手法](14-advanced-patterns.md#対称性と二次の期待値) ／ [公式解説](https://atcoder.jp/contests/abc450/editorial/17336) |

## 回をまたいで似た問題を見分ける

- **余りに着目する問題。** ABC400 C は表現の重複を除くために指数の偶奇を使う。ABC450 D は操作しても変わらない剰余から、実現可能な配置を作る。ABC483 F は値の変化を段差にするため、剰余を商に戻す。 [整数と式変形](05-math.md)
- **範囲を扱う問題。** ABC400 F では上書きの順序が答えに影響するので、最後の操作を決めて区間 DP。ABC450 E は固定の生成規則をたどって接頭辞を求める。ABC483 D は元の列への独立した変更なので、累積値と左右の min/max で足りる。 [区間の分岐表](09-decision-tables.md)
- **期待値の問題。** ABC450 G は二乗を展開して、対称なペアごとの係数へ落とす。ABC483 G は順位の重なりで条件付けし、個人ごとの指示変数を足す。 [確率・期待値](07-toolbox.md#確率期待値ゲーム)

新しい回を照合するときは、手法名から先に分類せず、問題文の手がかりと解法の最初の言い換えを書く。既存の章で言い換えが見つからなければ、汎用形を本文へ加え、その回の固有条件はこの照合側に記録する。
