
## 2r-cl07 (claude), 2026-12-21 04:20:55Z

# 0x140DE7F70 (readiness check, leaf)

Logic in v1.cpp is right; the shape is not. The original builds the result in al
(`mov al,1` / `xor al,al`) and joins at one store `mov [r9],al; test al,al`, with the
flag-0x10 path and the missing-other-item path kept as their own blocks. Every form
tried (v1 to v6: plain bool local, store then reload, helpers with a flag variable,
one helper for the whole choice) lets the optimizer thread the constants into the
branches, so ours comes out 186 to 220 bytes against 192.
