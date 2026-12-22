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
