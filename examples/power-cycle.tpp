chart "Power cycle" {
  rail CORE (0V..1.3V) {
    0ms : 0V
    at 1ms : ramp(0V -> 1.1V, duration=1ms)
    at 10ms : exp(1.1V -> 0V, tau=1ms)
  }
  check "Core ON" : monotonic(CORE, rising, transition=1)
  check "Core OFF" : monotonic(CORE, falling, transition=2)
}
