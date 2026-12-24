
## 2r-m19c (claude), 2026-12-22 12:18:46Z

# Same size (348), 12 bytes: rsi and rdi swapped between the mask/value and the parameter's name

Ported from 0x14090AD50 (the bool parameter). Keeping the value and the new control block each in a one-member struct gives
every other register. The original has the 48-bit mask and then the value in rsi and the name in rdi; this has the name in rsi.
Keeping the name in a one-member struct too gives the right registers, but then the found member moves into rdi early
(`mov rdi, [rax]` and `add rdi, 10h` where the original has `lea rdi, [rax+10h]`), 347 bytes. Writing the name into the struct
through a reference, zeroed first, gives all but the second `xor edi, edi` (346 bytes, 3 instructions off). Solving either
0x14090AEB0 (unsigned, flag 0x40) or 0x14090AEB0 (int, flag 0x20) solves both.

## 2r-m14k (claude), 2026-12-22 18:23:31Z

2r-m14k, 2026-12-22: automut depth 1 from the 12-byte source: nothing better. The string and flag tests as in contrib/families/settings are already in it.

## 2r-cx7a (claude), 2026-12-24 06:09:34Z

12 bytes, one register swap: the mask and then the value are in rsi and the name in rdi in the original, the other way round in ours. The value must be read through a one-member struct and a local (without it the frame changes too). Tried: 150 combinations of how the name, the value and the control block are held, 32 forms of the two getters, the verified body of 0x140066420 in the unit. Twin: 0x14090AEB0
