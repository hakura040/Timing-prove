chart "ESP32 upload from Arduino IDE: NG EN without a capacitor vs OK DevKitC RC" {
  // Board: Espressif ESP32-DevKitC V4 schematic (2017-12-08). The CP2102N DTR/RTS lines drive Q1/Q2:
  // (DTR,RTS) = (1,0) holds EN low, (0,1) holds IO0 low, (0,0) and (1,1) release both.
  // EN: R11 10k to 3.3V with C9 0.1uF + C14 0.1uF to GND.
  // Upload tool: esptool classic reset (esp_pylib 1.2.1): hold reset 0.1s, write DTR then RTS
  // one at a time, release IO0 0.05s later.
  // ESP32 datasheet v5.3: VIH_nRST 0.75 x VDD (Table 5-3), strapping setup 0ms and hold 1ms (Table 3-2).
  param t_hold = 100ms
  // ASSUMED: time between the two USB writes, up to one 1ms USB frame
  param t_gap = [0ms..1ms]
  // R11 5%, C9 + C14 10%
  param t_rc = [1.71ms..2.31ms]
  // NG: 10k pull-up only. ASSUMED stray capacitance gives tau 0.05us..1us
  param t_rc_ng = [0.05us..1us]

  scale {
    region start : 0ms..1ms width 120px
    break held : "~100ms in reset" width 40px
    region boot : 99.8ms..112.5ms width 760px
    break run : "~37ms" width 40px
    region done : 149.8ms..152ms width 140px
  }
  phase "EN held low" : 0ms..100ms color=#64748b
  phase "EN rises" : 100ms..103ms color=#0d9488
  phase "download mode, IO0 held" : 103ms..152ms color=#2563eb

  group "USB-UART (CP2102N) · written by esptool / Arduino IDE" {
    signal DTR (digital, dir=out) {
      0ms : H
      at t_hold : L
      after RTS.rising(1) + 50ms : H
    }
    signal RTS (digital, dir=out) {
      0ms : L
      after DTR.falling(1) + t_gap : H
    }
  }
  group "Strapping pin (same in both)" {
    signal IO0 (digital, dir=in) {
      0ms : H
      after RTS.rising(1) : L
      after DTR.rising(1) : H
    }
  }
  group "NG: EN with the 10k pull-up only" {
    rail EN_NG (0V..3.6V, dir=in) {
      threshold VIH = 2.475V label "VIH"
      0ms : 0V
      after DTR.falling(1) : exp(0V -> 3.3V, tau=t_rc_ng)
    }
  }
  group "OK: EN with 10k and 0.2uF (DevKitC)" {
    rail EN (0V..3.6V, dir=in) {
      threshold VIH = 2.475V label "VIH (0.75 VDD)"
      0ms : 0V
      after DTR.falling(1) : exp(0V -> 3.3V, tau=t_rc, duration=12ms)
    }
  }

  note at 100ms on EN_NG offset=30,-10 : "EN is High before IO0 goes Low: normal boot, upload fails"
  note at 100ms on EN offset=10,-12 : "DTR=RTS=0: both transistors off, EN starts to rise"
  note at 150ms on IO0 offset=-20,-14 : "IO0 released after 50ms"
  arrow from DTR.falling(1) to EN.start
  arrow from RTS.rising(1) to IO0.falling
  measure gap from DTR.falling(1) to RTS.rising(1) label "USB write gap"
  measure su from IO0.falling to EN.cross(VIH,rising,1) label "IO0 low before EN high (tSU ≥ 0)"
  measure hd from EN.cross(VIH,rising,1) to IO0.rising label "IO0 hold (tH ≥ 1ms)"

  check "NG: IO0 low before EN is high" : EN_NG.cross(VIH,rising,1) - IO0.falling >= 0ms
  check "OK: IO0 low before EN is high (tSU)" : EN.cross(VIH,rising,1) - IO0.falling >= 0ms
  check "OK: IO0 held after EN is high (tH)" : IO0.rising - EN.cross(VIH,rising,1) >= 1ms
}
