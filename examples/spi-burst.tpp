chart "SPI burst: one byte on MOSI, mode 0" {
  param shift = [8ns..12ns]
  signal SEL {
    0ns : H
    10ns : L
    380ns : H
  }
  signal SCK {
    0ns : L
    after SEL.falling(1) + 30ns : H
    after SCK.rising(1) + 20ns : L
    after SCK.rising(1) + 40ns : H
    after SCK.rising(2) + 20ns : L
    after SCK.rising(2) + 40ns : H
    after SCK.rising(3) + 20ns : L
    after SCK.rising(3) + 40ns : H
    after SCK.rising(4) + 20ns : L
    after SCK.rising(4) + 40ns : H
    after SCK.rising(5) + 20ns : L
    after SCK.rising(5) + 40ns : H
    after SCK.rising(6) + 20ns : L
    after SCK.rising(6) + 40ns : H
    after SCK.rising(7) + 20ns : L
    after SCK.rising(7) + 40ns : H
    after SCK.rising(8) + 20ns : L
  }
  bus MOSI[0:0] {
    0ns : Z
    after SEL.falling(1) + 14ns : "D7"
    after SCK.falling(1) + shift : "D6"
    after SCK.falling(2) + shift : "D5"
    after SCK.falling(3) + shift : "D4"
    after SCK.falling(4) + shift : "D3"
    after SCK.falling(5) + shift : "D2"
    after SCK.falling(6) + shift : "D1"
    after SCK.falling(7) + shift : "D0"
    after SEL.rising(1) + 12ns : Z
  }
  check "sample" : setup(MOSI, SCK.rising(1..8)) >= 5ns
  check "retain" : hold(MOSI, SCK.rising(1..8)) >= 3ns
}
