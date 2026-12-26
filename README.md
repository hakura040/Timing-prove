# Timing-prove — FPGA timing diagrams and power sequencing

**[▶ Playground を今すぐ試す](https://hakura040.github.io/Timing-prove/#play)**　·　**[▶ Try Playground in English](https://hakura040.github.io/Timing-prove/english.html#play)**

**クロック検査の修正**　ジッタが有効化境界に重なる場合や、ジッタ・デューティ比で終端付近のエッジが増減する場合、40.32以前では証明書付きでも誤って合格することがありました。[最新版で再検査してください](docs/guide.ja.md#クロック終端の検査)。

**Clock verification fix**　Through 40.32, jitter near enable or a variable edge near the chart end could produce a false pass even with a certificate. [Recheck affected models](docs/guide.en.md#checking-the-last-clock-edge).

[電源の起動と遮断を検査](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=chart%20%22Power%20cycle%22%20%7B%0A%20%20rail%20CORE%20%280V..1.3V%29%20%7B%0A%20%20%20%200ms%20%3A%200V%0A%20%20%20%20at%201ms%20%3A%20ramp%280V%20-%3E%201.1V%2C%20duration%3D1ms%29%0A%20%20%20%20at%2010ms%20%3A%20exp%281.1V%20-%3E%200V%2C%20tau%3D1ms%29%0A%20%20%7D%0A%20%20check%20%22Core%20ON%22%20%3A%20monotonic%28CORE%2C%20rising%2C%20transition%3D1%29%0A%20%20check%20%22Core%20OFF%22%20%3A%20monotonic%28CORE%2C%20falling%2C%20transition%3D2%29%0A%7D%0A) · [Check power-up and shutdown](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=chart%20%22Power%20cycle%22%20%7B%0A%20%20rail%20CORE%20%280V..1.3V%29%20%7B%0A%20%20%20%200ms%20%3A%200V%0A%20%20%20%20at%201ms%20%3A%20ramp%280V%20-%3E%201.1V%2C%20duration%3D1ms%29%0A%20%20%20%20at%2010ms%20%3A%20exp%281.1V%20-%3E%200V%2C%20tau%3D1ms%29%0A%20%20%7D%0A%20%20check%20%22Core%20ON%22%20%3A%20monotonic%28CORE%2C%20rising%2C%20transition%3D1%29%0A%20%20check%20%22Core%20OFF%22%20%3A%20monotonic%28CORE%2C%20falling%2C%20transition%3D2%29%0A%7D%0A)

[WaveDrom 変換後の検査を試す](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20formal%0Achart%20%22Timing%20Chart%22%20%7B%0A%20%20scale%20%7B%20region%20frame%20%3A%200ns..35ns%20width%20160px%20%7D%0A%20%20%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%20%20%2F%2F%20WaveDrom%20windows%20%5Bstart%2Cend%29%20in%20ns%20%5B%7B%22id%22%3A%22CLK%22%2C%22startNs%22%3A5%2C%22endNs%22%3A35%7D%2C%7B%22id%22%3A%22D%22%2C%22startNs%22%3A0%2C%22endNs%22%3A30%7D%5D%0A%20%20%2F%2F%20Initial%20signal%20levels%20may%20extend%20left%20for%20display.%20X%2FZ%20releases%20are%20not%20recommended%20as%20timing%20references.%0A%20%20signal%20CLK%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2010ns%20%3A%20L%0A%20%20%20%2015ns%20%3A%20H%0A%20%20%20%2020ns%20%3A%20L%0A%20%20%20%2025ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20D%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2010ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Setup%22%20%3A%20CLK.rising%282%29%20-%20D.rising%281%29%20%3E%3D%205ns%0A%7D%0A%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%2F%2F%20D%20%C2%B7%20Final%20value%20held%20to%2035ns%0A%2F%2F%20Original%20Grid%0A%2F%2F%20%40mode%20grid%0A%2F%2F%20%2F%2F%20WaveDrom%20%C2%B7%20drawing%20only%20%2F%20%E4%BD%9C%E5%9B%B3%E5%B0%82%E7%94%A8%20%C2%B7%201%20cycle%20%E2%89%88%201ns%20%28illustrative%29%0A%2F%2F%20%40step%200.5ns%0A%2F%2F%20%40waveview%20%7B%22cycle%22%3A2%7D%0A%2F%2F%20CLK%20~_~_~_%0A%2F%2F%20%40decorate%20CLK%20%7B%22clockStart%22%3A%22H%22%2C%22sharp%22%3A%5B0%2C1%2C2%2C3%2C4%2C5%5D%2C%22marks%22%3A%5B%5B0%2C%22up%22%5D%2C%5B2%2C%22up%22%5D%2C%5B4%2C%22up%22%5D%5D%7D%0A%2F%2F%20D%20__~~~~%0A%2F%2F%20%40phase%20D%20-180%202%0A%2F%2F%0A) · [Try a converted WaveDrom check](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20formal%0Achart%20%22Timing%20Chart%22%20%7B%0A%20%20scale%20%7B%20region%20frame%20%3A%200ns..35ns%20width%20160px%20%7D%0A%20%20%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%20%20%2F%2F%20WaveDrom%20windows%20%5Bstart%2Cend%29%20in%20ns%20%5B%7B%22id%22%3A%22CLK%22%2C%22startNs%22%3A5%2C%22endNs%22%3A35%7D%2C%7B%22id%22%3A%22D%22%2C%22startNs%22%3A0%2C%22endNs%22%3A30%7D%5D%0A%20%20%2F%2F%20Initial%20signal%20levels%20may%20extend%20left%20for%20display.%20X%2FZ%20releases%20are%20not%20recommended%20as%20timing%20references.%0A%20%20signal%20CLK%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2010ns%20%3A%20L%0A%20%20%20%2015ns%20%3A%20H%0A%20%20%20%2020ns%20%3A%20L%0A%20%20%20%2025ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20D%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2010ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Setup%22%20%3A%20CLK.rising%282%29%20-%20D.rising%281%29%20%3E%3D%205ns%0A%7D%0A%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%2F%2F%20D%20%C2%B7%20Final%20value%20held%20to%2035ns%0A%2F%2F%20Original%20Grid%0A%2F%2F%20%40mode%20grid%0A%2F%2F%20%2F%2F%20WaveDrom%20%C2%B7%20drawing%20only%20%2F%20%E4%BD%9C%E5%9B%B3%E5%B0%82%E7%94%A8%20%C2%B7%201%20cycle%20%E2%89%88%201ns%20%28illustrative%29%0A%2F%2F%20%40step%200.5ns%0A%2F%2F%20%40waveview%20%7B%22cycle%22%3A2%7D%0A%2F%2F%20CLK%20~_~_~_%0A%2F%2F%20%40decorate%20CLK%20%7B%22clockStart%22%3A%22H%22%2C%22sharp%22%3A%5B0%2C1%2C2%2C3%2C4%2C5%5D%2C%22marks%22%3A%5B%5B0%2C%22up%22%5D%2C%5B2%2C%22up%22%5D%2C%5B4%2C%22up%22%5D%5D%7D%0A%2F%2F%20D%20__~~~~%0A%2F%2F%20%40phase%20D%20-180%202%0A%2F%2F%0A)

[波形の間に制約を表示](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20formal%0Achart%20%22Startup%20timing%22%20%7B%0A%20%20scale%20%7B%20region%20boot%20%3A%200ns..100ns%20width%20650px%20%7D%0A%20%20rail%20VDD%20%280V..4V%29%20%7B%0A%20%20%20%20threshold%20GOOD%20%3D%202V%0A%20%20%20%200ns%20%3A%200V%0A%20%20%20%20at%2010ns%20%3A%20ramp%280V%20-%3E%203V%2C%20duration%3D30ns%29%0A%20%20%7D%0A%20%20signal%20EN%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2045ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20RESET_N%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2060ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20SYNC%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2075ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Supply%20ready%22%20%3A%20EN.rising%281%29%20-%20VDD.cross%28GOOD%2C%20rising%29%20%3E%3D%2010ns%0A%20%20check%20%22Reset%20delay%22%20%3A%20RESET_N.rising%281%29%20-%20EN.rising%281%29%20%3E%3D%2010ns%0A%7D%0A) · [See check intervals](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20formal%0Achart%20%22Startup%20timing%22%20%7B%0A%20%20scale%20%7B%20region%20boot%20%3A%200ns..100ns%20width%20650px%20%7D%0A%20%20rail%20VDD%20%280V..4V%29%20%7B%0A%20%20%20%20threshold%20GOOD%20%3D%202V%0A%20%20%20%200ns%20%3A%200V%0A%20%20%20%20at%2010ns%20%3A%20ramp%280V%20-%3E%203V%2C%20duration%3D30ns%29%0A%20%20%7D%0A%20%20signal%20EN%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2045ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20RESET_N%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2060ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20SYNC%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2075ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Supply%20ready%22%20%3A%20EN.rising%281%29%20-%20VDD.cross%28GOOD%2C%20rising%29%20%3E%3D%2010ns%0A%20%20check%20%22Reset%20delay%22%20%3A%20RESET_N.rising%281%29%20-%20EN.rising%281%29%20%3E%3D%2010ns%0A%7D%0A)

[Grid の位相差を試す / Try clock phases](https://hakura040.github.io/Timing-prove/download/Timing-prove.html#tpp=%40mode%20grid%0A%40title%20%22Clock%20phase%20%20%2F%20%2050%20MHz%22%0A%40step%2010ns%0AREF%20_~_~_~_~_~_~%0ACLK45%20_~_~_~_~_~_~%0ACLK90%20_~_~_~_~_~_~%0ACLK180%20_~_~_~_~_~_~%0ADATA%20X%22IDLE%22%3D%3DX%22ADDR%22%3D%3DX%22WRITE%22%3D%3DX%22ACK%22%3D%3D%0A%40phase%20REF%200%0A%40phase%20CLK45%2045%0A%40phase%20CLK90%2090%0A%40phase%20CLK180%20180%0A%40arrow%20REF.rising%283%29%20CLK90.rising%283%29%20%2290%C2%B0%22%0A%40dimension%20REF.rising%281%29%20CLK90.rising%281%29%20%22%CE%94t%22%0A)

**[波形エディタを開く / Open the waveform editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html)** · [波形の追加とタッチ操作](docs/guide.ja.md#8-波形を直接編集する) · [Waveforms and touch controls](docs/guide.en.md#8-edit-waveforms)

[時間範囲を指定してPNG・SVGを出力](docs/guide.ja.md#指定した時間範囲だけを画像にする) · [Export a time range as PNG or SVG](docs/guide.en.md#export-a-time-range)

**[VS Code 拡張（マーケットプレイス） / VS Code extension (Marketplace)](https://marketplace.visualstudio.com/items?itemName=hakura040.timing-prove)** · [.vsix](https://github.com/hakura040/Timing-prove/releases) · [使い方](docs/guide.ja.md#vs-code-で使う) · [How to use](docs/guide.en.md#use-it-in-vs-code)

ブラウザでタイミングチャートや FPGA の電源シーケンス図を作成し、リセット解除やセットアップ・ホールド時間の余裕を検証できます。ダウンロードは不要です。

Draw timing diagrams in your browser and check FPGA power sequencing, reset timing, and setup and hold margins. No download required.

[デモ動画 / Watch demo · 57s](https://hakura040.github.io/Timing-prove/#demo) · [フルエディタ / Full editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html) · [オフライン版 / Offline](#offline)

**[技術解説 10本](https://hakura040.github.io/Timing-prove/learn/ja/)** · **[10 hands-on tutorials](https://hakura040.github.io/Timing-prove/learn/en/)**

**Documentation**　[日本語ガイド](docs/guide.ja.md) · [English guide](docs/guide.en.md) · [MIT](LICENSE)

## タイミング検証を試す / Check a timing diagram

**最初の検証**　Setup の DATA を `15ns` から `21ns` に変更し、「検証する」を押すと、余裕が −1 ns になり FAIL と表示されます。

**First check** — In Setup, change DATA from `15ns` to `21ns` and select **Verify**. The result changes to FAIL with a margin of −1 ns.

原稿は UTF-8 の **.tpp** ファイルです。遅延を範囲で指定すると、SMT ソルバーなどを使ってモデル上の最悪条件を検査できます。PROVED の対象は記述した条件に限られます。

Save your timing chart as a UTF-8 **.tpp** file. Specify delay ranges for SMT-assisted worst-case timing analysis. PROVED applies only to the modeled conditions.

## FPGA demo · 電源投入を検証

TI TPS65400、TPS3808G33、AMD Artix-7 XC7A35T を想定した設計例です。フルエディタで[修正前](demo/01-start.tpp)を開き、START を 10 ms から 14 ms にドラッグして[修正後](demo/02-fixed.tpp)と比べてください。時刻は教材用の仮定です。

Watch the four-rail startup demo with Japanese captions. Moving START from 10 ms to 14 ms resolves two violations in this example model. Timing values are illustrative.

## WebMCP で AI と波形を編集 / Edit waveforms with WebMCP

対応ブラウザで[フルエディタ](https://hakura040.github.io/Timing-prove/download/Timing-prove.html)を開き、WebMCP を有効にすると、対応する AI にタイミングチャートの変更を依頼できます。変更案はプレビューで確認してから適用します。

In a supported browser, enable WebMCP in the full editor. Ask a compatible AI assistant to change the timing diagram, then review the proposed replacement before applying it.

## 目的別の入口 / Where to start

| やりたいこと / Task | リンク / Open |
|---|---|
| 波形を編集して違反を再現 / Reproduce a timing violation | [日本語](https://hakura040.github.io/Timing-prove/#play) · [English](https://hakura040.github.io/Timing-prove/english.html#play) · 8 examples |
| KiCad 系統図、起動順序、同時逆算、受信波形 / KiCad paths, startup, design search and receiver waveforms | [Full editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html) → 出力 / Export → 回路レビュー / Circuit review |
| 回路の判定を読む / Understand circuit results | [日本語 §6](docs/guide.ja.md#circuits) · [English §6](docs/guide.en.md#circuits) |
| 検査を自動化 / Automate checks | [CLI](#cli) · Node.js 18+ |

この配布版はオフラインで使えます。回路の作例はエディタに内蔵しています。自分の基板を調べる場合は設計ファイルや部品の仕様を用意してください。メーカー提供の IBIS 原本は含みません。

The distribution works offline. Circuit demos are built into the editor. For your own board, supply design files and component specifications. Vendor IBIS files are not included.

## Playground

<a id="offline"></a>

**オフライン用ダウンロード / Offline downloads**　[Timing-prove.html](https://github.com/hakura040/Timing-prove/raw/refs/heads/main/download/Timing-prove.html)

The static website runs from the repository root. Use `index.html?lang=en#play` for the English playground. Keep the assets and examples alongside the page. No dependency installation, account or API key is required. The full editor also works separately.

| Example / 例 | What to check / 確認箇所 |
|---|---|
| [Setup](examples/setup.tpp) | Data before clock / クロック前のデータ確定 |
| [I²C](examples/i2c.tpp) | Zero margin / 余裕ゼロの境界 |
| [SAR ADC](examples/adc.tpp) | Conversion before readout / 変換終了から読出しまで |
| [PMIC](examples/pmic-reset.tpp) | Power good and reset / 電源確立とリセット |
| [Power enable](examples/power-enable.tpp) | Trigger order and ±10% tolerance / 複合トリガと公差 |

## CLI

単体 HTML と起動ファイルを同じフォルダに置き、展開先の最上位で実行します。最初のコマンドで検査結果を表示し、次のコマンドで ADC の波形を SVG に保存します。

Place [timing-prove.cjs](download/timing-prove.cjs) beside the standalone HTML. With Node.js 18 or newer, run these commands from the extracted repository root.

```sh
node download/timing-prove.cjs check examples/setup.tpp --summary
node download/timing-prove.cjs render examples/adc.tpp -o adc.svg
```

検証結果はモデルと指定条件の範囲に限られます。原稿、SVG、レビュー資料には設計情報が含まれます。共有前に内容を確認してください。

Results apply only to the model and conditions examined. Review the source embedded in SVG and review reports before sharing. The examples are illustrative. This distribution includes the Stateprove V53 and SMT engines under its [MIT license](THIRD-PARTY-NOTICES.txt).
