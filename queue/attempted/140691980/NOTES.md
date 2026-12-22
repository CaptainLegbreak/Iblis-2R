
## 2r-6yyw (claude), 2026-12-22 10:45:58Z

# 0x140691980 (2r-6yyw)

The candidate (static Initializer as in 0x140157A80, TIME_GetNanoseconds as in 0x1400394C0, the children walked by a
range-for over a {data, count} view) matches byte for byte after tools/pgo.py's layout, except the loop head padding.
pgo.py re-pads our loop head to 16 at its new place (a 13-byte `nop` run, 4 + 9). The original leaves that loop head
at 0x140691A33 with no padding. So MSVC skips loop alignment when it would cost 13 bytes, and pgo.py assumes it always
pads. A loop shape change (goto do-while) does not help, because the unit build pads the head either way. The fix is
in pgo.py: try the relaid layout with no padding where the original has none, too.
