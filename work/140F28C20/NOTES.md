# 140F28C20

Run 2 table 0x1417AE5A0 (Game/unknown), slot 33. Near matched slot34 140F2ABD0 Iface wrapper and slot35 open/neighbour; read BRIEF and neighbours. Guess: entry 33 in the run2 interface/callback table.

Neighbour facts: matched slot34 140F2ABD0 and slot36 140F2ABC0 are tiny interface dispatch wrappers (16-byte style, call virtual slot with passed args). Target 140F28C20 is a 2422-byte SIMD float/coordinate routine with a 202-byte prologue and xmm6/xmm10/xmm11 saves, reading three/four descriptor objects and looping over data. It is a clearly different kind of method from both neighbours, so stop at attempt 1.
