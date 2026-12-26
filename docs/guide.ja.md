# Timing-prove の使い方

[English](guide.en.md) · [トップ](../README.md)

## 1. 最初の検証

[波形エディタ](../download/Timing-prove.html) を保存してブラウザで開くと、オフラインでも使えます。ZIP を展開した場合は `index.html` を開いてください。[FPGA の動画](../demo/fpga.mp4) ではフルエディタで波形をドラッグする操作を確認できます。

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

[4相の例を開く](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20grid%0A%40title%20%22Clock%20phase%20%20%2F%20%2050%20MHz%22%0A%40step%2010ns%0AREF%20_~_~_~_~_~_~%0ACLK45%20_~_~_~_~_~_~%0ACLK90%20_~_~_~_~_~_~%0ACLK180%20_~_~_~_~_~_~%0ADATA%20X%22IDLE%22%3D%3DX%22ADDR%22%3D%3DX%22WRITE%22%3D%3DX%22ACK%22%3D%3D%0A%40phase%20REF%200%0A%40phase%20CLK45%2045%0A%40phase%20CLK90%2090%0A%40phase%20CLK180%20180%0A%40arrow%20REF.rising%283%29%20CLK90.rising%283%29%20%2290%C2%B0%22%0A%40dimension%20REF.rising%281%29%20CLK90.rising%281%29%20%22%CE%94t%22%0A)。グリッド編集 → 操作 → 行の位相 で行、角度、周期を選びプレビューします。DSL では `@phase CLK90 90` と書きます。既定の周期は2セルで、1セル10nsなら90°は5nsの遅延です。`@phase CLK90 -22.5 4` は4セル周期で2.5ns進めます。波形上でドラッグしてセルを編集し、注釈でエッジを選ぶと矢印が追従します。Grid は作図用で、タイミング検証には Formal に変換して検査条件を追加します。

## 10. 測定点を明示する

4相の例で最後の行を次のように変更すると、REF と CLK90 の最初の立ち上がりから図の上に実線を引き、5 ns の差を示します。

```
@dimension REF.rising(1) CLK90.rising(1) guide=top,solid "Δt"
```

下に点線を引く場合は `guide=bottom,dashed` を使います。波形エディタでは Grid の「図に注釈を追加」、Formal の「波形・矢印を編集」から寸法線の位置と補助線を調整できます。矢印の曲がり方や文字の位置を変えても測定時刻は変わりません。位相変更時の Grid の端の実線補完は作図専用です。

Formal の ↑ typ は基準クロックの実際の立ち上がり番号です。密な部分では番号を間引きます。バス値は自動配色され、幅に収まらない値は凡例で読めます。

## 11. 波形の間に制約を表示する

[操作例を開く](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20formal%0Achart%20%22Startup%20timing%22%20%7B%0A%20%20scale%20%7B%20region%20boot%20%3A%200ns..100ns%20width%20650px%20%7D%0A%20%20rail%20VDD%20%280V..4V%29%20%7B%0A%20%20%20%20threshold%20GOOD%20%3D%202V%0A%20%20%20%200ns%20%3A%200V%0A%20%20%20%20at%2010ns%20%3A%20ramp%280V%20-%3E%203V%2C%20duration%3D30ns%29%0A%20%20%7D%0A%20%20signal%20EN%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2045ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20RESET_N%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2060ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20SYNC%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2075ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Supply%20ready%22%20%3A%20EN.rising%281%29%20-%20VDD.cross%28GOOD%2C%20rising%29%20%3E%3D%2010ns%0A%20%20check%20%22Reset%20delay%22%20%3A%20RESET_N.rising%281%29%20-%20EN.rising%281%29%20%3E%3D%2010ns%0A%7D%0A) と、「図中の制約」が「すべての区間」になります。VDD が 2 V に達する点から EN の立ち上がりまでを点線と矢印で結び、ラベルには必要な時間差 Δt ≥ 10 ns を表示します。実際の間隔は 45 − 30 = 15 ns です。

