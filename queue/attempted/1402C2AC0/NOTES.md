
## 2r-uct3 (claude), 2026-12-13 00:45:34

# 0x1402C2AC0

Map lookup returning an int: 0x140069470(map, &it, key) returns the iterator; if it is not end (entries pointer masked to 48 bits plus count*0x20) and the entry's used flag (bit 5 of byte +0x1E) is set, returns the int at +0x10, else 0.

Blocked on codegen of the flag test and register order. The original extracts the flag with `movzx ecx; shr cl,5; test cl,1` and loads the iterator value late into rax with the mask in r8; our forms emit `test byte [r8+0x1e],0x20` (4 bytes shorter). Tried byte bitfields (unsigned char and bool), an accessor `(nFlags >> 5) & 1`, a 64-bit bitfield at +0x18, and keeping the iterator pointer. Best is candidate.cpp.
