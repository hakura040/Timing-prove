# Timing-prove for VS Code — 詳しい使い方 / Full guide

拡張機能の紹介は [README](https://marketplace.visualstudio.com/items?itemName=hakura040.timing-prove)、日本語の紹介は [README.ja.md](README.ja.md) にあります。
An overview is on the [Marketplace page](https://marketplace.visualstudio.com/items?itemName=hakura040.timing-prove).

## 導入 / Install

VS Code の拡張機能の画面で `Timing-prove` を検索してインストールします。VS Code 1.101 以降が必要です。ネットワークにつながらない PC では、[Releases](https://github.com/hakura040/Timing-prove/releases) の `.vsix` を、拡張機能の画面の `…` → `VSIX からのインストール…` で入れられます。

Search for `Timing-prove` in the Extensions view and install it. VS Code 1.101 or newer. On a computer without network access, install the `.vsix` from Releases with `…` → `Install from VSIX…`.

## できること / Features

- 入力が止まると標準条件を検査し、違反と未確定を該当行に表示します。
- 開いたとき、保存したとき、`全条件を検査` を実行したときは、PVT・ばらつき・シナリオを含む全条件を検査します。
- 参照名を間違えた場合は、電球（Quick Fix）から候補で置き換えられます。
- 波形を原稿の横に開けます（エディター右上のボタン、`Ctrl+K V`（Mac は `⌘K V`）、または波形を閉じているときにステータスバーに出る `波形を開く`）。エッジをクリックすると原稿の行へ、原稿でカーソルを動かすと該当するエッジへ移ります。
- 波形を直接編集できます。エッジと注釈の移動、波形・矢印・寸法・検査の追加、Grid のセル塗りに対応し、原稿は自動で書き換わります。動かした直後に、検査の余裕がどう変わったかを示します。
- 波形の値、名前、規格、注釈の端点は、図の横のフォームで変更できます。表計算ソフトからの貼り付けにも対応します。
- 合格する値の範囲、余裕が最大になる値、ほかの原稿との違い、実測波形や回路の検査結果を調べられます。
- 波形は拡大・縮小でき、検査の区間と規格値を重ねて表示します。
- 波形を SVG、PNG で保存し、PNG でコピーできます。
- `新しい図を作る` で、白紙または分類された作例から始められます。
- 波形の一部の時間だけを表示できます。選んだ範囲は原稿の `view` の行になります。
- SVG、PNG、SPICE PWL、SDC、SystemVerilog、AC規格表、検査結果、審査用HTML を書き出せます。VCD、CSV、WaveDrom、TimingDesigner、IBIS のファイルと、Timing-prove で書き出した SVG を新しい原稿として取り込めます。
- `project.json` にまとめた複数の図を一度に検査し、1つの審査用HTMLに保存できます。
- 違反した `check` の上の `反例を波形で見る` で、規格を破る組合せを波形と数値で確認できます。
- 下の `Timing-prove` パネルに、検査ごとの規格・最悪値・余裕・反例と、条件別の判定を表示します。行をクリックすると原稿と波形が連動します。
- 左の `Timing-prove` に検査、パラメータ、AI接続の一覧を表示します。
- 補完、ホバー（イベント時刻とパラメータの値）、定義へ移動、参照の一覧、名前の変更（F2）を使えます。検査結果が変わる名前変更は行いません。
- 違反した `check` の `修正案を探す` で、区間の端やパラメータの値を変える案を作ります。案は全条件で再検査し、ほかの検査を悪化させるものは出しません。
- パラメータのビーカーのボタンで別の値を試し、変更前後を全条件で比べられます。
- 色分け、スニペット（`chart`、`grid`、`check-setup` など）を使えます。
- 検査は別スレッドで動きます。ステータスバーから取り消せます。

Zoom the waveform, see the checked intervals on it, and save it as SVG or PNG. Change values, names, limits and annotations in a form beside the picture. Search passing values, optimize margins, compare charts, and check measured waveforms and circuits. Export SPICE PWL, SDC, SystemVerilog, an AC table, check results and a review HTML, import VCD, CSV, WaveDrom, TimingDesigner and IBIS files and SVG images saved by Timing-prove, and check all charts of a `project.json` together. Drag one or several edges and annotations, snap to other edges, add waveforms, arrows, dimensions and checks, or paint Grid cells directly on the waveform. Completion, hover, definition, references and rename work on chart names. `Find repairs` on a violated check proposes a new range end or value, and the beaker button tries your own value. Every proposal is checked in all conditions before you can apply it. The waveform opens beside the chart (the button at the top right of the editor, `Ctrl+K V` or `⌘K V`, or `Open waveform` in the status bar while it is closed), and clicks move between edges, checks and source lines. Counterexamples and results by condition are in the Timing-prove panel. Checks run while you type (base conditions) and on open or save (all conditions). Violations and inconclusive results appear on the source line. Misspelled references offer replacements. Checks run off the UI thread and can be cancelled from the status bar.

## 判定の読み方 / Reading the verdict

| 表示 / Status | 意味 / Meaning |
| --- | --- |
| 合格 / passed | 表示した範囲の検査がすべて証明された。`標準条件のみ` は全条件の合格ではない / Proved for the scope shown |
| 合格・余裕なし / pass, no margin | 合格だが余裕がちょうど0。部品のばらつきを見込めない / Proved, but the margin is exactly zero |
| 違反 / violated | 規格を満たさない条件がある / A limit is not met |
| 未確定、時間切れ / inconclusive, timed out | 証明も反証もできていない。合格ではない / Not a pass |
| 再検査待ち、検査中 / waiting, checking | 編集後の判定はまだない / No verdict for the current text yet |

原稿を編集すると、以前の判定はその時点で消えます。波形は薄く表示し、`再検査中` と示します。判定と反例の波形は、検査が終わるまで最新として扱いません。

## 波形の直接編集 / Editing on the waveform

| 操作 / Action | 方法 / How |
| --- | --- |
| エッジの移動 / Move an edge | ドラッグ。`Alt` で丸めなし、`Esc` で取消 / Drag. `Alt` turns rounding off, `Esc` cancels |
| 電源ランプの終点 / End of a ramp | 緑の点を横にドラッグで時間、縦で電圧。`F2` か右クリックで値を入力 / Drag the green point sideways for time, up or down for voltage |
| 時刻の指定 / Enter a time | エッジを選んで `F2`、または右クリック →`時刻を入力…`。`12ms`（時刻）か `+500us`（移動量） / Press `F2` on an edge, or use the right-click menu |
| 複数のエッジ / Several edges | 余白からドラッグで囲むか、`Shift`＋クリックで選ぶ。どれかをドラッグすると、まとめて同じ量だけ動く。移動量の入力、先頭に揃える、連動するエッジの選択は下の操作欄から / Drag a box from an empty place, or `Shift`+click. Drag one of them to move all, or use the bar below |
| パルスの移動 / Move a pulse | パルスの上で右クリック →`前後のエッジを選択`。片方をドラッグすると、幅を保って動く / Right-click the pulse, choose both edges, then drag one |
| ほかのエッジに合わせる / Meet another edge | `吸着` をオンにしてドラッグ。合った相手の名前が `↦` の後に出る。`Alt` で一時的に無効 / Turn on `Snap` and drag. The edge it meets is named after `↦`. `Alt` turns it off for the moment |
| エッジの追加と削除 / Add or remove an edge | 信号の線をダブルクリックで追加。右クリックか `Delete` で、次のエッジまで消す / Double-click a signal to add. Right-click or `Delete` removes up to the next edge |
| 注釈の移動 / Move an annotation | 矢印、寸法、注記、強調、文字をドラッグ。クリックで選ぶと、矢印キーで1px、`Shift` で10px / Drag it, or click it and use the arrow keys (10 px with `Shift`) |
| 注釈の変更と削除 / Change or delete an annotation | 選んで下の操作欄を使うか、右クリック。`端点と書式を変更…` で両端のエッジや時刻、文字、寸法線の位置を変える / Use the bar below the picture or the right-click menu. `Change ends and style…` changes both ends, the text and the dimension line |
| 波形を表で編集 / Edit as a table | 波形を右クリック →`波形を表で編集…`。エッジ、ランプ、しきい値、クロックの区間、パルス列 / Right-click a waveform: edges, ramps, thresholds, clock windows and pulse trains |
| プロパティ / Properties | エッジを右クリック →`プロパティ…`。名前、極性、遅延、共有する範囲、関連する規格 / Right-click an edge: name, polarity, delay, its scope and related limits |
| パラメータと規格の表 / Parameters and limits | `その他…` →`パラメータと規格の表…`。表計算ソフトから貼り付けできる / `More…`. Paste from a spreadsheet |
| 省略記号、エッジの矢印 / Omission marks, arrowheads | `その他…` か、波形の右クリック / `More…` or the right-click menu |
| 描く検査を選ぶ / Choose drawn checks | `その他…` →`波形に描く検査を選ぶ…`。画像にも同じ指定を使う / `More…`. Images follow the choice |
| 波形の追加 / Add a waveform | `＋ 波形`。種類、名前、値を入力してから、エッジをドラッグで合わせる / `+ Waveform`, then drag its edges into place |
| 矢印、寸法 / Arrow, dimension | `矢印` か `寸法` を選び、エッジか波形の上の点を2つ順にクリック / Pick the tool, then two edges or points on waveforms |
| 検査 / Check | `検査` を選び、2つのエッジをクリックして規格（`>= 10ms` など）と名前を入力 / Pick two edges, then enter a limit and a name |
| Grid のセル / Grid cells | `L`、`H`、`Z`、`バス` を選び、セルをドラッグ / Pick a level, then drag over cells |
| Grid の寸法と強調 / Grid marks | `寸法` か `強調` を選び、範囲をドラッグして文字を入力 / Pick `Dimension` or `Highlight` and drag over cells |
| Grid のエッジとパルス / Grid edges and pulses | `エッジ移動` か `パルス移動` を選んでドラッグ。動かす・塗る単位（セル数）も選べる / Pick `Move edge` or `Move pulse` and drag. The step in cells can be set |
| Grid の範囲 / Grid cells in a range | `範囲` でドラッグすると、反転、繰返し、コピー、貼り付け / Drag with `Range` to invert, repeat, copy or paste |
| Grid の行と注記 / Grid rows and notes | 行を右クリック。追加、複製、移動、削除、注記、位相、グループ、長さ / Right-click a row. Also phase, group and length |
| Grid を詳細に変換 / Convert Grid to Formal | `その他…` →`詳細（Formal）に変換…`。新しい原稿を開き、元の図は変えない / `More…`. Opens a new chart and keeps the old one |
| 拡大・縮小 / Zoom | `−` `＋`、または `Ctrl`＋ホイール / `−` `＋`, or `Ctrl` and the wheel |
| 検査の区間の移動 / Move a checked interval | 線をドラッグすると上下に、文字をドラッグすると左右にも動く。右クリックで自動配置に戻す / Drag its line up or down, or its text sideways. Right-click it to reset |
| 検査の区間 / Checked intervals | `検査: すべて`、`違反だけ`、`非表示`。右クリックで反例、修正案、結果へ / Show all, violated or none. Right-click one for more |

- 右クリックすると、その場所でできる操作の一覧が出ます。図全体の操作は、上の `その他…` にもあります。
- フォームは `適用` か `Enter` で書き込み、1回の Undo で戻せます。書き込めない値では理由を示し、入力した内容を残します。`Esc` で閉じます。開いている間に原稿が変わると、フォームは閉じます。
- エッジを動かすと、判定か余裕が変わった検査を `Min: +5ns → 違反 -850ps` のように図の上に示します（標準条件での比較）。すぐ横の `元に戻す` で戻せます。
- 選んだエッジのうち1つでも動かせない場合は、すべて動かしません。原稿を編集して行が別のエッジを指すようになると、選択は外れます。
- 吸着は、時刻に幅があるエッジ、動かすエッジに連動するエッジ、同じパラメータで時刻が決まるエッジには合わせません。
- 注釈の位置は、時刻と検査の結果に影響しません。`after` などから自動で引いた矢印は動かせません。
- 検査の区間の位置は、`place check "検査名" shift=.. offset=..` という別の行に保存します。検査の行と規格は変わりません。
- 動かせる上限か図の端で止まったときは、操作欄に理由が出ます。
- マウスを乗せた行の編集点だけが濃く表示されます。
- ランプの電圧を変えると、同じ電圧から続く次のランプも合わせて変わります。幅のある時間（`[2ms..4ms]`）は原稿で変更します。
- 1回の操作は1回の Undo（波形の上でも `Ctrl+Z`）で戻ります。波形の上で `Ctrl+Z` を押すと、フォーカスは原稿へ移ります。操作後は通常の検査が走ります。
- 遅延がパラメータで決まるエッジを動かすと、パラメータの値を変えます。同じパラメータを使う箇所も動きます。変えた名前はステータスバーに出ます。
- 操作中に原稿が変わった場合は書き換えません。順序が逆になる移動、表示範囲外、負の最小値も理由を示して中止します。
- 時刻に標準値を使うため、条件別、反例、最悪ケースの波形では編集できません。`標準` の表示に戻してください。取り込んだ部品の値、`repeat` で作ったエッジ、クロックのエッジは原稿で変更します。

One gesture is one undo, also with `Ctrl+Z` on the waveform, and is followed by a normal check. Moving an edge whose delay is a parameter changes the parameter, so other uses move too. Nothing is written if the chart changed in the meantime. Only the typical waveform can be edited. Included parts, repeated edges and clock edges cannot be dragged.

## 表示する時間の範囲 / Shown time range

波形の上に、表示範囲のバーと選択欄が常に出ます。原稿に `view` がなければ全区間です。選択欄で領域やフェーズ、入力した時刻（例 `2ms..12ms`）を選ぶか、バーのつまみを動かすか、`◀` `▶` で前後へ移動すると、その範囲を原稿の `view` の行に書きます。`全区間` を選ぶと `view` の行を消します。どちらも元に戻せます。

- よく使う範囲には名前を付けられます（`この範囲に名前を付ける…`）。名前はこのPCに保存し、原稿には書きません。
- 範囲は表示だけに使い、検査は常に全区間を対象にします。範囲に出ない違反があれば件数を赤で示し、クリックで全区間に戻します。
- 反例を開くと全区間に戻ります。

The range bar is always shown. Moving it, or choosing a range, writes a `view` line to the chart, and Full span removes it. The range only changes the picture. Ranges can have names, which stay on this computer. Checks always cover the full span, and violations outside the range are counted in red.

## 書き出しと取込 / Export and import

コマンド `書き出し` は、エディターと波形の右上の `…`、または検査一覧の `…` にもあります。

| 形式 / Format | 内容 / Content |
| --- | --- |
| SVG、PNG | 波形の画像。表示範囲と検査の区間は、画面の指定と同じ。配色を選べる。SVG には原稿の全文が入る / The waveform with the range and the checks on screen. An SVG also holds the whole chart text |
| SPICE PWL（`.cir`） | 標準・最小・最大の時刻の入力波形。論理 High の既定は 3.3V / Stimulus, logic high 3.3V by default |
| SDC | 汎用、Vivado、Quartus / Generic, Vivado or Quartus |
| SystemVerilog | テストベンチの波形 / Testbench stimulus |
| AC規格表 / AC table | 規格、計算した最悪値、余裕。Markdown、HTML、CSV / Limits, worst values and margins |
| 検査結果（Markdown） / Check results | 条件ごとの判定と違反 / Verdicts and violations by condition |
| 審査用HTML / Review HTML | 波形、検査、反例をまとめた1ファイル / Waveforms, checks and counterexamples |

- 画像以外の出力は CLI の `export -o`、`review -o` と同じバイト列です（審査用HTMLは作成時刻を除く）。`オプションを指定…` では CLI と同じ書式を使えます。
- 書き出しは画面の内容（未保存の変更を含む）が対象です。保存先を選ぶ間に原稿が変わった場合は保存しません。原稿や部品のファイルには上書きしません。
- PWL、SDC、SystemVerilog には検査の合否が入りません。合格を確認できていない原稿では、保存後に知らせます。
- シナリオを含む原稿では、書き出すシナリオを選びます。
- 表示範囲を絞った SVG にも、範囲の外を含む原稿の全文が入ります。見せたくない内容がある場合は PNG を使ってください。SVG を取り込むと、保存したときの範囲で表示します。
- 取込は新しい無題の原稿を開きます。元のファイルは変えません。TimingDesigner では、図だけか、検査に使う時刻と制約の候補も含めるかを選びます。候補は、`TimingDesigner の制約から検査を追加…` で内容を確認して追加するまで検証しません。IBIS からは、部品のJSONか、値を確認するための原稿を作ります。
- 書き出しには、信頼したワークスペースが必要です。

Except for images, exports have the same bytes as `export -o` and `review -o` on the command line, apart from the creation time in the review HTML. Nothing is saved if the chart changes while you choose the place. PWL, SDC and SystemVerilog files do not carry verdicts, so you are told if the chart is not proved. Imports open as a new untitled chart.

## 探索と比較 / Searches and comparisons

コマンド `範囲の探索・余裕の最大化・比較・実測や回路の検査`、波形の `その他…`、左の `パラメータ` の一覧から始めます。結果は下のパネルの `探索・比較` に出ます。

| 種類 / Study | 内容 / Result |
| --- | --- |
| 合格する値の範囲 / Passing values | 1つの時間のパラメータについて、合格と違反の範囲、境目、決めている検査 / Passing and failing ranges of one time parameter |
| 違反を直す値、余裕が最大になる値 / Repairs, most margin | 刻みごとの判定と余裕 / Verdicts and margins at each step |
| 2つの値の組合せ / Two values | 合格する組合せの表 / A table of passing combinations |
| ほかの原稿、保存済みの内容との比較 / Another chart, the saved file | 変わった検査と、失った合格 / Changed checks and lost passes |
| 実測波形 / Measured waveforms | SPICE・オシロスコープの表、VCD と検査の照合。信号は `実測の信号=図の波形` で対応させる / SPICE or oscilloscope text and VCD. Map signals as `measured=chart` |
| 回路と基板、SI遅延 / Circuits, SI delay | 回路JSON、KiCad、ネットリスト、IBIS / Circuit JSON, KiCad, netlists and IBIS |

- 調べるだけで、原稿は変えません。`値を試す` は、全条件で前後を比べる `修正案` に渡します。
- 点だけを調べた結果と、範囲の中をすべて調べた結果を区別して示します。
- 原稿を編集すると結果は消えます。すべてのデータは JSON で開けます。
- 実測の照合は、その波形だけの結果です。回路の検査は、入力したモデルの計算結果です。どちらも実機の合格を示しません。

Studies never change the chart. `Try value` passes a value to the proposal, which compares all conditions first. A result disappears when the chart changes. Measurements cover the one waveform, and circuit reviews cover the model only.

## 単体HTML版にだけある機能 / Only in the single HTML file

部品ライブラリの編集画面とピンの割当、回路レビューの専用画面（拡張では表とJSON）、設計審査の記録、プロジェクトのZIPと Design Kit の変更案は、[単体HTML版](https://github.com/hakura040/Timing-prove/releases)を使ってください。

The part library editor with pin assignment, the map of the circuit review (a table and JSON here), design review records, project ZIP files and Design Kit changes are in the single HTML file only.

## 複数の図 / Several charts

左の `複数の図` から、`project.json` に登録した図（最大32）を全条件で検査します。結果は CLI の `check-project` と同じです。

- 検査の対象は保存済みのファイルです。未保存の変更があれば、保存してよいか確認します。
- 登録したファイルが変わると、結果はその時点で消えます。再検査してください。
- `project.json` がない場合は、フォルダー内の原稿を並べた下書きを作れます。
- `@shared`（共通パラメータ）と `@kit`（Design Kit）を使う図は、単独で開いても `project.json` を読んで同じ内容で検査します。
- 右上のボタンで、全図をまとめた審査用HTMLを保存できます。

`Several charts` checks all charts of a `project.json` in all conditions, from the saved files, like `check-project`. The result disappears when one of the files changes. A chart with `@shared` or `@kit` is checked with its project also when you open it alone.

## 修正案の適用 / Applying a proposal

- 適用できるのは、いまの原稿に対する全条件の再検査が終わった案だけです。原稿を編集すると案は失効します。
- `差分` で変更箇所、表で検査ごとの前後を確認できます。適用は1回の Undo で戻せます。
- 案の値を部品や回路で実現できるかは検査していません。データシートと設計で確認してください。
- 自動の修正案は、時間の余裕を持つ検査が対象です。値を直接書いた時間のパラメータを1つ変えます。それで直らない場合は、原稿に直接書いた時刻や遅延を1か所ずらします。計算式の値、電圧、構成の変更は対象外です。

Only a proposal checked in all conditions for the current text can be applied, and one undo reverts it. Whether parts and circuits can meet the value is not checked. Automatic repairs change one literal time parameter, or else move one time that is written in the chart.

## AI から使う / Using it from an AI tool

| AI | 接続 / Connection |
| --- | --- |
| GitHub Copilot（エージェントモード） | 設定は不要。ツールは最初から一覧に出る / No set-up. The tools are always listed |
| Claude Code | `AI接続` で選ぶと `.mcp.json` に項目を追加 / Adds an entry to `.mcp.json` |
| ChatGPT（Codex） | `AI接続` で選ぶと `.codex/config.toml` に項目を追加 / Adds an entry to `.codex/config.toml` |

### GitHub Copilot

1. `.tpp` を開きます。フォルダーを開いていなくても使えます。
2. 左の `Timing-prove` → `AI接続` → `GitHub Copilot` を選ぶと、チャットに検査を頼む文が入ります。送信してください。
3. 自分で書くときは、チャットのモードを `エージェント` にします。`#timingCheck` のように書くと、ツールを名指しできます。

| ツール | できること |
| --- | --- |
| `#timingHelp` | 書き方と作例を調べる |
| `#timingRead` | 原稿（未保存の内容を含む）と検査結果を読む |
| `#timingWrite` | 原稿を検査してエディタに書き込む。新しい図も作る |
| `#timingCheck` | 全条件で検査し、反例を返す |
| `#timingRange` | 合格する値の範囲を探す |
| `#timingTry` | 値を変えた結果を比べる |
| `#timingImport`、`#timingExport` | WaveDrom・VCD・CSV からの変換、PWL・SDC・SystemVerilog への変換 |
| `#timingShow` | 原稿の行と波形の位置を示す |

頼み方の例: 「3.3V が立ち上がってから 10ms 後にリセットを解除する図を作って、検査して」

ツールが見つからないときは、`AI接続` の `GitHub Copilot` の表示を見てください。`ツール 9個` なら登録済みです。`ツールが無効です` のときは、VS Code の設定 `chat.extensionTools.enabled` を確認します。会社や学校の管理者が止めている場合もあります。登録済みなのに使われないときは、チャット欄のツールのボタンを開き、`Timing-prove` にチェックがあるか確認してください。

Open a `.tpp`, then choose `Timing-prove` → `AI` → `GitHub Copilot`. No folder or set-up is needed. In agent mode, name a tool with `#timingCheck`, or simply ask. If no tool is found, check `chat.extensionTools.enabled` and the tools button of the chat.

### AI による書込み / Writing by AI tools

- AI が書いた原稿は、全条件で検査してからエディタに入ります。エラーのある原稿は書き込まず、該当行を AI に返します。
- 書込みは1回の Undo で戻せます。既存の原稿は未保存のままなので、確認してから保存してください。新しいファイルは保存されます。
- 規格の緩和、検査や条件の削除、悪化する検査がある変更は、直接書き込みません。`修正案` に差分を示し、適用するかを利用者が決めます。
- 検査中に原稿を編集した場合は、書き込まずに中止します。
- 違反が残る原稿も、エラーがなければ書き込みます。結果は `検査と反例` で確認してください。
- すべての変更を自分で確認するには、設定 `timing-prove.ai.write` をオフにします。

Charts of an AI tool are checked in all conditions and then written to the editor. Charts with errors are not written. One undo restores the old text. Changes that loosen, remove or worsen a check wait for you. Turn off `timing-prove.ai.write` to review every change.

### Claude Code と Codex / Claude Code and Codex

- 書き込む前に差分を表示し、承認した内容だけを書きます。他の設定は変えません。同じ場所をもう一度選ぶと解除します。
- 同名の別の設定がある場合と、安全に編集できない形式の場合は変更しません。
- Claude Code と Codex には Node.js 18 以上が必要です。Claude Code と Codex 自身も、初回に接続の許可やフォルダーの信頼を求めます。
- 追加する項目にはこのPCのパスが入ります。共有リポジトリにはコミットしないでください。
- 接続した AI は、開いているフォルダーの保存済みファイルに加え、画面で開いている原稿を未保存の内容と選択行を含めて読めます。行の強調と、上の条件での書込みもできます。止めるには設定 `timing-prove.ai.editor` をオフにします。
- 画面と連動するツールは、AI の作業フォルダーが VS Code で開いているフォルダーか、その中のフォルダーのときに使えます。どの VS Code でも開いていないフォルダーで作業している場合は、AI に足りないフォルダーと VS Code で開いているフォルダーの一覧を返すので、AI が作業フォルダーを変えるか、利用者に VS Code でフォルダーを開くよう頼みます。
- AI がファイルを直接変えた場合は、全条件で再検査し、規格の緩和や検査の削除があれば通知します。値だけの変更は通知しません。
- 画面との連動は、このPCの同じ利用者だけが使える経路で、ウィンドウごとの一時トークンを照合します。
- 拡張自体は通信しません。AI に渡した原稿や結果は、各 AI サービスの規約に従って扱われます。

Entries are shown as a diff and written only after you approve. They contain paths of this computer. Connected AI tools reach saved files in the open folder and the chart in the editor, including unsaved text. Turn off `timing-prove.ai.editor` to stop the latter. The editor tools work when the AI works in a folder that VS Code has open, or in a folder inside it. Otherwise the AI is told which folder is missing and which folders are open, so it can change its folder or ask you to open the folder in VS Code. Loosened limits, removed checks and dropped conditions are also reported when a tool changes the file directly.

## `.tpp` と C++ / `.tpp` and C++

VS Code は `.tpp` を C++ のテンプレートとして開きます。この拡張は、先頭の文が `chart "…"`、`@mode`、`@title`、`@step` のどれかである文書だけを Timing-prove に切り替えます。C++ のファイルは変えません。言語を手動で選び直した場合は、その選択に従います。
新しく始めるときは、コマンド `Timing-prove: 新しい図を作る` を使ってください。

Only documents that start with a chart statement are switched. C++ files are left alone, and a language you pick yourself is kept.

## 設定 / Settings

- `timing-prove.delay`: 入力停止から検査までの時間（既定 300 ms）
- `timing-prove.timeout`: 1回の検査の制限時間（既定 30000 ms）
- `timing-prove.ai.editor`: AI に、エディタの原稿の読取り、検査、書込みを許可（既定 オン）
- `timing-prove.ai.write`: AI の原稿を検査後に直接書き込む（既定 オン）。オフでは、すべて提案として表示
- `timing-prove.ai.mcp`: GitHub Copilot に MCP サーバーも登録し、部品や回路のツールを追加（既定 オフ）
- `timing-prove.includeRoot`: `include` で参照できる範囲。`chart`（既定、CLIと同じ）または `workspace`

`include` の部品ファイルは、信頼したワークスペースに保存した原稿からだけ読みます。拡張は原稿や検査結果を外部へ送信しません。
Included parts are read only from saved charts in trusted workspaces. The extension itself sends nothing.

## 不具合の報告 / Report a problem

[Issues](https://github.com/hakura040/Timing-prove/issues) へお寄せください。公開の場なので、社外秘の回路や原稿は貼らないでください。
Issues are public. Do not post confidential designs.