[最小・最大遅延の図](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20formal%0Achart%20%22Power%20good%20and%20reset%20propagation%22%20%7B%0A%20%20param%20t_pd%20%3D%20%5B1.5ns..4.5ns%5D%0A%20%20scale%20%7B%20region%20power%20%3A%200ns..50ns%20width%20800px%20%7D%0A%20%20signal%20PG1%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20PG2%20%7B%0A%20%20%20%200ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20PG_ALL%20%28delay%3Dt_pd%29%20%3D%20PG1%20AND%20PG2%0A%20%20check%20%22min%22%20%3A%20%28PG_ALL.rising%20-%20PG1.rising%29%20%3E%3D%201.5ns%0A%20%20check%20%22max%22%20%3A%20%28PG_ALL.rising%20-%20PG1.rising%29%20%3C%3D%204.5ns%0A%7D%0A) では PG1 の立ち上がりから PG_ALL の網掛けの両端へ 1.5 ns と 4.5 ns の寸法線を引きます。「typのみ」を選ぶと代表値の 3 ns を矢印で、時間差の min 1.5 ns と max 4.5 ns を文字で示します。検証は全件続けます。

初期表示は全区間です。「個別設定」で制約ごとの表示を変更できます。非表示でも検証します。actual は波形上の時間差です。ばらつきがある場合は代表値 typ と、異なる最悪値 worst を区別します。信号の最小時間は網掛けの終点側の左端、最大時間は右端を使います。両端の時間差が検証値と異なる場合は代表位置を使います。

原稿の `duration=30ns` を `duration=45ns` に変更して検証します。VDD の 2 V 到達は 40 ns となり、EN まで 5 ns しかないため Supply ready が FAIL になります。「違反区間のみ」で絞り込めます。表示は保存した SVG にも反映されます。

時間差、順序、Setup/Hold、パルス幅など、検証で両端が特定できる規格が対象です。複数回評価した場合は代表の組を示します。時間に幅がある場合、位置は標準値です。最悪条件はフルエディタの「出力」→「検証詳細」で確認してください。

## 12. フルエディタで波形を編集する

Grid では範囲選択で反転・繰り返し、左端のエッジ移動とパルス移動ができます。Formal では固定時刻の信号をダブルクリックしてエッジを挿入したり、パルスの幅を保ちながら移動したりできます。複数の点を囲んで選択し、一括移動や整列をプレビューできます。「エッジに吸着」で別信号の時刻に合わせ、Alt で解除します。電源の行にマウスを乗せるかタップすると、直線ランプの終点に緑の点が出ます。横に動かすと時刻、縦に動かすと電圧が変わります。

WebMCP の `draft_datasheet` は出典を含む部品規格とピン接続の JSON から未承認の原稿を作成します。「機能を探す」で「データシート」を検索してください。PDF の読解は利用者が選ぶ AI が行います。引用と適用条件を確認し、仮の波形としきい値を実設計の入力に置き換えてください。

## 13. WaveDrom の波形を検査する

