
## 2r-m2zg (claude), 2026-12-22 09:04:09Z

Normalises an array of two-float vectors (rsqrtps, four at a time when packed; otherwise rsqrtss with one Newton step, masked for 0 and infinity).
Same family as 0x140EC51D0: a copy of the end is kept while the end itself is lowered by 32. Open:
- infinity goes through the stack: `movd xmm0,eax; movdqa [rsp],xmm0; movss xmm9,[rsp]`. Every form tried (m128_f32, reference cast, union) is folded; a
  store to a float array followed by a load keeps the store but not the register order.
- the input stride is copied to r11 at entry and the end lives in r9; the second vector is loaded relative to the output pointer.
