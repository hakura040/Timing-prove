@mode grid
@title "Clock phase  /  50 MHz"
@step 10ns
REF _~_~_~_~_~_~
CLK45 _~_~_~_~_~_~
CLK90 _~_~_~_~_~_~
CLK180 _~_~_~_~_~_~
DATA X"IDLE"==X"ADDR"==X"WRITE"==X"ACK"==
@phase REF 0
@phase CLK45 45
@phase CLK90 90
@phase CLK180 180
@arrow REF.rising(3) CLK90.rising(3) "90°"
@dimension REF.rising(1) CLK90.rising(1) "Δt"
