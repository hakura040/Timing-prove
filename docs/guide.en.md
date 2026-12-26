# Using Timing-prove

[日本語](guide.ja.md) · [Home](../README.md)

## 1. Run your first check

Save the [waveform editor](../download/Timing-prove.html) and open it in a browser to work offline, or open `index.html` from the extracted ZIP. Choose **English** at the top. The [FPGA demo](../demo/fpga.mp4) shows how to drag an edge in the full editor.

Move the DATA edge in the interactive setup diagram. The time remaining before the clock edge and the margin update together. The playground has its own editable source, independent of the slider.

1. Select **Setup**. In the [example](../examples/setup.tpp), CLK rises at 25 ns and DATA at 15 ns.
2. In DATA only, change the rising edge to `21ns : H`. Editing clears the previous result. Choose **Verify** or press Ctrl / ⌘ + Enter.
3. The requirement is at least 5 ns. The margin is 25 − 21 − 5 = −1 ns, so the check fails. At 20 ns the margin is zero. The inclusive comparison allows equality, so it passes.
4. Select **Save .tpp** before switching examples, resetting or reloading. Save the SVG after verification.

## 2. Read the source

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

`scale` sets the displayed interval. `L` and `H` are logic levels. Refer to edges using `rising` or `falling`. Include units such as ns, us or ms. A delay can be a range such as `[12ns..15ns]`. Add explicit `check` statements to verify a diagram.

|Example|Change|Expected result|
|---|---|---|
|I²C|Raise tSU_DAT from 100ns to 101ns|Margin goes from 0 ns to −1 ns|
|SAR ADC|Raise Conversion guard from 20ns to 322ns|Margin goes from +301 ns to −1 ns|
|PMIC / Reset|Raise only the reset hold check from 10ms to 11ms|The shortest hold is 10 ms, a 1 ms violation|

## 3. Interpret the result

- **PROVED** applies to the checked model, assumptions and events. It does not establish coverage of other corners or physical hardware.
- **FAIL** indicates a violation. Select the check row in the full editor to inspect the edges and counterexample.
- **UNKNOWN** is inconclusive. Inspect the ranges, edge order and unsupported conditions. Passing sampled points does not prove the entire interval.
- For errors, check the reported line, brackets, units and signal names. The playground checks base conditions. Use the full editor for larger designs and multiple conditions.

## 4. Work offline and share safely

Download [Timing-prove.html](../download/Timing-prove.html), open it in a browser, then choose **Open** to load a UTF-8 .tpp file. Use **Find tools** to locate power sequencing, logic gates and AC characteristics. A .tpp design contains Timing-prove text. Do not execute it with another language interpreter.

For command-line use, keep the [launcher](../download/timing-prove.cjs) beside the HTML. Use Node.js 18 or newer from the extracted repository root.

```sh
node download/timing-prove.cjs check examples/setup.tpp --summary
node download/timing-prove.cjs check examples/adc.tpp --evidence
node download/timing-prove.cjs export examples/pmic-reset.tpp --format ac-spec --table md
```

The playground runs locally in the browser. The full editor supports draft recovery. Be mindful of saved data on shared computers. SVG files, evidence JSON, review reports and AI prompts may include design source and comments. Remove sensitive information and email addresses before sharing.

## 5. Verify multiple triggers and tolerance

[Power enable](../examples/power-enable.tpp) uses two inputs and a 0.5 ms delay multiplied by a dimensionless tolerance of `[0.9..1.1]`. The delay spans 0.45–0.55 ms. The supply ramps to 3 V in 2.7 ms and reaches 2.7 V at 2.43 ms.

- `all(A.rising, B.rising)` waits for the later input. EN cannot rise before 2.45 ms, so the guard holds.
- Change it to `any(A.rising, B.rising)` to use the earlier input. EN can rise at 1.45 ms, violating the guard.
- If the composite guard needs more than 64 branches, the result is UNKNOWN.

Export an AC table with automatic units and one worst row per check. A violation takes priority. If there is no violation but a condition is inconclusive, the summary shows the inconclusive row. Omit `--worst-only` to inspect all rows.