[変換済みの例を波形エディタで開く](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20formal%0Achart%20%22Timing%20Chart%22%20%7B%0A%20%20scale%20%7B%20region%20frame%20%3A%200ns..35ns%20width%20160px%20%7D%0A%20%20%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%20%20%2F%2F%20WaveDrom%20windows%20%5Bstart%2Cend%29%20in%20ns%20%5B%7B%22id%22%3A%22CLK%22%2C%22startNs%22%3A5%2C%22endNs%22%3A35%7D%2C%7B%22id%22%3A%22D%22%2C%22startNs%22%3A0%2C%22endNs%22%3A30%7D%5D%0A%20%20%2F%2F%20Initial%20signal%20levels%20may%20extend%20left%20for%20display.%20X%2FZ%20releases%20are%20not%20recommended%20as%20timing%20references.%0A%20%20signal%20CLK%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2010ns%20%3A%20L%0A%20%20%20%2015ns%20%3A%20H%0A%20%20%20%2020ns%20%3A%20L%0A%20%20%20%2025ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20D%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2010ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Setup%22%20%3A%20CLK.rising%282%29%20-%20D.rising%281%29%20%3E%3D%205ns%0A%7D%0A%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%2F%2F%20D%20%C2%B7%20Final%20value%20held%20to%2035ns%0A%2F%2F%20Original%20Grid%0A%2F%2F%20%40mode%20grid%0A%2F%2F%20%2F%2F%20WaveDrom%20%C2%B7%20drawing%20only%20%2F%20%E4%BD%9C%E5%9B%B3%E5%B0%82%E7%94%A8%20%C2%B7%201%20cycle%20%E2%89%88%201ns%20%28illustrative%29%0A%2F%2F%20%40step%200.5ns%0A%2F%2F%20%40waveview%20%7B%22cycle%22%3A2%7D%0A%2F%2F%20CLK%20~_~_~_%0A%2F%2F%20%40decorate%20CLK%20%7B%22clockStart%22%3A%22H%22%2C%22sharp%22%3A%5B0%2C1%2C2%2C3%2C4%2C5%5D%2C%22marks%22%3A%5B%5B0%2C%22up%22%5D%2C%5B2%2C%22up%22%5D%2C%5B4%2C%22up%22%5D%5D%7D%0A%2F%2F%20D%20__~~~~%0A%2F%2F%20%40phase%20D%20-180%202%0A%2F%2F%0A) と、D の立ち上がりは 10 ns、CLK の2回目の立ち上がりは 15 ns です。check 行の下限を 5ns から 6ns に変えると、検査がやり直され、PROVED から FAIL に変わります。

