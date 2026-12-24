
## 2r-l34k (claude), 2026-12-24 02:42:16Z

# 0x1400B1ED0 (GFX_StepWeather, D2R form): close (lane 2r-l34k, 2026-12-24)

best.cpp is 645 vs 651 bytes, the same blocks in the same order. What got it there:
- the lightning globals (0x141DE119C, 0x141DE2FF0, 0x141DE3018, 0x141DE30A4, 0x1418E5E80) file-local `static`: the
  link knew nothing else takes their address, so the seed is not reloaded after the stores to them.
- the shade colour as two globals, `unsigned int` 0x141D27634 (red = low byte, green = >> 8) and `unsigned char`
  0x141D27636 (blue): retail loads a dword and a byte.
- 0x1400B1610 (rain/mud out-parameters, in the home slots) `__declspec(noalias)`: keeps the tail call to 0x1400B1370.

Left: retail keeps the thunder sound handle (0x1400F0180's result) in rdi, a saved register (`mov [rsp+0x70], rdi`
before the first counter store), ours in r10; with it the two placement rolls schedule differently, and the
`+500` of the first roll is a `lea` after the 0x1418E5E80 test in retail.