```sh
node download/timing-prove.cjs export examples/pmic-reset.tpp --format ac-spec --unit auto --worst-only
node download/timing-prove.cjs export examples/adc.tpp --format pwl --region sample
```

When dragging a waveform, the editor snaps times according to the display scale. Hold Alt to bypass snapping.

The tolerance row shows Min 0.9, Typ 1 and Max 1.1, with no time unit. The derived delay spans 0.45 to 0.55 ms.

```sh
node download/timing-prove.cjs export examples/power-enable.tpp --format ac-spec --unit auto
```

<a id="circuits"></a>

## 6. Try circuit review

Open the [standalone HTML](../download/Timing-prove.html) in your browser and choose **Export → Circuit review**. Save any current inputs before loading a demo. These demos run without board files.

| Demo | What to look for |
|---|---|
| Demo · 系統図の作例 | Follow power, ground, reset and high-speed connections. Supply direction and return paths are inferred. For your own KiCad files, select them, run the KiCad diagram and verify net and pin assignments. |
| Startup and recovery | ResetN can be released before Lock is valid. The startup requirement **FAIL** has a worst margin of −2.5 ms. |
| Joint design | 25 of 144 combinations of delays, resistance, capacitance, trace lengths and other parameters meet the requirements. **BOUNDED** applies to listed candidates. Check intermediate values separately. |
| IBIS + SPICE | Inspect receiver threshold crossings, setup and hold. **SAMPLED** covers the points tested on a simplified waveform. |

In Startup and recovery, **PROVED** covers only the DPP invariants. **MATCH** means that V53 and SMT agree on the replay. The startup violation still stands. Hardware remains **UNKNOWN**. Check actual pin assignments, guaranteed component limits and measurement conditions before applying results to a board.

Use these commands to inspect the input format and parts list. The development JSON examples mentioned in CLI help are outside this distribution. Running external simulations requires a separate ngspice installation.

```sh
node download/timing-prove.cjs circuit --help
node download/timing-prove.cjs circuit --parts
```

## 7. Make a review package

1. In Setup move only the rising DATA edge to 21 ns. Verify the −1 ns failure.
2. Choose Review to save the Markdown report. Change the edge to 20 ns for zero margin or 19 ns for +1 ns. Verify again and save the two reports with their sources.
3. Run the following command to include the waveform in an HTML review. Check the design information in all exports before sharing.

```sh
node download/timing-prove.cjs review examples/setup.tpp -o review.html
```

PROVED applies to the model and conditions stated. SAMPLED covers tested points. UNKNOWN means the evidence is insufficient. Agreement with simulation or measurements does not certify hardware.

## 8. Edit waveforms

Open the [waveform editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html) in Formal mode. To transfer a Playground example, save the .tpp file and open it in the editor.

1. Select the Chart tab if present, then **Add waveform**. Choose Signal, Bus, Clock, Power ramp or Pulse.
2. For a power ramp, set both voltages, start time and duration. An optional threshold between the two voltages creates an OK crossing. Set period and duty cycle for clocks, or initial level and width for pulses.
3. Select Arrow or Measure and pick two points. Blue handles follow events when you edit the waveform. Other points keep their times. Check Free height or hold Shift to set the vertical position within a row. Dimensions are annotations. Add a check to verify a requirement.
4. Hold Ctrl or ⌘ and scroll over the chart to zoom. On touchscreens, drag a handle horizontally, review the proposed change and apply it. Start scrolling away from handles. Tap ↶ to undo.

## 9. Adjust Grid phase

