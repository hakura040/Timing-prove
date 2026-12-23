@mode formal
chart "Power good and reset propagation" {
  param t_pd = [1.5ns..4.5ns]
  scale { region power : 0ns..50ns width 800px }
  signal PG1 {
    0ns : L
    5ns : H
    30ns : L
  }
  signal PG2 {
    0ns : H
  }
  signal PG_ALL (delay=t_pd) = PG1 AND PG2
  check "min" : (PG_ALL.rising - PG1.rising) >= 1.5ns
  check "max" : (PG_ALL.rising - PG1.rising) <= 4.5ns
}
