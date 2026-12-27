chart "Arduino UNO → WS2812B: NG digitalWrite bit-bang vs OK NeoPixel library" {
  // Arduino UNO R3 (5V, ATmega328P at 16MHz, CSTCE16M0V53 resonator, UNO Rev3e schematic).
  // NG: a hand-written loop with digitalWrite(). ASSUMED one digitalWrite() call takes 3us..5us on
  // a 16MHz AVR (it looks up the pin and port at run time), so even the shortest High is several us.
  // OK: Adafruit_NeoPixel AVR 16MHz 800kHz code, 20 clocks per bit "HHHHHxxxxxxxxLLLLLLL"
  // (1 = 13 clocks high, 0 = 5 clocks high), show() then waits 300us (canShow()).
  // WS2812B (VDD 5V): VIH 0.7 VDD = 3.5V; T0H 0.4us, T1H 0.8us, T0L 0.85us, T1L 0.45us, each +/-150ns.
  // ASSUMED: resonator +/-0.5%, edge time on the wire 3ns..20ns.
  param clk = [62.19ns..62.81ns]
  param t_edge = [3ns..20ns]
  param t_dw = [3us..5us]

  scale { region bits : 0us..16us width 900px }
  phase "bit 1 then bit 0" : 0.1us..16us color=#2563eb

  group "NG: digitalWrite() loop (pin 6)" {
    rail D6_NG (0V..5.5V, dir=out) {
      threshold VIH = 3.5V label "VIH"
      0us : 0V
      100ns : ramp(0V -> 5V, duration=t_edge)
      after D6_NG.start + t_dw : ramp(5V -> 0V, duration=t_edge)
      after D6_NG.start + 2 * t_dw : ramp(0V -> 5V, duration=t_edge)
      after D6_NG.start + 3 * t_dw : ramp(5V -> 0V, duration=t_edge)
    }
  }
  group "OK: Adafruit NeoPixel library (pin 6)" {
    rail D6 (0V..5.5V, dir=out) {
      threshold VIH = 3.5V label "VIH"
      0us : 0V
      100ns : ramp(0V -> 5V, duration=t_edge)
      after D6.start + 13 * clk : ramp(5V -> 0V, duration=t_edge)
      after D6.start + 20 * clk : ramp(0V -> 5V, duration=t_edge)
      after D6.start + 25 * clk : ramp(5V -> 0V, duration=t_edge)
    }
  }
  note at 2us on D6_NG offset=0,-14 : "every High lasts one digitalWrite() call: 3us or more"
  note at 2us on D6 offset=20,-6 : "1 = 13 clocks, 0 = 5 clocks"
  measure ng from D6_NG.cross(VIH,rising,2) to D6_NG.cross(VIH,falling,2) label "NG T0H"
  measure ok from D6.cross(VIH,rising,2) to D6.cross(VIH,falling,2) label "OK T0H"

  check "NG: T0H max 0.55us" : D6_NG.cross(VIH,falling,2) - D6_NG.cross(VIH,rising,2) <= 550ns
  check "NG: T1H max 0.95us" : D6_NG.cross(VIH,falling,1) - D6_NG.cross(VIH,rising,1) <= 950ns
  check "OK: T1H 0.65us.." : D6.cross(VIH,falling,1) - D6.cross(VIH,rising,1) >= 650ns
  check "OK: T1H ..0.95us" : D6.cross(VIH,falling,1) - D6.cross(VIH,rising,1) <= 950ns
  check "OK: T1L 0.30us.." : D6.cross(VIH,rising,2) - D6.cross(VIH,falling,1) >= 300ns
  check "OK: T1L ..0.60us" : D6.cross(VIH,rising,2) - D6.cross(VIH,falling,1) <= 600ns
  check "OK: T0H 0.25us.." : D6.cross(VIH,falling,2) - D6.cross(VIH,rising,2) >= 250ns
  check "OK: T0H ..0.55us" : D6.cross(VIH,falling,2) - D6.cross(VIH,rising,2) <= 550ns
}