[Try four clocks](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20grid%0A%40title%20%22Clock%20phase%20%20%2F%20%2050%20MHz%22%0A%40step%2010ns%0AREF%20_~_~_~_~_~_~%0ACLK45%20_~_~_~_~_~_~%0ACLK90%20_~_~_~_~_~_~%0ACLK180%20_~_~_~_~_~_~%0ADATA%20X%22IDLE%22%3D%3DX%22ADDR%22%3D%3DX%22WRITE%22%3D%3DX%22ACK%22%3D%3D%0A%40phase%20REF%200%0A%40phase%20CLK45%2045%0A%40phase%20CLK90%2090%0A%40phase%20CLK180%20180%0A%40arrow%20REF.rising%283%29%20CLK90.rising%283%29%20%2290%C2%B0%22%0A%40dimension%20REF.rising%281%29%20CLK90.rising%281%29%20%22%CE%94t%22%0A). In the full editor, choose Edit Grid → Operation → Row phase. Preview the row, degrees and cells per cycle before applying. In DSL, `@phase CLK90 90` delays the row by 5 ns at 10 ns per cell and the default two cells per cycle. `@phase CLK90 -22.5 4` advances it by 2.5 ns on a four-cell cycle. Drag cells to edit and choose named edges for arrows that follow edits. Grid draws diagrams only. Convert to Formal and add checks to verify timing.

## 10. Show measurement endpoints

Replace the last line of the four-clock example with the following line. Solid guides run from the first rising edges of REF and CLK90 to the 5 ns dimension above the chart.

```
@dimension REF.rising(1) CLK90.rising(1) guide=top,solid "Δt"
```

Use `guide=bottom,dashed` for dashed guides below the chart. In the full editor, select the dimension under Grid annotations or Formal waveform editing to adjust placement and guides. Moving a label or bending an arrow preserves timing. Solid extensions at the edges of phase-shifted Grid rows are for drawing only.

In Formal, ↑ typ shows actual rising edge indices of the reference clock. Crowded ticks are skipped. Bus values get automatic colors and a legend when they do not fit.

## 11. Show check intervals between waveforms

[Open the example](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20formal%0Achart%20%22Startup%20timing%22%20%7B%0A%20%20scale%20%7B%20region%20boot%20%3A%200ns..100ns%20width%20650px%20%7D%0A%20%20rail%20VDD%20%280V..4V%29%20%7B%0A%20%20%20%20threshold%20GOOD%20%3D%202V%0A%20%20%20%200ns%20%3A%200V%0A%20%20%20%20at%2010ns%20%3A%20ramp%280V%20-%3E%203V%2C%20duration%3D30ns%29%0A%20%20%7D%0A%20%20signal%20EN%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2045ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20RESET_N%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2060ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20SYNC%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2075ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Supply%20ready%22%20%3A%20EN.rising%281%29%20-%20VDD.cross%28GOOD%2C%20rising%29%20%3E%3D%2010ns%0A%20%20check%20%22Reset%20delay%22%20%3A%20RESET_N.rising%281%29%20-%20EN.rising%281%29%20%3E%3D%2010ns%0A%7D%0A) with **Checks on chart → All pairs**. The guides connect the 2 V crossing on VDD to the rising edge of EN. The required interval is Δt ≥ 10 ns. The actual interval is 45 − 30 = 15 ns.

[min / max delay](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20formal%0Achart%20%22Power%20good%20and%20reset%20propagation%22%20%7B%0A%20%20param%20t_pd%20%3D%20%5B1.5ns..4.5ns%5D%0A%20%20scale%20%7B%20region%20power%20%3A%200ns..50ns%20width%20800px%20%7D%0A%20%20signal%20PG1%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20PG2%20%7B%0A%20%20%20%200ns%20%3A%20H%0A%20%20%7D%0A%20%20signal%20PG_ALL%20%28delay%3Dt_pd%29%20%3D%20PG1%20AND%20PG2%0A%20%20check%20%22min%22%20%3A%20%28PG_ALL.rising%20-%20PG1.rising%29%20%3E%3D%201.5ns%0A%20%20check%20%22max%22%20%3A%20%28PG_ALL.rising%20-%20PG1.rising%29%20%3C%3D%204.5ns%0A%7D%0A) shows the 1.5 ns and 4.5 ns intervals from the rising edge of PG1 to opposite edges of the PG_ALL timing window. Select **typ only** for one arrow at 3 ns with min 1.5 ns and max 4.5 ns below it. All checks still run.

All intervals are visible by default. Use **Select checks** to hide individual intervals without disabling verification. The diagram shows the model interval (actual), or nominal time (typ) and a distinct worst value when available. Minimum checks use the earliest capture edge of the hatched region and maximum checks the latest, when the interval matches verification.

