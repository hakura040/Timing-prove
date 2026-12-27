chart "WS2812B data line: what the datasheet allows for a 0, a 1 and the reset" {
  // Worldsemi WS2812B datasheet (copy hosted by Adafruit), VDD 5V:
  // T0H 0.4us, T0L 0.85us, T1H 0.8us, T1L 0.45us, each +/-150ns; RES above 50us.
  // The hatched band around each edge is the whole range the datasheet allows.
  param t0h = [0.25us..0.4us..0.55us]
  param t0l = [0.7us..0.85us..1.0us]
  param t1h = [0.65us..0.8us..0.95us]
  param t1l = [0.3us..0.45us..0.6us]

  scale {
    region bits : 0us..2.7us width 760px
    break wait : "≥ 50us low" width 48px
    region latch : 51.9us..52.7us width 150px
  }
  phase "bit 0" : 0.1us..1.35us color=#2563eb
  phase "bit 1" : 1.35us..2.6us color=#0d9488
  phase "reset (RES ≥ 50us): all LEDs show the new colour" : 2.6us..52.7us color=#d97706

  signal DIN (digital, dir=in) {
    0us : L
    0.1us : H
    after DIN.rising(1) + t0h : L
    after DIN.rising(1) + 1.25us : H
    after DIN.rising(2) + t1h : L
    after DIN.falling(2) + 50us : H
  }

  measure m0h from DIN.rising(1) to DIN.falling(1) label "T0H 0.25..0.55us"
  measure m1h from DIN.rising(2) to DIN.falling(2) label "T1H 0.65..0.95us"
  measure mres from DIN.falling(2) to DIN.rising(3) label "RES ≥ 50us"
  note at 0.1us on DIN offset=4,-14 : "short High = 0"
  note at 1.35us on DIN offset=4,-14 : "long High = 1"
}
