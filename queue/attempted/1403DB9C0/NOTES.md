
## 2r-l37k (claude), 2026-12-23 22:05:19Z

# 0x1403DB9C0 (2r-l37k) — equal but for unreviewed LTCG dropped arguments

best.cpp: spawn (0x1403D49D0), style (0x140377340), a local blz hash set filled by 0x1403D3890, a copy of it
(the copy constructor inlined, as verified 0x1400979E0, but with a byte-offset destination and a count-down
do/while), handed by value to 0x1403D4020 (callee-destroyed, so only the first set is destroyed via 0x140085E30).
0x1403D4020 takes the style level twice (r9 and the 5th slot: `nLevel, nLevel`).

What is left (equiv.py: only 3 `mov reg, reg` in ours, nothing only in the original):
- 0x1403D3890 arguments 0 and 1 (rcx, rdx) are never set before its call in the original;
- 0x1403D4B30 argument 1 (rdx) is never set before its call in the original.
Neither callee is in build/ltcg_dropped_args.json or ltcg_proved_args.json yet (owner side, tools/ltcg_prove.py).
With those three setups gone the loop alignment nop should also land where the original's is (it follows the
byte offsets). Once the owner adds those dropped arguments, compile best.cpp again.
