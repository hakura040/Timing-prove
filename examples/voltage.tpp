chart "Rail difference during startup" {
  scale { region boot : 0ms..6ms width 800px }
  rail VCCAUX {
    0ms : 0V
    1ms : ramp(0V -> 1.8V, duration=2ms)
  }
  rail VCCO {
    0ms : 0V
    2ms : ramp(0V -> 3.3V, duration=1ms)
  }
  check "Rail delta" : always (VCCO - VCCAUX <= 2.625V)
}
