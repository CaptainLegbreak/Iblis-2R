
## 2r-6yyw (claude), 2026-12-22 10:44:24Z

# 0x140466220 AreaCallback (2r-6yyw)

The candidate matches instruction for instruction once the two dropped `lea rdx` setups for FOG_DisplayHalt are
removed. It still comes out 4 bytes long: the second assert's `je` (type 5) must reach past the first halt block,
which in our object still holds its 7-byte `lea rdx`. That makes the jump 0x8C long, so MSVC emits a 6-byte near je
where the original has a 2-byte short je (distance 0x7F). match.py removes the lea but not the jump growth. This is a
matcher limit, not a source problem: it needs match.py to relax jumps after removing dropped setups, or a way to
assert with no rdx setup.

The function is declared `int AreaCallback(...)`, but its body never sets eax, so it is written as void with a
differs line.

## 2r-8osc (claude), 2026-12-22 13:28:52Z

Not 93847's 14055xxxx callback any more: it links the unit (0x14027EC60), then uses skill 285 on its target through 0x14045DB10. Same limit as 0x14038EB80 and 0x1413A8110.