Change `duration=30ns` to `duration=45ns` and verify. VDD now reaches 2 V at 40 ns, only 5 ns before EN rises. Supply ready fails by 5 ns. Choose **Failed pairs** to isolate it. Saved SVGs include this display.

Supported checks with visible endpoints include event differences, ordering, setup, hold and pulse width. For multiple evaluations the diagram shows the selected representative pair. Positions use nominal times. See **Export → Timing detail** in the full editor for worst-case details.

## 12. Edit waveforms in the full editor

In Grid, select cells to invert or repeat them, or drag the left edge or a whole pulse. In Formal, double-click a fixed-time signal to insert a transition, or enable **Move pulse** to preserve width. Box select several edges to move or align them together. **Snap to edges** targets another signal. Hold Alt to bypass snapping. Hover over a rail or tap it to show a green point at the end of each linear ramp. Drag it sideways for time, or up and down for voltage.

The WebMCP tool `draft_datasheet` creates an unapproved chart from cited part rules and pin connections in JSON. Search **Find tools** for **datasheet**. A user-selected assistant reads the PDF. Check citations and operating conditions and replace example waveforms and thresholds before using the results.

## 13. Check a WaveDrom waveform

[Open the converted example in the waveform editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=%40mode%20formal%0Achart%20%22Timing%20Chart%22%20%7B%0A%20%20scale%20%7B%20region%20frame%20%3A%200ns..35ns%20width%20160px%20%7D%0A%20%20%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%20%20%2F%2F%20WaveDrom%20windows%20%5Bstart%2Cend%29%20in%20ns%20%5B%7B%22id%22%3A%22CLK%22%2C%22startNs%22%3A5%2C%22endNs%22%3A35%7D%2C%7B%22id%22%3A%22D%22%2C%22startNs%22%3A0%2C%22endNs%22%3A30%7D%5D%0A%20%20%2F%2F%20Initial%20signal%20levels%20may%20extend%20left%20for%20display.%20X%2FZ%20releases%20are%20not%20recommended%20as%20timing%20references.%0A%20%20signal%20CLK%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%205ns%20%3A%20H%0A%20%20%20%2010ns%20%3A%20L%0A%20%20%20%2015ns%20%3A%20H%0A%20%20%20%2020ns%20%3A%20L%0A%20%20%20%2025ns%20%3A%20H%0A%20%20%20%2030ns%20%3A%20L%0A%20%20%7D%0A%20%20signal%20D%20%7B%0A%20%20%20%200ns%20%3A%20L%0A%20%20%20%2010ns%20%3A%20H%0A%20%20%7D%0A%20%20check%20%22Setup%22%20%3A%20CLK.rising%282%29%20-%20D.rising%281%29%20%3E%3D%205ns%0A%7D%0A%2F%2F%20WaveDrom%20cycle%20%3D%2010ns%20%C2%B7%20t%3D0%20%E2%86%92%205ns%20%C2%B7%20digital%20only.%20Check%20only%20within%20the%20listed%20windows.%0A%2F%2F%20D%20%C2%B7%20Final%20value%20held%20to%2035ns%0A%2F%2F%20Original%20Grid%0A%2F%2F%20%40mode%20grid%0A%2F%2F%20%2F%2F%20WaveDrom%20%C2%B7%20drawing%20only%20%2F%20%E4%BD%9C%E5%9B%B3%E5%B0%82%E7%94%A8%20%C2%B7%201%20cycle%20%E2%89%88%201ns%20%28illustrative%29%0A%2F%2F%20%40step%200.5ns%0A%2F%2F%20%40waveview%20%7B%22cycle%22%3A2%7D%0A%2F%2F%20CLK%20~_~_~_%0A%2F%2F%20%40decorate%20CLK%20%7B%22clockStart%22%3A%22H%22%2C%22sharp%22%3A%5B0%2C1%2C2%2C3%2C4%2C5%5D%2C%22marks%22%3A%5B%5B0%2C%22up%22%5D%2C%5B2%2C%22up%22%5D%2C%5B4%2C%22up%22%5D%5D%7D%0A%2F%2F%20D%20__~~~~%0A%2F%2F%20%40phase%20D%20-180%202%0A%2F%2F%0A). D rises at 10 ns and the second rising edge of CLK is at 15 ns. Change the limit on the check line from 5ns to 6ns. The check runs again and the result changes from PROVED to FAIL.

