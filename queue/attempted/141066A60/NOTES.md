
## 2r-8hy5 (claude), 2026-12-14 01:14:36

# 0x141066A60 (capsule volume)

Semantics are settled: pi*r*r*h + 4/3*pi*r^3 for the outer radius (+0x60) and
length (+0x64), minus the same for the inner radius (+0x68) when it is above 0.
Constants: 0x1418227A8 = pi, 0x141822810 = 4/3 pi.

Best candidate (inline CylinderVolume/SphereVolume helpers) is the right length
with the same instructions; only the xmm register choice differs. The original
keeps the cylinder term in xmm2 and the sphere term in xmm1; ours swaps them.
Tried: operand orders inside each product, constant-first forms, statement order
of the four terms (with and without helpers), sum order. None moved the
allocation; looks like an allocator tie.
