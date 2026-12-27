chart "Raspberry Pi → WS2812B: NG direct wire vs OK 74AHCT125" {
  // Raspberry Pi drives the LED strip with rpi_ws281x (SPI mode): 800kHz, 3 SPI symbols per bit
  // at 2.4MHz (1 = 110, 0 = 100), then 55us low for reset (ws2811.c).
  // WS2812B (VDD 5V): VIH = 0.7 VDD = 3.5V; T0H 0.4us, T1H 0.8us, T0L 0.85us, T1L 0.45us, each +/-150ns;
  // reset above 50us (Worldsemi datasheet, copy hosted by Adafruit).
  // 74AHCT125 at 5V: input VIH 2V (TTL levels), A to Y delay 1ns..8.5ns at 50pF (TI SCLS264R 5.5).
  param t_sym = 416.667ns
  // ASSUMED edge times on the wires
  param t_edge = [3ns..20ns]
  param t_pd = [1ns..8.5ns]

  scale {
    region bits : 0ns..3000ns width 780px
    break reset : "55us low" width 48px
    region next : 57.3us..58.0us width 150px
  }
  phase "bit 1 (110)" : 100ns..1350ns color=#0d9488
  phase "bit 0 (100)" : 1350ns..2600ns color=#2563eb
  phase "reset ≥ 50us" : 2600ns..57.6us color=#d97706

  group "Raspberry Pi (GPIO10 = SPI MOSI, 3.3V)" {
    rail MOSI (0V..3.6V, dir=out) {
      threshold TTL = 1.5V label "AHCT 1.5V"
      0ns : 0V
      100ns : ramp(0V -> 3.3V, duration=t_edge)
      after MOSI.start + 2 * t_sym : ramp(3.3V -> 0V, duration=t_edge)
      after MOSI.start + 3 * t_sym : ramp(0V -> 3.3V, duration=t_edge)
      after MOSI.start + 4 * t_sym : ramp(3.3V -> 0V, duration=t_edge)
      after MOSI.start + 6 * t_sym + 55us : ramp(0V -> 3.3V, duration=t_edge)
    }
  }
  group "NG: wired directly (DIN sees 3.3V)" {
    rail DIN_DIRECT (0V..5.5V, dir=in) {
      threshold VIH = 3.5V label "VIH"
      0ns : 0V
      100ns : ramp(0V -> 3.3V, duration=t_edge)
      after DIN_DIRECT.start + 2 * t_sym : ramp(3.3V -> 0V, duration=t_edge)
    }
  }
  group "OK: through 74AHCT125 (DIN sees 5V)" {
    rail DIN (0V..5.5V, dir=in) {
      threshold VIH = 3.5V label "VIH"
      0ns : 0V
      after MOSI.cross(TTL,rising,1) + t_pd : ramp(0V -> 5V, duration=t_edge)
      after MOSI.cross(TTL,falling,1) + t_pd : ramp(5V -> 0V, duration=t_edge)
      after MOSI.cross(TTL,rising,2) + t_pd : ramp(0V -> 5V, duration=t_edge)
      after MOSI.cross(TTL,falling,2) + t_pd : ramp(5V -> 0V, duration=t_edge)
      after MOSI.cross(TTL,rising,3) + t_pd : ramp(0V -> 5V, duration=t_edge)
    }
  }

  note at 700ns on DIN_DIRECT offset=0,-30 : "3.3V < VIH 3.5V: not a valid High"
  arrow from MOSI.cross(TTL,rising,1) to DIN.cross(VIH,rising,1) label "t_pd"
  measure t1h from DIN.cross(VIH,rising,1) to DIN.cross(VIH,falling,1) label "T1H"
  measure t0h from DIN.cross(VIH,rising,2) to DIN.cross(VIH,falling,2) label "T0H"
  measure t0l from DIN.cross(VIH,falling,2) to DIN.cross(VIH,rising,3) label "reset"

  check "NG: direct wire reaches VIH" : DIN_DIRECT.cross(VIH,falling,1) - DIN_DIRECT.cross(VIH,rising,1) >= 650ns
  check "OK: T1H min 0.65us" : DIN.cross(VIH,falling,1) - DIN.cross(VIH,rising,1) >= 650ns
  check "OK: T1H max 0.95us" : DIN.cross(VIH,falling,1) - DIN.cross(VIH,rising,1) <= 950ns
  check "OK: T1L min 0.30us" : DIN.cross(VIH,rising,2) - DIN.cross(VIH,falling,1) >= 300ns
  check "OK: T1L max 0.60us" : DIN.cross(VIH,rising,2) - DIN.cross(VIH,falling,1) <= 600ns
  check "OK: T0H min 0.25us" : DIN.cross(VIH,falling,2) - DIN.cross(VIH,rising,2) >= 250ns
  check "OK: T0H max 0.55us" : DIN.cross(VIH,falling,2) - DIN.cross(VIH,rising,2) <= 550ns
  check "OK: Reset > 50us" : DIN.cross(VIH,rising,3) - DIN.cross(VIH,falling,2) >= 50us
}
