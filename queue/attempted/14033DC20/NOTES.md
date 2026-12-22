
## 2r-m19c (claude), 2026-12-22 19:13:16Z

# 0x14033DC20
The source is complete; what is left is two stack arguments that LTCG dropped and that are not in build/ltcg_dropped_args.json:
- 0x140385130 (StartModeID), argument 6 (0-based; [rsp+0x30]): none of its 8 call sites stores it (0x14033DCAB, 0x14033E9FA, 0x14033EA51,
  0x14039A99C, 0x14039A9E9, 0x14039AE39, 0x1403B639F, 0x1403EBFB3); all store [rsp+0x20], [rsp+0x28] and [rsp+0x38].
- 0x14033DA50, argument 4 ([rsp+0x20]): neither of its 2 call sites stores it (0x14033DC74, 0x14033EE92); both store [rsp+0x28] and [rsp+0x30].
With both entries added locally, taking the setups out leaves 21 bytes in another order around the second call (14 with -1 or another constant
as the dropped argument). tools/stackargs.py would settle that, but it stops at the first call: its stack arguments are written through r11
(`mov [r11-0x38], rcx`), which the pass doesn't recognise as stores of an argument ("no single store of argument 6").
0x14033EE50 has the same first call, so it needs the same entry.
