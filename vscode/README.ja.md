# Timing-prove — 自分で検査するタイミング図

タイミング図や電源投入順序をテキストで書くと、図の上のすべての規格を Timing-prove が証明します。セットアップ・ホールド、電源が安定してからのリセット解除、電源の投入順序、パルス幅などです。すべての条件、部品のばらつき、シナリオを含めて、オフラインで検査します。規格を満たさないときは、規格を破る波形を示し、直し方を提案します。タイミングを言葉で説明すれば、AI に図を書かせることもできます。書いた図は、エディタに入る前に Timing-prove が検査します。

![違反したリセットの規格、波形の上の反例、修正案、合格した結果](https://hakura040.github.io/Timing-prove/vscode/demo.gif)

## できること

**AI が図を書く。** タイミングを普通の言葉で説明すると、GitHub Copilot、Claude Code、Codex が原稿を書きます。Timing-prove は、それをすべての条件で検査してからエディタに入れます。間違った行は AI に返し、規格を緩める変更は利用者が認めるまで書き込みません。

![AI に「3.3 V が安定してから 10 ms 後にリセットを解除する図」を頼んだ結果。書かれた原稿、波形、合格した 2 つの検査](https://hakura040.github.io/Timing-prove/vscode/ai.png)

頼み方の例：

- 「3.3V が安定してから 10ms 後にリセットを解除する図を作って、検査して」
- 「CLK に対する DATA のセットアップ 5ns とホールド 2ns の検査を加えて」
- 「Reset hold が違反する理由は？ 合格する最小の変更を探して」
- 「この WaveDrom のファイルを取り込んで、データシートの規格で検査して」

GitHub Copilot は設定不要です。エージェントモードで頼むか、`#timingCheck` などのツールを名指しします。Claude Code と Codex は、`Timing-prove` → `AI接続` から 1 回の操作で接続します。

**違反の理由が見える。** 違反した検査は、原稿の行とステータスバーに余裕の値を示します。`反例を波形で見る` で規格を破るタイミングを描き、下のパネルに原因の値を並べます。

![エディタ、横に開いた波形、反例付きの検査の表](https://hakura040.github.io/Timing-prove/vscode/violation.png)

**検査済みの修正案が出る。** `修正案を探す` で、パラメータの値や範囲の端を変える案を作ります。案はすべての条件で検査し直し、検査ごとの前後を示します。適用はワンクリック、戻すのは 1 回の Undo です。

![検査ごとの前後を示した修正案](https://hakura040.github.io/Timing-prove/vscode/repair.png)

**波形の上で編集できる。** エッジや注釈のドラッグ、波形・矢印・寸法・検査の追加、Grid のセル塗りに対応します。原稿は自動で書き換わり、変わった余裕をすぐに示します。

**データの取込と書き出し。** WaveDrom、VCD、CSV、TimingDesigner、IBIS のファイルを取り込めます。SVG と PNG、SPICE PWL、Vivado と Quartus 用の SDC、SystemVerilog の入力波形、AC 規格表、審査用 HTML を書き出せます。


## 始め方

1. 拡張機能の画面で **Timing-prove** をインストールします（VS Code 1.101 以降）。
2. コマンドパレットで **Timing-prove: 新しい図を作る** を実行し、白紙か作例を選びます。
3. エディタ右上のボタンか `Ctrl+K V`（Mac は `⌘K V`）で波形を開きます。
4. 値を変えてみます。入力中に検査が走り、保存するとすべての条件で検査します。

小さな例です。余裕 2 ms で合格します。`12ms` を `9ms` にすると違反になります。

```
chart "Reset after power good" {
  signal PGOOD {
    0ms : L
    1ms : H
  }
  signal ~RESET {
    0ms : L
    after PGOOD.rising + 12ms : H
  }
  check "Reset hold" : (~RESET.rising - PGOOD.rising) >= 10ms
}
```

## 判定の読み方

| 表示 | 意味 |
| --- | --- |
| 合格 | 表示した条件で証明された。`標準条件のみ` は全条件の合格ではない |
| 合格・余裕なし | 合格だが余裕がちょうど 0。部品のばらつきを見込めない |
| 違反 | 規格を満たさない条件がある |
| 未確定、時間切れ | 証明も反証もできていない。合格ではない |

## さらに詳しく

- [詳しい使い方](https://github.com/hakura040/Timing-prove/blob/main/vscode/GUIDE.md)：波形の直接編集、書き出しと取込、探索と比較、複数の図、AI 接続、設定
- [タイミング図の学習ページ](https://hakura040.github.io/Timing-prove/learn/ja/)と[データシートのタイミングのギャラリー](https://hakura040.github.io/Timing-prove/learn/ja/gallery.html)
- [ブラウザで試す](https://hakura040.github.io/Timing-prove/)（インストール不要）

## プライバシー

拡張自体は通信しません。原稿と結果は、利用者が AI に渡さない限りこの PC から出ません。`include` の部品ファイルは、信頼したワークスペースでだけ読みます。

## 不具合の報告

[Issues](https://github.com/hakura040/Timing-prove/issues) へお寄せください。公開の場なので、社外秘の回路や原稿は貼らないでください。
