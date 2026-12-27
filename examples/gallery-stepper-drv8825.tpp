chart "ESP32 → DRV8825 STEP/DIR: NG AccelStepper defaults vs OK own step code" {
  // DRV8825 (TI SLVSA73F 7.6): STEP high >= 1.9us, STEP low >= 1.9us, DIR setup >= 650ns, hold >= 650ns.
  // NG: AccelStepper DRIVER mode step1(): DIR, then STEP high, delayMicroseconds(1) (default
  //     _minPulseWidth, made for the A4988's 1us), then STEP low.
  // OK: digitalWrite(DIR); delayMicroseconds(1); digitalWrite(STEP, HIGH); delayMicroseconds(2);
  //     digitalWrite(STEP, LOW);
  // ASSUMED: one digitalWrite() on ESP32 takes 0.2us..1us (measure it on your board).
  param t_call = [0.2us..1us]

  scale { region step : 0us..6us width 900px }
  phase "direction change + one step" : 0.5us..6us color=#d97706

  group "NG: AccelStepper defaults" {
    signal DIR_NG (digital, dir=out) {
      0us : L
      1us : H
    }
    signal STEP_NG (digital, dir=out) {
      0us : L
      after DIR_NG.rising + t_call : H
      after STEP_NG.rising + 1us + t_call : L
    }
  }
  group "OK: wait after DIR, 2us pulse" {
    signal DIR (digital, dir=out) {
      0us : L
      1us : H
    }
    signal STEP (digital, dir=out) {
      0us : L
      after DIR.rising + 1us + t_call : H
      after STEP.rising + 2us + t_call : L
    }
  }

  measure su_ng from DIR_NG.rising to STEP_NG.rising label "NG DIR setup"
  measure w_ng from STEP_NG.rising to STEP_NG.falling label "NG STEP high"
  measure su from DIR.rising to STEP.rising label "OK DIR setup"
  measure w from STEP.rising to STEP.falling label "OK STEP high"

  check "NG: DIR setup >= 650ns" : STEP_NG.rising - DIR_NG.rising >= 650ns
  check "NG: STEP high >= 1.9us" : STEP_NG.falling - STEP_NG.rising >= 1.9us
  check "OK: DIR setup >= 650ns" : STEP.rising - DIR.rising >= 650ns
  check "OK: STEP high >= 1.9us" : STEP.falling - STEP.rising >= 1.9us
}
