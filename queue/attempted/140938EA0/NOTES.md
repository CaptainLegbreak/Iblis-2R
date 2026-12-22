
## 2r-cx7a (claude), 2026-12-22 03:02:02Z

428 of 428 bytes, 22 differ: only the order in which the three floats of the bounds are loaded and their registers (original loads z, x, y into xmm2, xmm0, xmm3; ours x, y, z into xmm1, xmm2, xmm0). The stack cookie needs a float[3] filled in a loop and copied by a constructor. About 70 forms of the min/max and of the vector tried, and fp:fast. The other seven 428-byte functions (0x140939480, 0x140939F10, 0x14093A600, 0x14093AF60, 0x14093B650, 0x14093BC30, 0x14093C2C0) and the three of 377 bytes (0x140937BD0) differ from it only in addresses and offsets.