To reproduce the import, save the [JSON5 source](../examples/wavedrom-setup.json5) and drop it into the [waveform editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html). Review the Grid drawing and select Convert to Formal. Enter the base cycle, 10ns in this example. Select D.rising(1) as Start and CLK.rising(2) as End. Enter 5ns as Limit and apply.

The example shifts the origin by 5 ns to preserve the first clock edge. Check the valid windows in the comments, unused labels and excluded rows. Freehand paths and annotations do not establish timing constraints. Confirm the actual cycle and omitted durations. A draft without checks reports NO_CHECKS.

`node download/timing-prove.cjs import-wavedrom examples/wavedrom-setup.json5 --cycle 10ns > draft.tpp`

## Check power-up and shutdown separately

[Try the power cycle](https://hakura040.github.io/Timing-prove/download/Timing-prove.html?lang=en#tpp=chart%20%22Power%20cycle%22%20%7B%0A%20%20rail%20CORE%20%280V..1.3V%29%20%7B%0A%20%20%20%200ms%20%3A%200V%0A%20%20%20%20at%201ms%20%3A%20ramp%280V%20-%3E%201.1V%2C%20duration%3D1ms%29%0A%20%20%20%20at%2010ms%20%3A%20exp%281.1V%20-%3E%200V%2C%20tau%3D1ms%29%0A%20%20%7D%0A%20%20check%20%22Core%20ON%22%20%3A%20monotonic%28CORE%2C%20rising%2C%20transition%3D1%29%0A%20%20check%20%22Core%20OFF%22%20%3A%20monotonic%28CORE%2C%20falling%2C%20transition%3D2%29%0A%7D%0A). Count voltage assignments in source order starting at one, skipping the initial constant.

```tpp
check "Core ON" : monotonic(CORE, rising, transition=1)
check "Core OFF" : monotonic(CORE, falling, transition=2)
```

Use `transition=1..2` for a two-stage rise including the join. Omitting the selector checks the whole rail. Measure any ringing that the model does not include.

## Waveform editor

- Choose New group under Add waveform to create the group and its first waveform together.
- Drag an edge and adjust the target time and step size. The chart shows your draft. Apply changes before saving or exporting.
- Right-click an arrow and drag the blue handle, curve or label in the main chart. Fine-tune the offsets in the editor.
- Select From or To in a check detail to highlight both tracks at typical times. Worst-case times can differ.
- AI sync follows changes to a selected local .tpp or an .svg with embedded source. Save local edits before reloading. If the file does not respond within eight seconds, reload or disconnect and use Open.
- After importing a TimingDesigner file, review the missing inputs and supply actual limits before verification.
- Renaming a signal or bus in its properties also renames it in checks, including level tests inside `non_overlap(A == H, …)`, `mutex`, `cycles(…, during …)` and `while … assert`.
- Oscilloscope CSV files with a Tektronix, Rigol or Keysight preamble keep their header and time unit. VCD real variables import as stepped voltage waveforms.

## Move arrows, dimensions and notes on the chart

Drag arrows, dimensions, notes, highlights, free text and check intervals directly on the chart. Times, check conditions and results stay unchanged.

1. Drag the middle of a curve, a label or a note. For dimensions and check intervals, the line moves up and down and the text moves in both directions. Releasing rewrites one line of the source. Undo reverts one move at a time.
2. With an item selected, the arrow keys move it by 1 px, or 10 px with Shift. Repeated presses count as one change.
3. On a phone, tap an item to select it, then drag. Before you select it, dragging scrolls the chart.
4. Press Esc during a drag or release outside the chart to leave the source unchanged. Reset to auto under the chart restores the automatic position.
5. At a limit or the chart edge, the handle and frame change colour and a message shows the limit.

Positions are saved as `shift=` and `offset=` and as one `place check "name" shift=… offset=…` line per check. Version 40.48 and earlier cannot read them.

## Export a time range

1. Open your file in the [full editor](https://hakura040.github.io/Timing-prove/download/Timing-prove.html). The range bar is always shown above the chart, over the full span when the file has no `view` line. Pick an interval from **Time range**, or choose **Set times…** to enter your own.
2. Enter start and end times with units. Try 0ms to 4ms for startup in the [power cycle example](../examples/power-cycle.tpp). You can also drag the sliders or use ◀ ▶. Each move writes the range to your file as a `view` line and redraws the chart. **Show full span** removes the line. Undo reverts either. Checks always cover the full span, and violations outside the range are counted.
3. Choose SVG or PNG under Export to save the range on screen. Under ★ you can save up to 16 named ranges in your browser. Reusing a name replaces its range.

Both Formal and Grid support this feature. Scenario files do not. The image uses continuous time across collapsed intervals and includes arrows and dimensions with both endpoints in view. Your verification settings stay unchanged. Partial images omit the full-chart verdict. The SVG embeds the whole source, including the `view` line, and reopens at the same range in the waveform editor.

TimingDesigner imports respect the specified end time. When it is absent, the editor infers the end from available timing data. The warning area lists events outside the visible range.

## Checking the last clock edge

If a chart ended during a clock high pulse and a check used the last falling edge or a signal derived from it, reopen the original source in version 40.32 or later and rerun the check. Regenerate affected waveform files.

For a 50ns clock starting at 0ns with a 50% duty cycle, the third falling edge is at 125ns. If the scale ends at 110ns, a direct reference to CLK.falling(3) returns ERROR. Extend the scale to at least 125ns. The difference from a rising edge at 105ns is 20ns, so a 10ns upper limit fails. Exporting a time range only changes the image and cannot extend the analysis.

Grid free text needs two finite pixel coordinates and a label, for example %20 54 Label. When an annotation blocks a row edit, check the references on the annotation line shown in the diagnostic.

Jitter can change which edge first passes an enable gate. Jitter or duty variation can also bring an extra edge inside the displayed interval. Recheck affected models from 40.32 or earlier, including wildcard and derived signal checks. A concrete violation gives FAIL. Incomplete coverage gives UNKNOWN. A violating example need not be the worst case.

## Use it in VS Code

VS Code 1.101 or newer is required. Once installed, the extension works offline.

**From the Marketplace (recommended)**

1. Open the Extensions view from the left bar (or press `Ctrl+Shift+X`, `Cmd+Shift+X` on macOS).
2. Search for `Timing-prove`, choose the one published by `hakura040`, and select **Install**.

You can also use **Install** on the [Marketplace page](https://marketplace.visualstudio.com/items?itemName=hakura040.timing-prove), or type `ext install hakura040.timing-prove` in Quick Open (`Ctrl+P`). VS Code updates the extension when a new version is released.

**From a file**

If the Marketplace is not reachable, for example on a company network, download the `.vsix` from [Releases](https://github.com/hakura040/Timing-prove/releases) and choose `…` → **Install from VSIX…** in the Extensions view. Updates then do not arrive automatically.

- Opening a `.tpp` shows the waveform beside it and checks as you type. Violations and inconclusive checks appear on the source line. Counterexamples and results by condition are in the `Timing-prove` panel.
- Drag edges (several at once, with snapping to other edges), ramp ends, arrows and dimensions on the waveform. Add waveforms, arrows, dimensions and checks, or paint Grid cells.
- **Find repairs** on a violated check proposes only values checked in all conditions.
- Export SVG, PNG, SPICE PWL, SDC, SystemVerilog and more. Import VCD, CSV, WaveDrom, TimingDesigner and IBIS files and SVG images saved by Timing-prove.
- AI assistants such as GitHub Copilot can run checks. Charts written by an AI are checked in all conditions before they reach the editor.

Use the waveform editor (HTML version) for part libraries, the circuit review screen and project ZIP files.

## Right-click a chart

Right-click a waveform, arrow or annotation to edit it. Right-click the chart background to add a waveform or fit the view. Grid offers row and cell actions. In the Playground, right-click the preview to edit the DSL or save the result. Shift + right-click keeps the browser menu.
