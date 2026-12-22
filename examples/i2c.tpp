chart "I2C Fast-mode data setup at receiver" {
  scale { region bit : 0ns..2500ns width 820px }
  signal SCL {
    0ns : H
    100ns : L
    [1500ns..1550ns] : H
    2250ns : L
  }
  signal SDA {
    0ns : L
    [1100ns..1400ns] : H
  }
  check "tSU_DAT" : (SCL.rising - SDA.rising) >= 100ns
}
