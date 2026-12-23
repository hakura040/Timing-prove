@mode formal
chart "Timing Chart" {
  scale { region frame : 0ns..35ns width 160px }
  // WaveDrom cycle = 10ns · t=0 → 5ns · digital only. Check only within the listed windows.
  // WaveDrom windows [start,end) in ns [{"id":"CLK","startNs":5,"endNs":35},{"id":"D","startNs":0,"endNs":30}]
  // Initial signal levels may extend left for display. X/Z releases are not recommended as timing references.
  signal CLK {
    0ns : L
    5ns : H
    10ns : L
    15ns : H
    20ns : L
    25ns : H
    30ns : L
  }
  signal D {
    0ns : L
    10ns : H
  }
  check "Setup" : CLK.rising(2) - D.rising(1) >= 5ns
}
// WaveDrom cycle = 10ns · t=0 → 5ns · digital only. Check only within the listed windows.
// D · Final value held to 35ns
// Original Grid
// @mode grid
// // WaveDrom · drawing only / 作図専用 · 1 cycle ≈ 1ns (illustrative)
// @step 0.5ns
// @waveview {"cycle":2}
// CLK ~_~_~_
// @decorate CLK {"clockStart":"H","sharp":[0,1,2,3,4,5],"marks":[[0,"up"],[2,"up"],[4,"up"]]}
// D __~~~~
// @phase D -180 2
//
