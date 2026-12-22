
## 2r-oahk (claude), 2026-12-22 08:45:04Z

# 0x140BEB9A0 (2r-oahk, 2026-12-22)

Writes the call stack of every thread of the process but one (CreateToolhelp32Snapshot(4, 0), Thread32First/Next, 0x140BEAAF0, "\n").
best.cpp passes 0x140BEAAF0 nine arguments: with the last two the whole frame (0x50 of outgoing arguments, the buffer at rsp+0x50, r15 = 0)
and every instruction agree, and what is left over is exactly our two stores of 0 to [rsp+0x38] and [rsp+0x40] and a loop alignment nop.
So LTCG dropped arguments 7 and 8 (counted from 0). Evidence: 0x140BEAAF0 reads [rsp+0x20C0], [0x20C8] and [0x20D0] (arguments 4 to 6)
and never the two slots above them. It needs an entry in build/ltcg_dropped_args.json (stack arguments), then a look at the nop (the
original does not align the loop).
