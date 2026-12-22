chart "PMIC and active-low reset supervisor" {
  // Illustrative timing only. Replace values with the device specifications.
  param t_ramp = [2ms..3ms..4ms]
  param t_pg = [100us..200us..300us]
  param t_reset = [10ms..12ms..15ms]
  scale {
    region start : 0ms..24ms width 900px
  }
  rail VDD (0V..3.6V) {
    threshold V_OK = 3V
    0ms : 0V
    1ms : ramp(0V -> 3.3V, duration=t_ramp)
  }
  signal PGOOD {
    0ms : L
    after VDD.cross(V_OK, rising) + t_pg : H
  }
  signal ~RESET {
    0ms : L
    after PGOOD.rising + t_reset : H
  }
  check "Reset hold after power good" : (~RESET.rising - PGOOD.rising) >= 10ms
  check "Startup deadline" : (~RESET.rising - VDD.cross(V_OK, rising)) <= 16ms
}
