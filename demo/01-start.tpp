chart "Artix-7 | FPGA startup" {
  // TPS65400 -> XC7A35T • design example
  // Assumed timings, not device limits
  scale { region boot : 0ms..16ms width 900px }
  rail VCCINT {
    threshold OK = 0.9V
    0ms : 0V
    1ms : ramp(0V -> 1V, duration=1ms)
  }
  rail VCCBRAM {
    0ms : 0V
    1ms : ramp(0V -> 1V, duration=1ms)
  }
  rail VCCAUX {
    threshold OK = 1.62V
    0ms : 0V
    3ms : ramp(0V -> 1.8V, duration=1ms)
  }
  rail VCCO {
    threshold OK = 3.07V
    0ms : 0V
    5ms : ramp(0V -> 3.3V, duration=1.1ms)
  }
  // TPS3808G33 on the 3.3 V rail
  signal ~RESET {
    0ms : L
    after VCCO.cross(OK, rising) + [3ms..5ms] : H
  }
  signal DONE {
    0ms : L
    [9ms..10ms] : H
  }
  signal START {
    0ms : L
    10ms : H
  }
  check "Rail order" : (VCCAUX.cross(OK, rising) - VCCINT.cross(OK, rising)) >= 1ms
  check "Voltage" : always (VCCO - VCCAUX <= 2.625V)
  check "Config" : (START.rising - DONE.rising) >= 1ms
  check "Reset" : (START.rising - ~RESET.rising) >= 1ms
}
