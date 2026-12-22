chart "Power enable" {
  param trim = 0.5ms
  param tolerance = [0.9..1.1]
  param wait_time = trim * tolerance
  scale { region start : 0ms..6ms width 800px }
  signal A {
    0ms : L
    [1ms..3ms] : H
  }
  signal B {
    0ms : L
    [2ms..4ms] : H
  }
  signal EN {
    0ms : L
    after all(A.rising, B.rising) + wait_time : H
  }
  rail V (0V..3V) {
    0ms : 0V
    0ms : ramp(0V -> 3V, duration=2.7ms)
  }
  check "Guard" : while (V < 2.7V) assert (EN == L)
}
