@mode formal
chart "Startup timing" {
  scale { region boot : 0ns..100ns width 650px }
  rail VDD (0V..4V) {
    threshold GOOD = 2V
    0ns : 0V
    at 10ns : ramp(0V -> 3V, duration=30ns)
  }
  signal EN {
    0ns : L
    45ns : H
  }
  signal RESET_N {
    0ns : L
    60ns : H
  }
  signal SYNC {
    0ns : L
    75ns : H
  }
  check "Supply ready" : EN.rising(1) - VDD.cross(GOOD, rising) >= 10ns
  check "Reset delay" : RESET_N.rising(1) - EN.rising(1) >= 10ns
}
