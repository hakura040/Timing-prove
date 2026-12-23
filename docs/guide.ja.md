# Timing-prove の使い方

[English](guide.en.md) · [トップ](../README.md)

## 1. 最初の検証

[単体版 Playground](../download/Playground.html) を保存してブラウザで開くと、編集欄に移動します。ZIP を展開した場合は `index.html` を開いてください。[FPGA の動画](../demo/fpga.mp4) ではフルエディタで波形をドラッグする操作を確認できます。

上のスライダーで DATA の立上りを動かすと、CLK の立上りまでの時間と余裕が変わります。下の Playground では原稿を直接書き換えます。スライダーと原稿は独立しています。

1. **Setup** を選択します。[原稿](../examples/setup.tpp)では CLK が 25 ns、DATA が 15 ns で立ち上がります。
2. DATA の行だけを `21ns : H` に変更すると、古い結果は消えます。「検証する」または Ctrl / ⌘ + Enter で再検証します。
3. 最小要求は 5 ns です。25 − 21 − 5 = −1 ns のため FAIL です。20 ns に戻すと余裕 0 ns で PROVED になります。等号を含む条件だからです。
4. 「.tpp 保存」で原稿をダウンロードできます。サンプル変更、初期化、再読み込みの前に保存してください。SVG は検証後に保存できます。

## 2. 原稿の読み方

```text
chart "Data setup" {
  scale { region bit : 0ns..40ns width 760px }
  signal CLK {
    0ns : L
    25ns : H
    35ns : L
  }
  signal DATA {
    0ns : L
    15ns : H
  }
  check "Setup" : (CLK.rising - DATA.rising) >= 5ns
}
```

`scale` は表示区間、`L` と `H` は論理値です。`rising` と `falling` で立上りと立下りを指定します。時刻には ns、us、ms などの単位を付けます。`[12ns..15ns]` は遅延範囲です。波形の表示だけでは検証されません。判定したい条件を `check` に書きます。

|サンプル|試す変更|期待結果|
|---|---|---|
|I²C|tSU_DAT の要求を 100ns から 101ns に変更|余裕 0 ns から −1 ns|
|SAR ADC|Conversion guard の 20ns を 322ns に変更|余裕 +301 ns から −1 ns|
|PMIC / Reset|最後の保持時間の検査だけを 10ms から 11ms に変更|最短保持時間 10 ms で 1 ms 不足|

## 3. 判定の読み方

- **PROVED** は検証したモデル、条件、対象イベントの範囲で成立します。未検査のコーナーや実機の動作には一般化できません。
- **FAIL** は違反例があることを示します。フルエディタで判定行を選択し、参照したエッジと反例を確認します。
- **UNKNOWN** は判定不能です。入力の範囲、エッジ順序、未対応条件を確認します。点の探索結果を区間全体の証明とは扱いません。
- エラー時は行番号と診断に従い、括弧、単位、信号名を確認します。Playground は基本条件用です。複数条件や大きな原稿にはフルエディタを使用します。

## 4. オフライン利用と共有

[Timing-prove.html](../download/Timing-prove.html) を保存してブラウザで開きます。「開く」から UTF-8 の .tpp を選びます。電源、論理ゲート、AC 規格表などの機能は「機能を探す」から検索できます。設計データの .tpp は Timing-prove 専用のテキストです。他の言語の処理系で実行しないでください。

コマンドラインで使う場合は同じフォルダに [起動ファイル](../download/timing-prove.cjs) も保存します。Node.js 18 以降を使い、展開したフォルダの直下で実行します。

```sh
node download/timing-prove.cjs check examples/setup.tpp --summary
node download/timing-prove.cjs check examples/adc.tpp --evidence
node download/timing-prove.cjs export examples/pmic-reset.tpp --format ac-spec --table md
```

Playground の計算はブラウザ内で行われます。フルエディタには下書きの復元機能があります。共有端末では保存内容に注意してください。SVG、証明根拠 JSON、レビュー、AI 用の原稿にはソースやコメントが含まれる場合があります。機密情報やメールアドレスを除いてから共有してください。

## 5. 複数の開始条件と公差を検証する

[Power enable](../examples/power-enable.tpp) は、2つの入力がともに H になってから EN を出す例です。遅延は 0.5 ms に無次元の公差 `[0.9..1.1]` を掛けた 0.45〜0.55 ms です。電源は 2.7 ms かけて 3 V に達するため、2.7 V を通過するのは 2.43 ms です。

- `all(A.rising, B.rising)` は遅い入力を待ちます。EN は最速でも 2.45 ms なので条件を満たします。
- `any(A.rising, B.rising)` に変更すると早い入力で動きます。1.45 ms で EN が H になり得るため違反です。
- 検証に必要な分岐が64通りを超えた場合は、この複合トリガの検査は UNKNOWN になります。

AC 規格表を自動単位で表示し、検査ごとに最悪条件だけを確認できます。判定が混在するときは違反を優先し、違反がなく未確定の条件が残るときはその行を表示します。全行はオプション `--worst-only` を外すと確認できます。

```sh
node download/timing-prove.cjs export examples/pmic-reset.tpp --format ac-spec --unit auto --worst-only
node download/timing-prove.cjs export examples/adc.tpp --format pwl --region sample
```

波形のドラッグ時は画面の縮尺に合わせて時刻を丸めます。Alt キーを押しながら移動すると丸めを解除できます。

