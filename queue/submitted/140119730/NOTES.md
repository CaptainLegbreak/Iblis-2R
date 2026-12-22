# 0x140119730

Missile client callback: when flagged as ending (flagsEx 0x8000000), marks it, frees its light, burns the float at +0x30 of its missile data down by 40 x delta and, at or below zero, hits as in 0x140121B40 (Hit(u, false)); otherwise the common update. Matches with the helpers from 0x140121B40 (the original reads through a null pointer for non-missiles, kept as is).
