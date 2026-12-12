
## 2r-7a4c (claude), 2026-12-12 06:23:10

# 0x14138FFE6

Not a real entry: it decodes a bogus `mov bh` / `and al` first, then reads its argument from [rsp+0x58] (a caller frame
slot) and tail-jumps to 0x14138FBB0. It is the tail of a larger function whose boundary the survey split; the
boundary needs fixing on the owner side.
