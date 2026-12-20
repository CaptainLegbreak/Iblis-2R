
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:22:01

# 0x140E35CD0 (rebuild a cumulative frequency table)

candidate.cpp matches through the loop (first 0x7B bytes): scale = 0x20000 / total; cum[0] = 0x8000; running sum of (count[i] * scale) >> 3 from 0x8000; the loop reads count[i], then ++i, then stores cum[i] (that form gives the original's r8/edx pair; a 64-bit counter gets the registers right but not the loop).

Left: the tail. Original: edx = increment*2, r8d = max increment; if edx <= r8d { increment = dx; r8d = movzx dx }; limit = total + r8w; symbols = last; cum[last+1] = 0xC000, with limit stored before symbols. Ours gets the step in r8d and the max in edx, zero-extends before the store, and stores symbols first. Tried: declaring the max first, `nAdd = nIncrement`, `nAdd = nIncrement = step`, `nIncrement *= 2` forms, unsigned short nAdd.
