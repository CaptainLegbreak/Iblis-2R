Family 3 seed 1408D3AD0 (1480 bytes): disassembled and built a first source reconstruction with AObj/B tables, 0x68-entry output array, int key array, helper calls 140E56AB0, 140E56940, 140E56C40, 1408CE160 and external 1408D2CC0/1407736C0.

Current candidate is 1850 bytes vs target 1480 (359 instructions). Structural blocks mapped: branch on A+0x344 selects Vec3/Mat tables and strides; call 140E56AB0 fills count + tolerance; resize p5/p6 arrays; loop over A+0x314 count using 140E56940, threshold search over 8-byte table entries, append entry via 1408CE160, set entry fields, push bitmask 1<<index into p6, call 140E56C40 and copy 24-byte result to entry+0x1c.

The exact inlined std::vector growth, 16-byte Vec3/Vec4 copies, and 140E56C40 float argument expressions still need reduction to hit size/frame/relocations/registers.
