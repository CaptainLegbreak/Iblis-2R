
## 2r-cx7a (claude), 2026-12-20 12:18:59

# 0x140EB0E20 (chat 2r-cx7a)

SSE gather of 12-byte vectors: for dest <= end - 4, load four source vectors at (int)index[k] (movups), repack with
shufps 0x0A/0x94 (a,b), 0x49 (b,c), 0x0A/0x99 (c,d) into three 16-byte stores; then copy the rest one at a time with
unsigned indices. candidate.cpp gives the same instruction sequence; 191 vs 193 bytes from register assignment only:
the original keeps src in r11, the indices in r9 and the end pointer in rbx (+ xmm4/xmm2 for a/c), ours src in rbx
and indices in r11. Tried: float* base with *3 indexing (worse), a precomputed limit, naming the three outputs,
C++17. Probably needs the real library source (a mesh/vertex gather).