自分で変換するには [JSON5 原稿](../examples/wavedrom-setup.json5) を保存して、[波形エディタ](https://hakura040.github.io/Timing-prove/download/Timing-prove.html) にドロップします。Grid で図を確認し、「詳細（Formal）に変換」で基準周期を入力します。この例は 10ns です。開始に D.rising(1)、終了に CLK.rising(2)、下限に 5ns を指定して適用します。

先頭クロックの初期値を表すため、この例では原点を 5 ns ずらしています。各行の有効範囲はコメントの windows に記録されます。未割当データと除外行を確認してください。自由曲線や注釈は検査対象外です。実際の周期や省略時間を確認し、制約を追加するまで結果は NO_CHECKS です。

`node download/timing-prove.cjs import-wavedrom examples/wavedrom-setup.json5 --cycle 10ns > draft.tpp`

## 電源の起動と遮断を別々に検査する

[電源ON・OFFの単調性を試す](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=chart%20%22Power%20cycle%22%20%7B%0A%20%20rail%20CORE%20%280V..1.3V%29%20%7B%0A%20%20%20%200ms%20%3A%200V%0A%20%20%20%20at%201ms%20%3A%20ramp%280V%20-%3E%201.1V%2C%20duration%3D1ms%29%0A%20%20%20%20at%2010ms%20%3A%20exp%281.1V%20-%3E%200V%2C%20tau%3D1ms%29%0A%20%20%7D%0A%20%20check%20%22Core%20ON%22%20%3A%20monotonic%28CORE%2C%20rising%2C%20transition%3D1%29%0A%20%20check%20%22Core%20OFF%22%20%3A%20monotonic%28CORE%2C%20falling%2C%20transition%3D2%29%0A%7D%0A)。先頭の定電圧を除き、電圧の指定を記述順に1から数えます。

```tpp
check "Core ON" : monotonic(CORE, rising, transition=1)
check "Core OFF" : monotonic(CORE, falling, transition=2)
```

2段階で立ち上がる場合は `transition=1..2` で接続部も検査できます。区間を省略すると、従来どおり全体を検査します。モデルにないリンギングは実測で確認してください。

## 波形エディタの操作

- 「波形を追加」のグループから「＋ 新規グループ」を選び、名前と波形を一緒に登録できます。
- エッジをドラッグし、確認欄で移動先と調整幅を入力します。右図は変更案を示します。保存・出力の前に「変更を適用」を押してください。
- 矢印を右クリックし、右図で青い丸や曲線、ラベルをドラッグします。左の数値入力で微調整できます。
- 検査詳細の From または To を押すと、本図の対象波形を強調します。本図の typ と検査の worst は異なる場合があります。
- 「AI連携」でローカルの .tpp または原稿入り .svg を選ぶと、同一ファイルの更新を追跡します。手編集は保存してから再読込してください。8秒間応答がなければ再読込するか、連携を解除して「開く」をお試しください。
- TimingDesigner の取込後は不足情報を確認し、実際の制約値を追加してから検証してください。
- 信号やバスの名前をプロパティで変えると、検査式の参照も書き換えます。`non_overlap(A == H, …)`、`mutex`、`cycles(…, during …)`、`while … assert` の中のレベル判定も対象です。
- オシロスコープの CSV は、Tektronix・Rigol・Keysight の前置き行があっても見出しと時刻の単位を読みます。VCD の実数（real）の変数は、電圧の階段波形として取り込みます。

## 矢印・寸法・注記を図の上で動かす

矢印、寸法、注記、ハイライト、自由テキスト、検査の区間は、図の上で直接ドラッグできます。時刻、検査の条件、判定は変わりません。

1. 曲線の中央、ラベル、注記をドラッグします。寸法と検査の区間は、線が上下、文字が左右と上下に動きます。離すと原稿の1行だけを書き換え、「元に戻す」で1回ずつ戻せます。
2. 選択中は矢印キーで1px、Shift を押しながらで10px動きます。続けて押した分は1回の変更になります。
3. スマホでは注釈をタップして選んでからドラッグします。選ぶ前は、注釈の上でも図をスクロールできます。
4. ドラッグ中に Esc を押すか、図の外で離すと、原稿は変わりません。図の下の「自動配置に戻す」で元の位置に戻せます。
5. 上限か図の端に達すると、丸と枠の色が変わり「これ以上は動かせません」と表示します。

位置は原稿の `shift=`、`offset=` と、検査ごとの `place check "名前" shift=… offset=…` の行に保存します。40.48 以前の版はこれらを読めません。

## 指定した時間範囲だけを画像にする

1. [フルエディタ](https://hakura040.github.io/Timing-prove/download/Timing-prove.html)で原稿を開きます。図の上には表示範囲のバーが常に出ており、原稿に `view` がなければ全区間です。「表示範囲」から区間を選ぶか、時刻で決める場合は「時刻を指定…」を選びます。
2. 開始・終了時刻を単位付きで入力します。[電源サイクルの例](../examples/power-cycle.tpp)では、0ms〜4ms で起動部分を切り出せます。スライダーと ◀ ▶ も使えます。操作すると、その範囲が原稿に `view` の行として書き込まれ、図が切り替わります。「全区間」を押すと `view` の行を消します。どちらも「元に戻す」で取り消せます。検査は常に全区間が対象で、範囲に出ない違反は件数で知らせます。
3. 「出力」から SVG または PNG を選ぶと、表示中の範囲を保存します。繰り返し使う範囲は「★」から名前を付けてブラウザに最大16組保存できます。同名で保存すると上書きされます。

Formal と Grid の両方で使えます。シナリオ形式の原稿では使えません。省略区間を含めて時間軸を連続表示し、両端が収まる矢印と寸法を表示します。解析条件は変わりません。部分図には全体の判定バッジを入れません。原稿の全文（`view` の行を含む）は SVG に埋め込まれ、波形エディタで開き直すと同じ範囲で表示します。

TimingDesigner の取り込み時は指定の終了時刻で表示を止めます。指定がなければ保存イベントなどから終了時刻を推定します。範囲外の時刻は警告欄で確認できます。

## クロック終端の検査

40.32 より前の版で、クロックが High の途中で図が終わり、最後の立ち下がりやそれに依存する信号を検査していた場合は、元の原稿を最新版で開き直し、再検査してください。必要に応じて波形ファイルも再出力してください。

例として、0ns から始まる周期 50ns、デューティ 50% のクロックでは、3回目の立ち下がりは 125ns です。原稿の scale が 110ns までなら、CLK.falling(3) の直接参照は ERROR になります。scale の終了を 125ns 以降に延ばすと、105ns の立ち上がりとの差は 20ns になり、上限 10ns の検査は FAIL です。「範囲を指定して出力」は画像だけを切り出すため、解析範囲を延長できません。

Grid の自由テキストは %20 54 ラベル のように有限の座標と文字列を指定します。行編集が注釈により拒否されたときは、表示された注釈の参照先を確認してください。

ジッタがクロックの有効化時刻をまたぐと、最初の有効エッジが変わります。終端より後の公称エッジも、ジッタやデューティ比によって終端の内側に入る場合があります。40.32以前でこのような条件があれば、全エッジ検査や派生信号の検査も再実行してください。許容範囲内の具体例で違反すれば FAIL、網羅できない場合は UNKNOWN です。反例は違反する一例で、必ずしも最悪値ではありません。

## VS Code で使う

VS Code 1.101 以降が必要です。導入後はオフラインで動きます。

**マーケットプレイスから入れる（おすすめ）**

1. VS Code の左端の拡張機能のアイコン（または `Ctrl+Shift+X`、macOS では `Cmd+Shift+X`）を押します。
2. 検索欄に `Timing-prove` と入力し、発行者が `hakura040` のものを選んで「インストール」を押します。

[マーケットプレイスのページ](https://marketplace.visualstudio.com/items?itemName=hakura040.timing-prove)の「Install」からも入れられます。コマンドパレット（`Ctrl+P`）に `ext install hakura040.timing-prove` と入力しても同じです。新しい版が出ると、VS Code が自動で更新します。

**ファイルから入れる**

社内のネットワークなどでマーケットプレイスにつながらない場合は、[Releases](https://github.com/hakura040/Timing-prove/releases) から `.vsix` をダウンロードし、拡張機能の画面で `…` →「VSIX からのインストール…」を選びます。この場合、更新は自動では届きません。

- `.tpp` を開くと、横に波形を表示し、入力のたびに検査します。違反と判定できない検査は原稿の行に表示し、反例と条件別の判定は下の `Timing-prove` パネルに出ます。
- 波形の上でエッジ（複数の一括移動と別のエッジへの吸着を含む）、ランプの終点、矢印や寸法を動かせます。波形、矢印、寸法、検査の追加と、Grid のセルの塗り分けもできます。
- 違反した検査の「修正案を探す」は、すべての条件で検査した案だけを示します。
- SVG・PNG・SPICE PWL・SDC・SystemVerilog などに書き出せます。VCD、CSV、WaveDrom、TimingDesigner、IBIS と、Timing-prove で書き出した SVG を取り込めます。
- GitHub Copilot などの AI から検査を使えます。AI が書いた原稿も、すべての条件で検査してから反映します。

部品ライブラリの編集、回路レビューの画面、プロジェクトの ZIP は、波形エディタ（HTML 版）を使ってください。

## 図の右クリック

波形、矢印、注釈を右クリックすると対象の編集に進めます。図の余白では波形の追加や全体表示を選べます。Grid では行の追加やセル編集ができます。Playground の図では DSL 編集や保存を選べます。ブラウザ標準メニューは Shift を押しながら右クリックします。