公差の行は Min 0.9、Typ 1、Max 1.1 で単位は空欄です。公差を掛けた遅延の範囲は 0.45〜0.55 ms です。

```sh
node download/timing-prove.cjs export examples/power-enable.tpp --format ac-spec --unit auto
```

<a id="circuits"></a>

## 6. 回路レビューを試す

[単体 HTML](../download/Timing-prove.html) をブラウザで開き、**出力 → 回路レビュー** を選びます。次の作例は基板ファイルなしで動きます。自分の入力は作例を選ぶ前に保存してください。

| 作例 | 確認すること |
|---|---|
| 系統図の作例 | 電源・GND・リセット・高速信号の接続をたどります。電源の方向や帰路は推定です。自分の KiCad ファイルを選んだら「系統図」を実行し、ネット名と端子の対応を確認します。 |
| 起動と復帰 | Lock が成立する前に ResetN が解除され得るため、起動条件が **FAIL** になります。最悪余裕は −2.5 ms です。 |
| 同時逆算 | 遅延、抵抗、容量、配線長などの候補144通りのうち25通りが成立します。**BOUNDED** は指定候補の範囲に限られます。候補の間の値は別途検査してください。 |
| IBIS + SPICE | 受信端のしきい値交差と Setup・Hold を確認します。簡略化した波形の **SAMPLED** は確認した点だけが対象です。 |

「起動と復帰」の **PROVED** は DPP の不変条件だけを指します。**MATCH** は V53 と SMT の再生結果の一致です。どちらも起動条件の違反を取り消しません。実機は **UNKNOWN** です。設計に適用する前に、実際の端子、部品の保証値、測定条件と照合してください。

CLI では次のコマンドで入力形式と部品一覧を確認できます。ヘルプにある開発用 JSON の例は配布物に含まれません。外部シミュレーションを実行する場合は ngspice を別途用意します。

```sh
node download/timing-prove.cjs circuit --help
node download/timing-prove.cjs circuit --parts
```

## 7. 審査資料を作る

1. Playground で Setup を開き、DATA の立ち上がりだけを 21 ns に変更して再検証します。余裕が −1 ns の FAIL になることを確認します。
2. 「審査資料」で Markdown の結果を保存します。20 ns に修正して再検証すると余裕は 0 ns、19 ns なら +1 ns です。修正前後の結果と原稿をそれぞれ保存してください。
3. 波形付きの審査用 HTML は下記の CLI から作成できます。出力には設計情報が含まれるため、共有前に確認してください。

```sh
node download/timing-prove.cjs review examples/setup.tpp -o review.html
```

PROVED は指定したモデルと条件が対象です。SAMPLED は確認した点に限ります。UNKNOWN は根拠不足です。実測や外部解析との一致だけで実機の安全性は保証できません。

## 8. 波形を直接編集する

[波形エディタ](https://hakura040.github.io/Timing-prove/download/Timing-prove.html) の「詳細（Formal）」を使います。簡易Playgroundで作った原稿は .tpp で保存してから読み込んでください。

1. 「波形」タブがある画面ではそのタブを開き、「＋ 波形を追加」を選びます。信号、バス、クロック、電源ランプ、パルスを選べます。
2. 電源ランプなら開始・終了電圧、開始時刻、ランプ時間を指定します。必要なら両電圧の間にしきい値を指定すると、OK の交点を参照できます。クロックは周期とデューティ、パルスは初期レベルと幅を指定します。
3. 「矢印」または「寸法」で始点と終点を順に選びます。青い丸を選ぶとエッジの移動に追従します。波形上の任意点は時刻が固定されます。「高さを自由に指定」または Shift で行内の高さも選べます。寸法は表示用です。合否の判定には検査条件を追加してください。
4. 図の上で Ctrl または ⌘ を押しながらホイールを回すと拡大縮小します。スマホでは丸を左右にドラッグし、変更を確認して適用します。スクロールは丸の外から始めます。↶ で元に戻せます。

## 9. Grid の位相を調整する

[4相の例を開く](https://hakura040.github.io/Timing-prove/?sample=grid-phase#play)。グリッド編集 → 操作 → 行の位相 で行、角度、周期を選びプレビューします。DSL では `@phase CLK90 90` と書きます。既定の周期は2セルで、1セル10nsなら90°は5nsの遅延です。`@phase CLK90 -22.5 4` は4セル周期で2.5ns進めます。波形上でドラッグしてセルを編集し、注釈でエッジを選ぶと矢印が追従します。Grid は作図用で、タイミング検証には Formal に変換して検査条件を追加します。

## 10. 測定点を明示する

4相の例で最後の行を次のように変更すると、REF と CLK90 の最初の立ち上がりから図の上に実線を引き、5 ns の差を示します。

```
@dimension REF.rising(1) CLK90.rising(1) guide=top,solid "Δt"
```

下に点線を引く場合は `guide=bottom,dashed` を使います。波形エディタでは Grid の「図に注釈を追加」、Formal の「波形・矢印を編集」から寸法線の位置と補助線を調整できます。矢印の曲がり方や文字の位置を変えても測定時刻は変わりません。位相変更時の Grid の端の実線補完は作図専用です。

Formal の ↑ typ は基準クロックの実際の立ち上がり番号です。密な部分では番号を間引きます。バス値は自動配色され、幅に収まらない値は凡例で読めます。
