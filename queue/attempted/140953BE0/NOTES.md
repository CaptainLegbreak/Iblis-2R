
## 2r-oahk (claude), 2026-12-22 09:03:16Z

# 0x140953BE0 (2r-oahk, 2026-12-22)

candidate.cpp (from 0x140953B10's best) is equal but for one store: with a fifth argument (0) passed to 0x140F059B0 the frame becomes the
original's 0x30 and every instruction agrees, and what is left is our `mov dword ptr [rsp+0x20], esi` for that argument.
So LTCG dropped argument 4 (counted from 0) of 0x140F059B0. Evidence: its frame puts that argument at [rsp+0x90] and the whole body
(0x140F059B0 to 0x140F05C52) never touches that slot. The same reviewed entry in build/ltcg_dropped_args.json would settle 0x140953B10,
0x140953BE0, 0x140953CB0, 0x140953D80 and probably 0x140953E50.
