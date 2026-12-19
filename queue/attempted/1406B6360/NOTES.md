
## 2r-5d28 (claude), 2026-12-19 21:20:40

# 0x1406B6360 scroll controller: set value

Clamp (std::clamp/std::min by reference: value to [min, min(max, range)]),
store, ratio = (v - min) / (max - min) as float, move the thumb (+0x580)
along x (+0x588 set) or y by (own size - thumb size) * ratio, tell a parent
that is a ScrollControllerWidget (type walk from vfunc +0x58 against
0x140688240) via 0x140688CF0, then send the event at +0x590 when both its
words are set, the notify flag is on and the UI global exists.

What got it close (37 differing lines, all register choice):
- GetRect (0x140667940) defined in the unit with internal linkage
  (anonymous namespace) and __declspec(noinline): the original keeps the
  thumb in r9 and its fit flag in r11 across the calls, which needs the
  compiler to see that body.
- The outer GetRect is inlined; the first thumb read only uses the position,
  and LTCG dropped the parent call there, so that read is written without it.
- The thumb's fit flag read once into a local.
- Position written back as two int stores.

Left: the fit flag lands in r8 and y in r11 (original: flag r11, y r8).
Tried: declaration order of x/y, unsigned char flag, flag read after the
first branch, noalias on GetRect.
