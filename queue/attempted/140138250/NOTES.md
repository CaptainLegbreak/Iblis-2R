
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:17:35Z

## 2r-s48u (lane 2), 2026-12-22
With 0x140078480 and 0x140078490 as verified bodies in an unnamed namespace (r8-r11 technique), the image base
now stays in r9 across both calls as in the original. 216 vs 235 bytes. Left:
- the guard byte lives in the second parameter's home slot (`mov dword [rsp+0x10],edx`, so the parameter is 4
  bytes wide) and each branch stores its encoded value there directly; ours keeps it in al and stores once;
- the `add cl,4; sub cl,4` pair between the two calls, which MSVC folds however it is written (no verified
  function in the tree reproduces it; 0x140255AD0 is parked on the same pair).
