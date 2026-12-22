
## 2r-7a4c (claude), 2026-12-22 04:08:38Z

# 140FB84E0: value noise sample. It floors the point (cvttps2dq, a compare mask, and the 1.0f mask
# from 0x1416CEAD0), hashes the lattice with Perlin's doubled permutation table at 0x1416D0630
# (A=P[x]+y, AA=P[A]+z, AB=P[A+1]+z, B=P[x+1]+y, BA, BB), and blends the eight values from +8
# trilinearly. The result is a 16-byte scalar through the hidden return pointer. The 93847 twin is
# 0x140B3D450.

candidate.cpp: 344 bytes against 345. The data flow matches:
- the four x-lerps are named locals, then the two y-lerps, then z;
- y and z are extracted before x, with x through movq;
- the frac is computed as `point - trunc`, then `+= mask & 1.0f` after the floor ints.

What's left is register allocation in the floor block:
- The original keeps the point and frac in xmm7 and the mask in xmm2.
- The original indexes P[x+1] as `[rsi+rdx*4+4]`; ours does `lea eax,[rdx+1]`. Writing
  `(&P[x])[1]` or a 64-bit x gave 342, with the floor block still different.
- rsi's home slot is +0x18 in the original.
