Family 3 seed 140945400 (1480 bytes): disassembled and built a first source reconstruction with AObj/B tables, 0x68-entry output array, int key array, helper calls 140EDAD80, 140EDAC10, 140EDAF10, 14093F9D0 and external 1409445F0/1407E47E0.

Current candidate is 1850 bytes vs target 1480 (359 instructions). Structural blocks mapped: branch on A+0x344 selects Vec3/Mat tables and strides; call 140EDAD80 fills count + tolerance; resize p5/p6 arrays; loop over A+0x314 count using 140EDAC10, threshold search over 8-byte table entries, append entry via 14093F9D0, set entry fields, push bitmask 1<<index into p6, call 140EDAF10 and copy 24-byte result to entry+0x1c.

The exact inlined std::vector growth, 16-byte Vec3/Vec4 copies, and 140EDAF10 float argument expressions still need reduction to hit size/frame/relocations/registers.
