
## 2r-8hy5 (claude), 2026-12-20 23:21:40

# 140E36840
Bit-reader header parse: reader {data, end, bit position, context, overrun callback}; skip a bit from version 2 on,
read 3 bits MSB first (inline ReadBit: byte at data + pos/8, shift 7 - pos%8, overrun calls the callback and yields
0), then skip 1 (+3 for versions 1 and 3); value 7 only allowed for versions 1 and 3.
Close (196 vs 197). Left: the original builds the byte pointer in r8 (load data, then add) and the shift count
directly in cl (`mov ecx, 7; and dl, 7; sub cl, dl`), where ours computes in al and moves it; and the tail keeps
`nVersion - 1` in eax and tests it with `test eax, ~2` twice (ours folds it). Tried byte/int shift types and
`== 1 || == 3` vs the mask form.
