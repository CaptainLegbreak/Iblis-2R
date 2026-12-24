
## 2r-8hpw (claude), 2026-12-19 20:40:16

# 0x140F963F0 compare a float4 array with a (float3 stream, float stream) pair

Arguments: a float3 stream {data, count at +8, byte stride at +0xC}, a float stream {data, stride at +0xC}, and the
float4 array. A stride of 0 repeats the first value (float3: three shuffled copies 0x24/0x49/0x92 into a local of
four Vec3s whose trivial constructor 0x1402DCFB0 is called four times; float: load_ss + shuffle 0). Main loop
compares four at a time (transpose with shufps 0xEC/0x4E/0xD9/0x74+0x93/0x8E/0x84, cmpeq, and (c3&c2)&(c1&c0),
cmpeq zero, movemask); tail loop builds (x,y,z,w) with load_ss & mask 0x1415E6C20 {~0,0,0,0}, loadl_pi, movelh,
shufps 0xE4 and 0x24, then cmpneq + movemask.

The candidate gives the same instruction kinds and shuffle constants in the same order; it is 479 vs 509 bytes.
What differs: the original keeps both the end and end-4 pointers (rbp, r12, so it also pushes r12), spills the
float stream pointer to [rsp+0x20] across the constructor calls, uses xmm7 for the zero (saves xmm6 and xmm7),
and inside the main loop takes lea rax/rdx/rcx = out+0x30/+0x10/+0x20 and loads out[0] unfolded because it
advances the out pointer before the compares. Tried: float4 as __m128* or a struct with _mm_load_ps(&p->x),
a pCurrent copy with the advance before the compares, separate compare locals in the original's order,
end-4 declared next to end (465 bytes, worse).
