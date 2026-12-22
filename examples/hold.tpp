chart "Data hold after capture" {
  scale { region bit : 0ns..40ns width 760px }
  signal CLK {
    0ns : L
    20ns : H
    35ns : L
  }
  signal DATA {
    0ns : H
    [21ns..25ns] : L
  }
  check "Hold" : (DATA.falling - CLK.rising) >= 2ns
}
