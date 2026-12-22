chart "500 kSPS SAR ADC · timer to 25 MHz SPI" {
  scale { region sample : 0ns..2000ns width 940px }
  signal CONVST {
    0ns : L
    10ns : H
    50ns : L
  }
  signal BUSY {
    0ns : L
    after CONVST.rising + [16ns..24ns] : H
    after BUSY.rising + [1130ns..1230ns] : L
  }
  signal ~CS {
    0ns : H
    after CONVST.rising + [1575ns..1585ns] : L
  }
  signal SCLK {
    0ns : L
    after ~CS.falling + 30ns : H
    after SCLK.rising + 20ns : L
  }
  check "Conversion guard" : (~CS.falling - BUSY.falling) >= 20ns
}
