# Timing-prove

[日本語ガイド](docs/guide.ja.md) · [English guide](docs/guide.en.md) · [MIT](LICENSE)

Timing-prove はデジタル信号や電源の波形を描き、指定した制約の成否と余裕を確認するツールです。原稿は UTF-8 の **.tpp** ファイルです。

**すぐに試す**　このリポジトリを ZIP で取得して展開し、`index.html` をブラウザで開きます。Setup の DATA を 15ns から 21ns に変更して検証すると、1ns の不足を確認できます。オフライン用には [単体 HTML](download/Timing-prove.html) だけをダウンロードしてください。

Timing-prove draws digital and power waveforms, checks constraints and reports timing margins. Designs are UTF-8 **.tpp** files.

**Try it** — Download and extract the repository ZIP, then open `index.html` and select English. Change DATA from 15ns to 21ns in Setup and verify the 1ns violation. For the offline editor, download the [standalone HTML](download/Timing-prove.html). Use the raw download button when viewing a file on GitHub.

## 目的別の入口 / Where to start

| やりたいこと / Task | 開くファイル / Open after extracting the ZIP |
|---|---|
| 波形を編集して違反を再現 / Reproduce a timing violation | [Playground](index.html#play) · 5 examples |
| KiCad 系統図、起動順序、同時逆算、受信波形 / KiCad paths, startup, design search and receiver waveforms | [Full editor](download/Timing-prove.html) → 出力 / Export → 回路レビュー / Circuit review |
| 回路の判定を読む / Understand circuit results | [日本語 §6](docs/guide.ja.md#circuits) · [English §6](docs/guide.en.md#circuits) |
| 検査を自動化 / Automate checks | [CLI](#cli) · Node.js 18+ |

この配布版はオフラインで使えます。回路の作例はエディタに内蔵しています。自分の基板を調べる場合は設計ファイルや部品の仕様を用意してください。メーカー提供の IBIS 原本は含みません。

The distribution works offline. Circuit demos are built into the editor. For your own board, supply design files and component specifications. Vendor IBIS files are not included.

## Playground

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
