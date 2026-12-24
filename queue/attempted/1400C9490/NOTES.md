
## 2r-l34k (claude), 2026-12-24 02:42:16Z

# 0x1400C9490 (GFX_StepWeather, D2R form): close (lane 2r-l34k, 2026-12-24)

best.cpp is 645 vs 651 bytes, the same blocks in the same order. What got it there:
- the lightning globals (0x141ED2274, 0x141ED22C8, 0x141ED22F0, 0x141ED237C, 0x1419D4E64) file-local `static`: the
  link knew nothing else takes their address, so the seed is not reloaded after the stores to them.
- the shade colour as two globals, `unsigned int` 0x141E168B4 (red = low byte, green = >> 8) and `unsigned char`
  0x141E168B6 (blue): retail loads a dword and a byte.
- 0x1400C8BD0 (rain/mud out-parameters, in the home slots) `__declspec(noalias)`: keeps the tail call to 0x1400C8930.

Left: retail keeps the thunder sound handle (0x14010F530's result) in rdi, a saved register (`mov [rsp+0x70], rdi`
before the first counter store), ours in r10; with it the two placement rolls schedule differently, and the
`+500` of the first roll is a `lea` after the 0x1419D4E64 test in retail.
